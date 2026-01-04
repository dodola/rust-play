#pragma once

#include "TextEditor.h"
#include "Executor.h"
#include "FileManager.h"
#include "TemplateManager.h"
#include <string>
#include <memory>
#include <optional>

struct GLFWwindow;

class Application {
public:
    Application();
    ~Application();

    bool Initialize();
    void Run();
    void Shutdown();

private:
    void RenderUI();
    void RenderMenuBar();
    void RenderToolbar();
    void RenderEditor();
    void RenderOutput();
    
    void HandleFileNew();
    void HandleFileOpen();
    void HandleFileSave();
    void HandleRun();
    void HandleClearOutput();
    void HandleTemplateSelection();
    void HandleFontSettings();
    
    void ShowErrorDialog(const std::string& title, const std::string& message);

private:
    GLFWwindow* m_Window;
    TextEditor m_Editor;
    std::unique_ptr<Executor> m_Executor;
    std::unique_ptr<FileManager> m_FileManager;
    std::unique_ptr<TemplateManager> m_TemplateManager;
    
    // UI State
    bool m_ShowTemplateDialog;
    bool m_ShowFontSettings;
    bool m_ShowErrorDialog;
    std::string m_ErrorTitle;
    std::string m_ErrorMessage;
    
    // Execution state
    bool m_IsExecuting;
    std::string m_ExecutionOutput;
    std::string m_ExecutionError;
    bool m_ExecutionSuccess;
    
    // Font settings
    float m_FontSize;
    bool m_UseMonospace;
    std::vector<std::string> m_AvailableFonts;
    int m_SelectedFontIndex;
    ImFont* m_CurrentFont;
    bool m_FontNeedsReload;
    
    // Window size
    int m_WindowWidth;
    int m_WindowHeight;
    
    // Helper methods
    void LoadAvailableFonts();
    void ApplyFontSettings();
};
