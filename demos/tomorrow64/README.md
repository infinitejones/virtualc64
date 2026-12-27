# Tomorrow 64

Four C64 routines built on graphics ideas published after the 1980s. PAL, stock 64 KB, no cartridge needed.

`LOAD"*",8,1` then `RUN` from `dist/tomorrow64.d64`. Keys 1 to 4 pick a part, the joystick goes in port 2, SPACE returns to the menu.
Each part is also a single file in `dist/`.

![Frames captured from VICE](dist/preview.png)

## The parts

| Part | Idea and date | Computed live on the C64 | Prepared beforehand | Speed in emulation |
|---|---|---|---|---|
| **Radiance** | Radiance Cascades (Alexander Sannikov, about 2023), in the later "holographic" form (Freeman, Sannikov, Margel, arXiv 2505.02041, 2025) | Ray tracing of the room, all light transport, soft shadows, endless bounces, tone mapping | Cone weights, tone curve, dither characters, room layout | about 1.1 full solutions a second, screen updated twice in each |
| **Splat** | 3D Gaussian Splatting (Kerbl et al., SIGGRAPH 2023) | Rotation, projection, view-dependent brightness and drawing of 190 Gaussians | The Gaussians, trained by gradient descent on views of a procedural skull | about 4 images a second |
| **March** | Sphere tracing (Hart, 1996), polynomial smooth minimum (Inigo Quilez), distance-field soft shadow | Every pixel, on up to three CPUs at once | Small arithmetic tables | see below |
| **Flutter** | Growing Neural Cellular Automata (Mordvintsev et al., Distill, 2020) | Every update of every cell | The rule: 18 KB of learned table entries | up to 10 steps a second |

**Radiance**: the joystick takes over one lamp. **Splat**: the joystick turns and tilts the skull. **March**: the joystick steers (at half
vertical resolution while it moves), fire turns off the colours that show which CPU drew each row. **Flutter**: a butterfly grows
from nine cells. No picture is stored: each cell sees only its eight neighbours and adds up nine learned numbers per output bit.
The joystick aims, fire cuts a hole, and the creature regrows it.

Dithering in Radiance, Splat and March uses void-and-cluster patterns (Ulichney, 1993).

### March and the disk drives

March looks for 1541, 1570 or 1571 drives on devices 8 to 11 and uploads the ray marcher to the first two it finds. Each drive gets its own
serial wire and renders whole rows. A 1571 runs at 2 MHz while it computes. Nothing is read from disk while it runs.

| Helpers | Cycles per image | Images a second |
|---|---|---|
| none | 4.89 M | 0.20 |
| 1541 | 2.72 M | 0.36 |
| 1571 | 2.01 M | 0.49 |
| 1541 and 1571 | 1.58 M | 0.62 |
| two 1541s (measured in VirtualC64) | about 1.9 M | 0.51 |

The picture is the same, pixel for pixel, in every case. Row colours: cyan for the C64, yellow for the first drive, green for the second.

## Honest limits

- March is the part closest to what the late 1980s knew: Hart, Sandin and Kauffman ray traced fractals with distance estimates in 1989.
- No earlier C64 version of Radiance Cascades, Gaussian splatting or neural cellular automata turned up in a web search. CSDb could not be
  searched properly, so this is not a claim to be first. Drives have rendered for demos before, for example Freespin (Quiss, 2021).
- Everything here was tested in VICE 3.7.1 with emulated 1541 and 1571 drives, and in this repository's VirtualC64 core with one and two
  1541-II drives (VirtualC64 has no 1571). **None of it has run on real hardware yet.** The part most
  likely to need adjustment is March's serial transfer, which relies on exact timing in both the C64 and the drives.

## Hardware notes

- The image is a `.d64`, which both a Pi1541 and a 1571 can read.
- For March with both drives, set the Pi1541 to device 8 and the 1571 to device 9, or the other way round, and switch both on first.
- Unplug printers and other serial devices for March. Its protocol takes over the bus.
- NTSC machines are untested, and March's transfer timing assumes PAL.

## Building

`./build.sh` needs 64tass, python3 with numpy, scipy and pillow, and `c1541` from VICE. Retraining also needs PyTorch: `splat/fit.py`,
and `nca/train.py` followed by `nca/finetune.py`; `nca/evalrule.py` scores a rule. `common/vice.py` drives VICE for tests.
