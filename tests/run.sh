#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
if [[ "$(uname -s)" == Darwin ]]; then source ./setup-sfml-mac.sh; fi
cmake -S . -B .mac-build/headless-3.1 -DBUILD_GAME=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build .mac-build/headless-3.1 --parallel 5
ctest --test-dir .mac-build/headless-3.1 --output-on-failure
