# C++ Interview Practice - Quick Compile & Run

## Quick Start

### Method 1: Direct Script (Recommended)

```bash
./compile_and_run.sh
```

### Method 2: Using Make

```bash
make run
```

### Method 3: Using CMake

```bash
mkdir -p cmake-build && cd cmake-build && cmake .. && make && ./bin/CppInterviewPractice
```

## Setting Up Aliases (Optional)

To add convenient shortcuts to your shell, run:

```bash
# Add aliases to your shell configuration
cat setup_aliases.sh >> ~/.zshrc  # For zsh
# or
cat setup_aliases.sh >> ~/.bashrc  # For bash

# Reload your shell configuration
source ~/.zshrc  # For zsh
# or
source ~/.bashrc  # For bash
```

After setting up aliases, you can use:

- `cpprun` - Quick compile and run
- `cppmake` - Using make
- `cppcmake` - Using cmake
- `cppclean` - Clean build files
- `cppdebug` - Debug with gdb

## What the Script Does

1. **Compiles** your C++ code with proper flags (`-std=c++17 -Wall -Wextra -g -O0`)
2. **Runs** the program immediately
3. **Shows** colored output for better readability
4. **Handles** errors gracefully

## Current Output

When you run the script, you'll see:

```
=== C++ Interview Practice ===
Two Sum: [0, 1]
Binary Search: Found 7 at index 3
Maximum Subarray Sum: 6

All tests completed!
```
