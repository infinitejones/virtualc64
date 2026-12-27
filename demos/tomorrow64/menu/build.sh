#!/bin/sh
cd "$(dirname "$0")" && 64tass -q -a -B menu.asm -o menu.prg -l menu.lbl
