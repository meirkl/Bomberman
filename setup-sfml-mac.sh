#!/bin/bash
# Sourced by both Mac builds from the repository root.
set -eu
export PATH="$PWD/.mac-build/tools/cmake/data/bin:$PATH"
if ! command -v cmake >/dev/null || ! cmake --version | awk 'NR==1 {split($3,v,".");exit !(v[1]>3 || (v[1]==3 && v[2]>=22))}'; then
    python3 -m pip install --target .mac-build/tools cmake==3.31.6
fi
case "$(uname -m)" in
    arm64) arch=arm64; digest=cf0dcb874d2ab4faec574913108b9fdec094a419aea62c2260d2d590799b3861 ;;
    x86_64) arch=64-bit; digest=aab52820938fd40d8fc778d8d2f48f26f1297560453a4fbc63171ab750d49e2b ;;
    *) echo "Unsupported Mac architecture" >&2; exit 1 ;;
esac
sdk=".mac-build/$arch/SFML-3.1.0"
if [[ ! -f "$sdk/.verified" ]]; then
    mkdir -p ".mac-build/$arch"
    archive=".mac-build/$arch/SFML-3.1.0.tar.gz"
    curl -fLsS --retry 2 "https://github.com/SFML/SFML/releases/download/3.1.0/SFML-3.1.0-macOS-clang-$arch.tar.gz" -o "$archive"
    echo "$digest  $archive" | shasum -a 256 -c -
    tar xzf "$archive" -C ".mac-build/$arch"
    touch "$sdk/.verified"
fi
export SFML_DIR="$PWD/$sdk/lib/cmake/SFML"
