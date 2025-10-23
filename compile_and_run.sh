#!/bin/bash

# C++ Interview Practice - Compile and Run Script
# This script compiles the C++ code and immediately runs it to display output

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Project directories
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$PROJECT_DIR/build"
SRC_DIR="$PROJECT_DIR/src"
INCLUDE_DIR="$PROJECT_DIR/include"

echo -e "${BLUE}=== C++ Interview Practice - Compile & Run ===${NC}"
echo -e "${YELLOW}Project directory: $PROJECT_DIR${NC}"

# Create build directory if it doesn't exist
if [ ! -d "$BUILD_DIR" ]; then
    echo -e "${YELLOW}Creating build directory...${NC}"
    mkdir -p "$BUILD_DIR"
fi

# Compile the program
echo -e "${YELLOW}Compiling C++ code...${NC}"
g++ -std=c++17 -g -O0 -I"$INCLUDE_DIR" -o "$BUILD_DIR/main" "$SRC_DIR/main.cpp"

if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Compilation successful!${NC}"
    echo -e "${BLUE}Running program...${NC}"
    echo -e "${BLUE}----------------------------------------${NC}"

    # Run the program
    "$BUILD_DIR/main"

    echo -e "${BLUE}----------------------------------------${NC}"
    echo -e "${GREEN}✓ Program execution completed!${NC}"
else
    echo -e "${RED}✗ Compilation failed!${NC}"
    exit 1
fi
