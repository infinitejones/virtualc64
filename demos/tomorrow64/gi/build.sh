#!/bin/sh
cd "$(dirname "$0")" && python3 gen.py && 64tass -q -a -B gi.asm -o gi.prg -l gi.lbl
