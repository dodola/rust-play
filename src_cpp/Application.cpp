#include "Application.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <cstdio>

static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

Application::Application()
    : m_Window(nullptr)
    , m_ShowTemplateDialog(false)
    , m_ShowFontSettings(false)
    , m_ShowErrorDialog(false)
    , m_IsExecuting(false)
    , m_ExecutionSuccess(false)
    , m_FontSize(20.0f)
    , m_UseMonospace(true)
    , m_SelectedFontIndex(0)
    , m_CurrentFont(nullptr)
    , m_FontNeedsReload(false)
    , m_WindowWidth(1280)
    , m_WindowHeight(720)
{
    LoadAvailableFonts();
}

Application::~Application() {
    Shutdown();
}

bool Application::Initialize() {
    // Setup GLFW
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) {
        return false;
    }

    // GL 3.3 + GLSL 330
    const char* glsl_version = "#version 330";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Create window
    m_Window = glfwCreateWindow(m_WindowWidth, m_WindowHeight, 
                                 "Rust Playground C++", nullptr, nullptr);
    if (!m_Window) {
        return false;
    }

    glfwMakeContextCurrent(m_Window);
    glfwSwapInterval(1); // Enable vsync

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(m_Window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Load fonts
    ApplyFontSettings();
    
    // Initialize TextEditor
    m_Editor.SetLanguageDefinition(TextEditor::LanguageDefinition::Rust());
    m_Editor.SetPalette(TextEditor::GetDarkPalette());
    
    // Set default text
    std::string defaultCode = 
        "fn main() {\n"
        "    println!(\"Hello, World!\");\n"
        "}\n";
    m_Editor.SetText(defaultCode);

    // Initialize other components
    m_Executor = std::make_unique<Executor>();
    m_FileManager = std::make_unique<FileManager>();
    m_TemplateManager = std::make_unique<TemplateManager>();

    return true;
}

void Application::Run() {
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    while (!glfwWindowShouldClose(m_Window)) {
        glfwPollEvents();

        // Check if font needs reload
        if (m_FontNeedsReload) {
            ApplyFontSettings();
            m_FontNeedsReload = false;
        }

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Render UI
        RenderUI();

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(m_Window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, 
                     clear_color.y * clear_color.w,
                     clear_color.z * clear_color.w, 
                     clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_Window);
    }
}

void Application::Shutdown() {
    if (m_Window) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();

        glfwDestroyWindow(m_Window);
        glfwTerminate();
        m_Window = nullptr;
    }
}

