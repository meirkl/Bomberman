#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p .mac-build
cd .mac-build
sfml=SFML-2.6.2
if [[ ! -d "$sfml" ]]; then
    curl -fLsS https://www.sfml-dev.org/files/SFML-2.6.2-macOS-clang-arm64.tar.gz -o sfml.tar.gz
    tar xzf sfml.tar.gz
fi
if [[ ! -d Thor-2.0 ]]; then
    curl -fLsS https://codeload.github.com/Bromeon/Thor/tar.gz/refs/tags/v2.0 -o thor.tar.gz
    tar xzf thor.tar.gz
fi
[[ -d Frameworks ]] || ln -s "$sfml/extlibs" Frameworks
mkdir -p runtime
cp -R "$sfml/lib/." runtime/
export PATH="$PWD/tools/cmake/data/bin:$PATH"
if ! command -v cmake >/dev/null; then
    python3 -m pip install --target tools cmake==3.31.6
fi
cmake -S .. -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 5
ctest --test-dir build --output-on-failure
