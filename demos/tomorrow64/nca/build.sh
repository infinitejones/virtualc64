#!/bin/sh
cd "$(dirname "$0")" && python3 gen.py && 64tass -q -a -B nca.asm -o nca.prg -l nca.lbl
