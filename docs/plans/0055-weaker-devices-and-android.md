---
id: 0055
title: Weaker devices, perhaps Android handhelds such as the AYN Thor
status: in-progress
created: 2026-12-31
---

The user's idea (2026-12-31): the port could support weaker devices, perhaps Android handhelds such as the AYN Thor, which they do not own. Not scheduled:
the game runs well on their own devices. It widens the aim of plan 0030, which left playing on a phone out.

## PCs with slower processors

Issue 0038. What is left is better code for the hottest loops and functions: a second translation of each as one piece, with values
kept in registers throughout instead of written back after each block. First measure what share of a picture's time those have; plan 0004 found
no function above 1.8% of a walk.

## Android

- The game's code is made for ARM64, which these devices have, so most of it can run as it is, with only what calls the console's system replaced.
  The cost of translation goes away. This has to be built and proven in switchport; an ARM64 computer or a phone is enough for it.
- Drawing: the plain way (plan 0030) needs only what a tested phone's driver has, an Adreno 722. Its speed there is not known, and it copies the program's memory.
- Memory, heat and the graphics card's speed decide which devices can play it. A test build on such a device says more than its data sheet.
- Also needed: the app, its files and saves, packaging, and somebody with the device.

## First on the user's MacBook Air M2

The user has one (2026-12-31), and it takes jobs of agents. No game file or key goes there, so what needs the games waits until the user decides
otherwise. Asked with switchport's `tools/try_mac` (its `docs/try-mac.md`) on macOS 26.7.3:

| Asked | Answer |
|---|---|
| Can the games' code run directly, as part of the port's own process? | Not unchanged. The code uses register x18 as any other (45,209 places in Sparks of Hope, the decomps' `docs/notes/processor.md`), and macOS wiped it 1,300 times in five seconds. Below 4 GB nothing can be had, 0x1000000000 to 0x7000000000 is taken, and pages have 16 KB |
| Does macOS lend x18 to a thread? | Since 26.4 there is a call for it; switching on and off works, holding it for five seconds ended the trial with a trap |
| Can it run in Apple's hypervisor? | Yes. The console's own addresses, pages of 4 KB with their own rights, x18 left alone. The build signs itself for it |
| What does leaving the program cost there? | 770 ns for a call to the host and back |
| What does Vulkan on Metal (MoltenVK 1.4.2) lack? | `vertexInputDynamicState`, `nullDescriptor`, `robustBufferAccess2`, border colours of the game's own, the first vertex as the one that gives flat colours, clipping apart from clamping, restart in lists |

### Ways for the processor side

- **Apple's hypervisor**, as Ryujinx does it (MIT). The code runs unchanged at full speed. Every host function costs 770 ns, so those the game calls most
  must run inside the virtual processor: the calls that write drawing commands into a buffer are of that kind.
- **The code changed at load**, as nxnative does it (MIT), which plays both games on Macs at 60 pictures a second by its notes. Host functions cost
  next to nothing, but each use of x18, each exclusive loop and each jump table needs a rule of its own; its notes hold about sixty such cases.
- **Translation**, dynarmic's ARM64 side: the least new work and the slowest.

The first is taken. How often the games leave the program was counted with `/calls` in a large battle of Sparks of Hope (`scratch/scene-big`):

| | Calls a picture | At 770 ns each |
|---|---|---|
| all | 28,300 | 22 ms, more than a picture's 16.7 ms on one core |
| the ten most frequent, all NVN (addresses of buffers, handles, bindings, draws) | 24,700 | 19 ms |
| the rest, 1,260 system calls among them | 3,500 | 2.7 ms, over three cores |

So those ten have to run inside the virtual processor. They only look something up or write a command into a list, and the port's own code there is ARM64
too and leaves x18 alone, so it can run in the virtual processor as it is, on memory that both sides see at the same address; what needs the system,
such as a longer list, leaves it. This is a design, not yet tried. The title screen makes 3,200 calls.

switchport reads the program's memory at the program's own addresses. That can stay so: of the console's 512 GB, macOS leaves the last 64 GB, from
0x7000000000 on, free, and the program takes any place inside them. The 64 GB alias region has to be smaller there; the largest reservation known is the
12 GB of the engine's page allocator.

### Ways for drawing

- The plain way (plan 0030) over MoltenVK, with pipelines that hold their vertex layout, stand-in descriptors, and the missing border colours and flat
  colours done in shaders.
- A renderer on Metal, the user's idea. Isaac Marovitz's for Ryujinx, with its shader side, is kept in copies of Ryujinx under MIT
  (`sunsssyc/Ryujinx_Optime`, `src/Ryujinx.Graphics.Metal`); nxnative has NVN on Metal, also MIT. It would be a second renderer to keep up, so the
  layer is tried first.

No fan, so speed is measured after some minutes of play.

### Steps

1. switchport builds and its tests pass on the Mac; its card trial draws there.
2. A core that runs in the hypervisor beside the translating one, tested with small programs.
3. With the user's word on game files: the title screen.

### So far (2026-12-31)

switchport is at its branch `mac`.

- **Step 1.** The library, its .NET parts and its tests build on the Mac, and the tests that need no graphics card and no processor core run without a failure. The .NET build there
  runs in one process (`-m:1`): the sandbox of jobs keeps its helpers from talking to each other, and it then fails after five minutes without a word.
- `switchport_program_test` does not link: the shared translations of the dynarmic fork exist for x86-64 only. So the Mac has no core until step 2, and
  the translating one is not there to compare with.
- MoltenVK's card is found since the port asks for cards that sit on another interface. It is then refused for `VK_EXT_depth_clip_enable`, `VK_EXT_custom_border_color`,
  `VK_EXT_provoking_vertex`, `VK_EXT_primitive_topology_list_restart` and the shader objects or `vertexInputDynamicState`. Each needs a stand-in in the plain way.
- **Step 2.** `tools/try_mac` (`shared_space.cpp`) asks whether the hypervisor takes the whole 64 GB at the port's own addresses, and runs a function of the port. The core is built on the answer.
  Both are written since. The stand-ins are a fifth way of drawing, `narrow` (switchport's `docs/nvn.md`); on the M2 it passes the whole trial of
  `switchport_try_card` (2026-12-31): shared memory, vertices, blending, part of the channels. The core (`docs/translation.md`, On a Mac) has not been
  run a program yet: it builds and links on the M2, but the virtual machine was refused, as an M2 has no 40-bit addresses. switchport's branch `mac` now
  asks for 36 bits (not built yet). Paused on 2026-12-31 with no job waiting; next are `tools/try_mac` and a build with `switchport_program_test` on the Mac. Before `mac` becomes `main`, a build on Linux has to pass, with the tests of the graphics card and `narrow` looked at in
  the game on the Radeon.
