#!/bin/bash
set -eu
cd "$(dirname "$0")"
if [[ ! -x .mac-build/Bomberman ]]; then ./build-mac.sh; fi
cd Bomberman
exec ../.mac-build/Bomberman
