# C++ Interview Practice Environment

This is a complete C++ development environment set up for interview practice with debugging capabilities.

## 🛠️ Installed Tools

- **Compiler**: Apple Clang++ 17.0.0 (via Xcode)
- **Build Tools**: Make, CMake 4.0.3
- **Debugger**: GDB 16.3
- **Package Manager**: Homebrew 4.6.15

## 📁 Project Structure

```
cpp-interview-practice/
├── src/                    # Source files
│   └── main.cpp           # Main practice file with common algorithms
├── include/               # Header files
│   └── interview_utils.h  # Utility functions
├── build/                 # Make build output
├── cmake-build/           # CMake build output
├── tests/                 # Test files (for future use)
├── examples/              # Example problems (for future use)
├── .vscode/               # VS Code configuration
│   ├── tasks.json         # Build tasks
│   ├── launch.json        # Debug configuration
│   ├── c_cpp_properties.json # IntelliSense settings
│   └── settings.json      # Editor settings
├── Makefile              # Make build configuration
└── CMakeLists.txt        # CMake build configuration
```

## 🚀 Quick Start

### Using Make (Recommended for quick builds)
```bash
cd ~/cpp-interview-practice

# Build the project
make all

# Build and run
make run

# Build and debug with GDB
make debug

# Clean build files
make clean

# Show help
make help
```

### Using CMake (Recommended for larger projects)
```bash
cd ~/cpp-interview-practice

# Create build directory and configure
mkdir -p cmake-build && cd cmake-build
cmake ..

# Build
make

# Run
./bin/CppInterviewPractice
```

## 🐛 Debugging

### Command Line Debugging
```bash
# Build with debug symbols
make all

# Start debugging session
make debug
# or
gdb ./build/main
```

### VS Code Debugging
1. Open the project in VS Code
2. Press `F5` or go to Run → Start Debugging
3. Set breakpoints by clicking in the left margin
4. Use the debug console and variables panel

## 📝 Practice Problems Included

The `main.cpp` file includes implementations of common interview problems:

1. **Two Sum** - Find two numbers that add up to target
2. **Binary Search** - Search in sorted array
3. **Reverse Linked List** - Reverse a singly linked list
4. **Maximum Subarray** - Kadane's algorithm

## 🔧 VS Code Extensions Recommended

Install these VS Code extensions for the best experience:

1. **C/C++** (ms-vscode.cpptools) - IntelliSense, debugging, code browsing
2. **C/C++ Extension Pack** (ms-vscode.cpptools-extension-pack) - Complete C++ toolkit
3. **CMake Tools** (ms-vscode.cmake-tools) - CMake integration
4. **Code Runner** (formulahendry.code-runner) - Run code snippets

## 🎯 Next Steps

1. **Practice Problems**: Add your own solutions to `src/` directory
2. **Test Cases**: Create test files in `tests/` directory
3. **Examples**: Add example problems in `examples/` directory
4. **Customize**: Modify compiler flags in `Makefile` or `CMakeLists.txt`

## 📚 Common Interview Topics to Practice

- Arrays and Strings
- Linked Lists
- Trees and Graphs
- Dynamic Programming
- Sorting and Searching
- Hash Tables
- Stacks and Queues
- Recursion
- Bit Manipulation
- System Design (for senior positions)

## 🐛 Troubleshooting

### GDB Permission Issues
If you encounter permission issues with GDB on macOS:
```bash
# Codesign GDB (run once)
codesign -s gdb-cert /opt/homebrew/bin/gdb
```

### Compiler Warnings
The current code has minor warnings about signed/unsigned comparisons. These are good to fix in practice!

Happy coding and good luck with your interviews! 🚀
