# Design

Decided 2026-12-22 after reading nxnative, the Eden, Ryubing and Kenji-NX forks, dynarmic and Hotel-Luigi, and after
listing what this game's program imports (`tools/survey_modules.py`).

| Layer | Choice |
|---|---|
| CPU | dynarmic (0BSD), one translator per emulated core, guest addresses equal to host addresses |
| Operating system | Our own Horizon kernel and services in C++. The game's `rtld` and `sdk` modules run as guest code, so the cut is at supervisor calls and service messages |
| Graphics | NVN implemented on Vulkan. `nvnBootstrapLoader` in the guest SDK is replaced; no GPU is emulated |
| Shaders | The game's compiled shaders translated to SPIR-V by Ryubing's translator (MIT), built as a small native library |
| Game files | LibHac (MIT) reads the player's XCI and NSPs in place; nothing is unpacked |

All of it is title-neutral and lives in `switchport`. This repository holds the title's identity, options, native
overrides and presentation.

## Why NVN and not GPU emulation

The game's only graphics import is `nvnBootstrapLoader`. An emulator lets the console's driver turn those calls into GPU
commands, then guesses from the commands what the game meant: which memory is a texture, when it changed, when the CPU
will read it back. NVN states all of that outright.

| Judged by | GPU emulation (Ryubing or Eden inside) | NVN on Vulkan |
|---|---|---|
| Soon playable | Sooner: it already draws the castle | Later: the calls the game uses have to be written |
| Correct | Inherits guesses, see the faults below | The game's own barriers and memory types are followed |
| Better than the original | Render targets are found by heuristics | Passes, targets and viewports arrive by name |
| Weak hardware | Command decoding, memory tracking and texture hashing every frame | A thin layer over Vulkan |
| Upkeep | A whole emulator fork to follow | Our own code, sized to the games it runs |

## Known faults in the earlier work, and what happens to each here

None of these was ever settled, and a cause named below is the earlier notes' claim until a run here confirms it.

| Fault | Noted cause | Here |
|---|---|---|
| Red title beams, warm castle (Eden) | A 32x32 half-float image copied on the GPU is read by the CPU, and the copy back to memory was never scheduled, so stale colours feed the lighting | The copy's destination is memory the game itself asked to read, and the copy writes that memory. There is no scheduling to forget. To be shown on the title screen |
| Red, pink and orange lines (Kenji-NX) | Integer buffer textures declared as float | Formats come from the texture the game registered, at translation time |
| Flicker (Eden) | Never found | Unknown. Watched for at the castle with consecutive captures |
| Overexposed scenes (nxnative) | The luminance histogram is cleared and filled with no barrier between | A barrier between dispatches that write the same buffer. The histogram did fail here, for another reason: the translator dropped atomic additions whose result is unused (switchport issue 0013) |
| Boot crash after the Snowdrop video on 1.6 (Eden) | Unknown; a call to address zero | 1.6 is the only version run, so it is met on the way to the title or not at all |
| Dark blocks on wet ground, black rectangles (nxnative) | Discarded pixels writing outputs; a second blend source treated as zero | Vulkan discards and blends with two sources natively |

Ryubing is the picture to compare with only after its beams have been looked at again on 1.6.

## The strongest alternative

Ryubing as a library, the way the Wind Waker HD port uses Cemu. It would show the castle sooner. It was turned down
because its picture depends on guesses, it brings a garbage-collected runtime into the frame loop, and each improvement
(60 fps, wide screens, fewer draws) would have to be found again underneath the driver.

What would change the decision: NVN on Vulkan not reaching a correct title screen for a reason that lies in the
approach, such as shaders that need the console driver's own memory layout in a way that cannot be supplied.

## Rules that follow

- Memory pools the game may touch from the CPU are the same memory for the GPU. Pools it may not touch are the
  graphics card's own.
- A picture fault is traced to the NVN call that carries it; there are no title checks in `switchport`.
- Options are read when used, so a change shows at once.
