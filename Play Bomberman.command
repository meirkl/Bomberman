#!/bin/bash
set -eu
cd "$(dirname "$0")"
./build-mac.sh
cd Bomberman
exec ../.mac-build/build-3.1/Bomberman
