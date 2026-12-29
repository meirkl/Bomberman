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
mkdir -p obj
sources=(../Bomberman/*.cpp Thor-2.0/src/{FrameAnimation,Timer,StopWatch}.cpp)
objects=()
for source in "${sources[@]}"; do
    objects+=("obj/$(basename "$source" .cpp).o")
done
printf '%s\0' "${sources[@]}" | xargs -0 -P 5 -n 1 bash -c '
    clang++ -std=c++14 -O2 -DNDEBUG -isystem SFML-2.6.2/include -isystem ../Bomberman/3rdPartyLibs/include -c "$1" -o "obj/$(basename "$1" .cpp).o"
' _
clang++ "${objects[@]}" -Lruntime -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system -Wl,-rpath,@executable_path/runtime -o Bomberman
