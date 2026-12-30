#!/usr/bin/env sh
set -eu

if [ -z "${VITASDK:-}" ]; then
    echo "Set VITASDK to your VitaSDK installation first." >&2
    exit 1
fi

export PATH="$VITASDK/bin:$PATH"
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
cmake --build build --parallel
printf '\nVPK ready: %s\n' "$(pwd)/build/fable_vita.vpk"
