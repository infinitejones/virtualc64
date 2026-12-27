#!/bin/sh
cd "$(dirname "$0")" && python3 gen.py && 64tass -q -a -B march.asm -o march.prg -l march.lbl
