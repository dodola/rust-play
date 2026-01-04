# Rust Playground C++

A desktop Rust code playground with a graphical user interface built using C++ and ImGui. Write, edit, and execute Rust code snippets with syntax highlighting and real-time output display.

## Features

- **Advanced Code Editor**: Full-featured text editor with Rust syntax highlighting
  - Line numbers and syntax coloring
  - Undo/Redo support
  - Text selection and clipboard operations
  - Keyboard shortcuts (Ctrl+Z, Ctrl+Y, Ctrl+A, etc.)
- **Instant Execution**: Compile and run Rust code with a single click or **Ctrl+Enter**
- **Font Customization**: Adjustable font size and family selection
- **File Management**: Open and save Rust source files
- **Code Templates**: Quick-start templates for common Rust patterns
- **Split View**: Editor (60%) and output panel (40%) layout
- **Cross-Platform**: Works on Linux, macOS, and Windows

## Prerequisites

- **C++ Compiler**: GCC/Clang with C++17 support
- **CMake**: Version 3.10 or higher
- **OpenGL**: Version 3.3 or higher
- **GLFW3**: Window and input handling
- **Rust Toolchain**: Required for code execution
  - Install from [rustup.rs](https://rustup.rs/)
  - The application requires `rustc` to be available in your PATH

## Building

```bash
# Clone the repository
git clone <repository-url>
cd rust-playground-cpp

# Build the project
./build.sh

# Or manually with CMake
mkdir -p build
cd build
cmake ..
make
```

## Usage

Run the application:

```bash
./build/RustPlayground
```

### Quick Start

1. Launch the application
2. The editor starts with a "Hello, World!" template
3. Click the **▶ Run** button or press **Ctrl+Enter** to execute the code
4. View the output in the bottom panel

### Keyboard Shortcuts

**Editor:**
- `Ctrl + Z` - Undo
- `Ctrl + Y` - Redo
- `Ctrl + A` - Select All
- `Ctrl + Enter` - Run code

**File Operations:**
- `Ctrl + N` - New file
- `Ctrl + O` - Open file
- `Ctrl + S` - Save file

### Menu Options

**File Menu:**
- New - Create a new empty file
- Open - Load a Rust source file
- Save - Save current code to a file
- Exit - Close the application

**Edit Menu:**
- Undo/Redo - Revert or reapply changes
- Select All - Select all text in the editor

**Templates Menu:**
- Insert Template - Choose from predefined code templates

**View Menu:**
- Font Settings - Customize editor font size and family

## Project Structure

```
rust-playground-cpp/
├── src_cpp/
│   ├── main.cpp              # Application entry point
│   ├── Application.cpp/h     # Main application class
│   ├── TextEditor.cpp/h      # Advanced text editor
│   ├── Executor.cpp/h        # Code execution engine
│   ├── FileManager.cpp/h     # File operations
│   ├── TemplateManager.cpp/h # Code templates
├── external/
│   └── imgui/                # ImGui library
├── build/                    # Build output
├── CMakeLists.txt           # CMake configuration
├── build.sh                 # Build script
└── README.md
```

## Architecture

The application is structured into modular components:

- **Application**: Main application loop and UI rendering
- **TextEditor**: Advanced text editor with syntax highlighting
- **Executor**: Handles Rust code compilation and execution
- **FileManager**: File I/O operations with native dialogs
- **TemplateManager**: Predefined code templates

## Dependencies

- **ImGui**: Immediate mode GUI framework
- **GLFW3**: Window and input handling
- **OpenGL**: Graphics rendering
- **Native File Dialog**: System file dialogs

## Error Handling

The application handles various error scenarios:

- **Rustc Not Found**: Displays error if Rust compiler is not installed
- **Compilation Errors**: Shows detailed compiler error messages in the output panel
- **Runtime Errors**: Captures and displays program stderr
- **File I/O Errors**: Shows error dialogs for file operation failures

## Troubleshooting

### "Rustc not found" error

Ensure Rust is installed and `rustc` is in your PATH:

```bash
rustc --version
```

If not found, install Rust from [rustup.rs](https://rustup.rs/)

### Build errors

Make sure you have all required dependencies:

```bash
# Ubuntu/Debian
sudo apt-get install build-essential cmake libglfw3-dev libgl1-mesa-dev

# macOS
brew install cmake glfw

# Fedora
sudo dnf install gcc-c++ cmake glfw-devel mesa-libGL-devel
```

## License

[Add your license information here]

## Acknowledgments

- Built with [Dear ImGui](https://github.com/ocornut/imgui)
- Text editor based on [ImGuiColorTextEdit](https://github.com/BalazsJako/ImGuiColorTextEdit)
- Inspired by the official [Rust Playground](https://play.rust-lang.org/)
