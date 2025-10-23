# C++ Interview Practice - Quick Compile & Run Aliases
# Add these to your ~/.zshrc or ~/.bashrc file for easy access

# Quick compile and run for C++ interview practice
alias cpprun='cd /Users/daivikpurani/cpp-interview-practice && ./compile_and_run.sh'

# Alternative: using make
alias cppmake='cd /Users/daivikpurani/cpp-interview-practice && make run'

# Alternative: using cmake
alias cppcmake='cd /Users/daivikpurani/cpp-interview-practice && mkdir -p cmake-build && cd cmake-build && cmake .. && make && ./bin/CppInterviewPractice'

# Quick clean
alias cppclean='cd /Users/daivikpurani/cpp-interview-practice && make clean'

# Quick debug
alias cppdebug='cd /Users/daivikpurani/cpp-interview-practice && make debug'
