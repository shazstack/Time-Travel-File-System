#!/bin/bash
# run.sh — compile and run the filesystem project

# Exit immediately if a command fails
set -e

# Compiler and flags
CXX=g++
CXXFLAGS="-std=c++17 -Wall -Wextra -O2"

# Source and output
SRC="filesystem.cpp"
OUT="filesystem"

# Compile
echo "Compiling $SRC..."
$CXX $CXXFLAGS $SRC -o $OUT

# Run
echo "Running $OUT..."
./$OUT
