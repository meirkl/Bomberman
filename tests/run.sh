#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -f "$out/blasts" "$out/routes"; rmdir "$out"' EXIT
flags=(-std=c++23 -IBomberman -isystem Bomberman/3rdPartyLibs/include)
clang++ "${flags[@]}" tests/BlastTests.cpp -o "$out/blasts"
"$out/blasts"
clang++ "${flags[@]}" tests/SmartMoveTests.cpp Bomberman/{SmartEnemy,SmartMove}.cpp -o "$out/routes"
"$out/routes"