void Application::RenderUI() {
    // Menu bar
    RenderMenuBar();

    // Get viewport size
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | 
                                    ImGuiWindowFlags_NoMove | 
                                    ImGuiWindowFlags_NoResize |
                                    ImGuiWindowFlags_NoSavedSettings |
                                    ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("MainWindow", nullptr, window_flags);

    // Toolbar
    RenderToolbar();
    ImGui::Separator();

    // Split view: Editor (60%) and Output (40%)
    float editorHeight = ImGui::GetContentRegionAvail().y * 0.6f;
    float outputHeight = ImGui::GetContentRegionAvail().y * 0.4f - 10.0f;

    // Editor
    ImGui::BeginChild("Editor", ImVec2(0, editorHeight), true);
    RenderEditor();
    ImGui::EndChild();

    ImGui::Separator();

    // Output
    ImGui::BeginChild("Output", ImVec2(0, outputHeight), true);
    RenderOutput();
    ImGui::EndChild();

    ImGui::End();

    // Dialogs
    if (m_ShowErrorDialog) {
        ImGui::OpenPopup("Error");
        if (ImGui::BeginPopupModal("Error", &m_ShowErrorDialog, 
                                    ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "%s", m_ErrorTitle.c_str());
            ImGui::Separator();
            ImGui::TextWrapped("%s", m_ErrorMessage.c_str());
            ImGui::Separator();
            if (ImGui::Button("OK", ImVec2(120, 0))) {
                m_ShowErrorDialog = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }

    // Template Dialog
    if (m_ShowTemplateDialog) {
        ImGui::OpenPopup("Templates");
        if (ImGui::BeginPopupModal("Templates", &m_ShowTemplateDialog, 
                                    ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Select a template:");
            ImGui::Separator();
            
            auto templates = m_TemplateManager->GetTemplates();
            for (const auto& tmpl : templates) {
                if (ImGui::Selectable(tmpl.name.c_str())) {
                    m_Editor.SetText(tmpl.code);
                    m_ShowTemplateDialog = false;
                    ImGui::CloseCurrentPopup();
                }
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("%s", tmpl.description.c_str());
                }
            }
            
            ImGui::Separator();
            if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                m_ShowTemplateDialog = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }

    // Font Settings Dialog
    if (m_ShowFontSettings) {
        ImGui::OpenPopup("Font Settings");
        if (ImGui::BeginPopupModal("Font Settings", &m_ShowFontSettings, 
                                    ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Font Configuration:");
            ImGui::Separator();
            
            bool changed = false;
            
            // Font size slider
            if (ImGui::SliderFloat("Font Size", &m_FontSize, 8.0f, 32.0f, "%.0f")) {
                changed = true;
            }
            
            // Font selection
            ImGui::Text("Font Family:");
            if (ImGui::BeginCombo("##FontFamily", m_AvailableFonts[m_SelectedFontIndex].c_str())) {
                for (size_t i = 0; i < m_AvailableFonts.size(); i++) {
                    bool is_selected = (m_SelectedFontIndex == static_cast<int>(i));
                    if (ImGui::Selectable(m_AvailableFonts[i].c_str(), is_selected)) {
                        m_SelectedFontIndex = static_cast<int>(i);
                        changed = true;
                    }
                    if (is_selected) {
                        ImGui::SetItemDefaultFocus();
                    }
                }
                ImGui::EndCombo();
            }
            
            ImGui::Separator();
            
            // Apply button
            if (ImGui::Button("Apply", ImVec2(120, 0))) {
                m_FontNeedsReload = true;
            }
            ImGui::SameLine();
            if (ImGui::Button("OK", ImVec2(120, 0))) {
                if (changed) {
                    m_FontNeedsReload = true;
                }
                m_ShowFontSettings = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                m_ShowFontSettings = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }
}

void Application::RenderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New", "Ctrl+N")) {
                HandleFileNew();
            }
            if (ImGui::MenuItem("Open...", "Ctrl+O")) {
                HandleFileOpen();
            }
            if (ImGui::MenuItem("Save", "Ctrl+S")) {
                HandleFileSave();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Alt+F4")) {
                glfwSetWindowShouldClose(m_Window, true);
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Undo", "Ctrl+Z", nullptr, m_Editor.CanUndo())) {
                m_Editor.Undo();
            }
            if (ImGui::MenuItem("Redo", "Ctrl+Y", nullptr, m_Editor.CanRedo())) {
                m_Editor.Redo();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Select All", "Ctrl+A")) {
                m_Editor.SelectAll();
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Templates")) {
            if (ImGui::MenuItem("Insert Template...")) {
                m_ShowTemplateDialog = true;
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
            if (ImGui::MenuItem("Font Settings...")) {
                m_ShowFontSettings = true;
            }
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}

void Application::RenderToolbar() {
    // Run button
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.7f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.8f, 0.3f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.1f, 0.6f, 0.1f, 1.0f));
    
    if (m_IsExecuting) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("▶ Run")) {
        HandleRun();
    }
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Run code (Ctrl+Enter)");
    }
    
    if (m_IsExecuting) {
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "⏳ Executing...");
    }
    
    ImGui::PopStyleColor(3);

    ImGui::SameLine();
    if (ImGui::Button("Clear Output")) {
        HandleClearOutput();
    }
}

void Application::RenderEditor() {
    auto cpos = m_Editor.GetCursorPosition();
    ImGui::Text("Line: %d, Column: %d | %d lines | %s", 
                cpos.mLine + 1, cpos.mColumn + 1,
                m_Editor.GetTotalLines(),
                m_Editor.IsOverwrite() ? "Ovr" : "Ins");

    ImGui::SameLine();
    ImGui::Text("| %s", m_Editor.CanUndo() ? "*" : " ");

    m_Editor.Render("TextEditor");
    
    // Check for Ctrl+Enter shortcut to run code
    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Enter) && !m_IsExecuting) {
        HandleRun();
    }
}

void Application::RenderOutput() {
    ImGui::Text("Output:");
    ImGui::Separator();

    if (!m_ExecutionOutput.empty() || !m_ExecutionError.empty()) {
        if (!m_ExecutionOutput.empty()) {
            ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "stdout:");
            ImGui::TextWrapped("%s", m_ExecutionOutput.c_str());
        }

        if (!m_ExecutionError.empty()) {
            if (!m_ExecutionOutput.empty()) {
                ImGui::Separator();
            }
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "stderr:");
            ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%s", m_ExecutionError.c_str());
        }

        ImGui::Separator();
        if (m_ExecutionSuccess) {
            ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.3f, 1.0f), 
                             "✓ Execution completed successfully");
        } else {
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), 
                             "✗ Execution failed");
        }
    } else {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), 
                          "No output yet. Run your code to see results.");
    }
}

