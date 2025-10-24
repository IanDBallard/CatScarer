#!/bin/bash

# Exit on error
set -e

# Find all source files
SRC_FILES=$(find src -name "*.cpp")

# Find all test files
TEST_FILES=$(find test -name "test_*.cpp")

# Compile and run each test
for test_file in $TEST_FILES; do
  echo "================================================================="
  echo "Running test: $test_file"
  echo "================================================================="
  g++ -std=c++17 -I src -I test -I .pio/libdeps/native/Unity/src/ -D PIO_UNIT_TESTING $test_file $SRC_FILES .pio/libdeps/native/Unity/src/unity.c -o test_runner
  ./test_runner
  echo ""
done

echo "================================================================="
echo "All tests passed!"
echo "================================================================="

# Clean up
rm test_runner
