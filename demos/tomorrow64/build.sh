#!/bin/sh
# Rebuild every part and the disk image (needs 64tass, python3 with numpy, scipy and pillow, and VICE's c1541).
set -e
cd "$(dirname "$0")"
mkdir -p dist
for p in gi:radiance splat:splat march:march nca:flutter; do
  (./${p%:*}/build.sh && python3 common/pack.py ${p%:*}/${p%:*}.prg dist/${p#*:}.prg) &
done
wait
./menu/build.sh
cd dist
rm -f tomorrow64.d64
c1541 -format "tomorrow 64,26" d64 tomorrow64.d64 -attach tomorrow64.d64 \
  -write ../menu/menu.prg tomorrow64 -write radiance.prg radiance -write splat.prg splat \
  -write march.prg march -write flutter.prg flutter -list
