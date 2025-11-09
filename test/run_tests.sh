#!/bin/bash

# Exit immediately if a command exits with a non-zero status.
set -e

# --- Configuration ---
UNITY_PATH=".pio/libdeps/native/Unity/src"
IRREMOTE_PATH=".pio/libdeps/native/IRremote/src"
UNITY_SRC="$UNITY_PATH/unity.c"
MOCKS_PATH="test/mocks"
SRC_PATH="src"

# --- Compiler and Flags ---
CXX="g++"
CXX_FLAGS="-std=gnu++11"
INCLUDE_PATHS="-I $SRC_PATH -I $MOCKS_PATH -I $UNITY_PATH -I $IRREMOTE_PATH"

# --- Find and run tests ---
echo "Running CatScarer Test Suite..."

# Find all source files in src, excluding main.cpp and IRRemote.cpp
source_files=$(find $SRC_PATH -name "*.cpp" ! -name "main.cpp" ! -name "IRRemote.cpp")

for test_file in test/test_*.cpp; do
    test_name=$(basename "$test_file" .cpp)
    executable="test/${test_name}.out"

    echo "--- Building $test_name ---"

    $CXX $CXX_FLAGS $INCLUDE_PATHS \
        "$test_file" \
        $source_files \
        "$MOCKS_PATH/Arduino.cpp" \
        "$MOCKS_PATH/FakeIRRemote.cpp" \
        "$UNITY_SRC" \
        -o "$executable"

    echo "--- Running $test_name ---"
    "./$executable"
    echo "--- $test_name: PASSED ---"
    echo ""
    rm "$executable"
done

echo "All tests passed successfully!"
