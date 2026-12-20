#!/bin/bash
# Rebuilds site/firmware.js + site/firmware.wasm from the real firmware sources (../matrix_clock).
# Needs Emscripten (https://emscripten.org): git clone emsdk, ./emsdk install latest, ./emsdk activate latest.
set -e
EMSDK_QUIET=1 . "${EMSDK:-$HOME/emsdk}/emsdk_env.sh"
cd "$(dirname "$0")"
em++ -std=gnu++17 -O2 -I../preview_sim/stub -I../matrix_clock wasm_main.cpp -o site/firmware.js \
  -sMODULARIZE=1 -sEXPORT_NAME=FirmwareModule -sALLOW_MEMORY_GROWTH=1 -sENVIRONMENT=web \
  -sEXPORTED_RUNTIME_METHODS=ccall,cwrap,HEAPU8,UTF8ToString -sEXPORTED_FUNCTIONS=_malloc,_free
