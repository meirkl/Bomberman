#!/bin/bash
set -eu
cd "$(dirname "$0")"
source ./setup-sfml-mac.sh
build=".mac-build/build-3.1"
cmake -S . -B "$build" -DSFML_DIR="$SFML_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$build" --parallel 5
ctest --test-dir "$build" --output-on-failure