void Application::HandleFileNew() {
    m_Editor.SetText("");
}

void Application::HandleFileOpen() {
    auto path = m_FileManager->ShowOpenDialog();
    if (path) {
        auto content = m_FileManager->ReadFile(*path);
        if (content) {
            m_Editor.SetText(*content);
        } else {
            ShowErrorDialog("File Error", "Failed to open file: " + *path);
        }
    }
}

void Application::HandleFileSave() {
    auto path = m_FileManager->ShowSaveDialog();
    if (path) {
        std::string content = m_Editor.GetText();
        if (!m_FileManager->WriteFile(*path, content)) {
            ShowErrorDialog("File Error", "Failed to save file: " + *path);
        }
    }
}

void Application::HandleRun() {
    std::string code = m_Editor.GetText();
    m_IsExecuting = true;
    
    auto result = m_Executor->Execute(code);
    
    m_ExecutionOutput = result.stdout;
    m_ExecutionError = result.stderr;
    m_ExecutionSuccess = result.success;
    m_IsExecuting = false;
}

void Application::HandleClearOutput() {
    m_ExecutionOutput.clear();
    m_ExecutionError.clear();
    m_ExecutionSuccess = false;
}

void Application::HandleTemplateSelection() {
    // TODO: Implement template selection dialog
}

void Application::HandleFontSettings() {
    // TODO: Implement font settings dialog
}

void Application::ShowErrorDialog(const std::string& title, const std::string& message) {
    m_ErrorTitle = title;
    m_ErrorMessage = message;
    m_ShowErrorDialog = true;
}

void Application::LoadAvailableFonts() {
    // Add default font
    m_AvailableFonts.push_back("Default");
    
    // Get monospace fonts from system
    FILE* pipe = popen("fc-list :spacing=100 family | cut -d: -f2 | cut -d, -f1 | sort -u", "r");
    if (pipe) {
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            std::string fontName = buffer;
            // Remove trailing newline
            if (!fontName.empty() && fontName.back() == '\n') {
                fontName.pop_back();
            }
            // Remove leading/trailing spaces
            size_t start = fontName.find_first_not_of(" \t");
            size_t end = fontName.find_last_not_of(" \t");
            if (start != std::string::npos && end != std::string::npos) {
                fontName = fontName.substr(start, end - start + 1);
                if (!fontName.empty()) {
                    m_AvailableFonts.push_back(fontName);
                }
            }
        }
        pclose(pipe);
    }
    
    // If no fonts found, add some common ones
    if (m_AvailableFonts.size() == 1) {
        m_AvailableFonts.push_back("DejaVu Sans Mono");
        m_AvailableFonts.push_back("Liberation Mono");
        m_AvailableFonts.push_back("Courier New");
    }
}

void Application::ApplyFontSettings() {
    ImGuiIO& io = ImGui::GetIO();
    
    // Clear existing fonts
    io.Fonts->Clear();
    
    if (m_SelectedFontIndex == 0 || m_SelectedFontIndex >= static_cast<int>(m_AvailableFonts.size())) {
        // Use default font with custom size
        ImFontConfig config;
        config.SizePixels = m_FontSize;
        m_CurrentFont = io.Fonts->AddFontDefault(&config);
    } else {
        // Try to load the selected font
        std::string fontName = m_AvailableFonts[m_SelectedFontIndex];
        
        // Get font path from fc-match
        std::string command = "fc-match -f '%{file}' '" + fontName + ":spacing=100'";
        FILE* pipe = popen(command.c_str(), "r");
        std::string fontPath;
        
        if (pipe) {
            char buffer[512];
            if (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
                fontPath = buffer;
            }
            pclose(pipe);
        }
        
        if (!fontPath.empty()) {
            m_CurrentFont = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), m_FontSize);
            if (!m_CurrentFont) {
                // Fallback to default with custom size
                ImFontConfig config;
                config.SizePixels = m_FontSize;
                m_CurrentFont = io.Fonts->AddFontDefault(&config);
            }
        } else {
            // Fallback to default with custom size
            ImFontConfig config;
            config.SizePixels = m_FontSize;
            m_CurrentFont = io.Fonts->AddFontDefault(&config);
        }
    }
    
    // Rebuild font atlas
    io.Fonts->Build();
    
    // Recreate device objects for the new font texture
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplOpenGL3_Init("#version 330");
}
