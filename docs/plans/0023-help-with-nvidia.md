---
id: 0023
title: Help from outside to find the NVIDIA fault
status: in-progress
created: 2026-12-26
---

The user's ideas (2026-12-26). Nobody here has an NVIDIA card, so the fault of issues 0014 and 0020 is worked around, not found.

1. A GitHub issue asks for help from someone who has an NVIDIA card and Claude, with a prompt that lets their Claude find and fix the fault.
   The aim is to drop the second way of drawing, the one like Ryujinx's (plan 0016).
2. Try the port's first way of drawing on phones. They have no NVIDIA graphics, but the same fault may show there.

## Progress

- Part 1: the prompt is `docs/nvidia-help.md`. GitHub issue 4 asks for help with it since 2026-12-26. Left: someone who takes it up.
- Part 2, looked at and not started. There is no Android build of the port or switchport. The driver's account in issue 0020 points at memory
  NVIDIA's driver seems to keep for itself, which another maker's driver would not share. A fault of the port's own could still show on a phone, so the
  cheap try is a small Vulkan program without the game that uses shader objects and descriptor buffers. Whether the drivers of the phones at hand have
  both is not checked.
- The second way of drawing also serves drivers without shader objects, and the validation layer sees what shaders read only with it (switchport
  `docs/nvn.md`). Dropping it costs both, so a fix may instead only change what NVIDIA cards get by default.
- The user wants the phone try done (2026-12-26).
