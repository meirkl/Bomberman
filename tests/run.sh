#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
export PATH="$PWD/.mac-build/tools/cmake/data/bin:$PATH"
cmake -S . -B .mac-build/headless -DBUILD_GAME=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build .mac-build/headless --parallel 5
ctest --test-dir .mac-build/headless --output-on-failure
