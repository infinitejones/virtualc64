#!/bin/sh
cd "$(dirname "$0")" && python3 gen.py && 64tass -q -a -B splat.asm -o splat.prg -l splat.lbl
