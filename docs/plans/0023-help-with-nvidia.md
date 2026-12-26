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
- Part 2, tried on one phone on 2026-12-26 with a small app that has no game data (switchport bdc6bec, `android/card-trial`, built by its
  `tools/build_card_trial.py`). It tries small work with shader objects and descriptor buffers, and with pipelines and descriptor sets.
  - HONOR VKJ-NX9, Adreno 722, Qualcomm's driver 0x80320050, Vulkan 1.3.284: it has neither shader objects nor descriptor buffers, so the NVIDIA fault
    cannot show there. Pipelines and descriptor sets pass.
  - That driver also lacks VK_EXT_extended_dynamic_state3 and both ways to share the program's memory, so the port itself could not start on it.
  - On the desktop's Radeon RX 6700 XT both ways pass, as `switchport_try_card`. On an NVIDIA card that tool tries both ways without the game.
  - Left: a phone whose driver has both extensions. No emulator is installed here, and one could not show a phone maker's driver anyway.
- The second way of drawing also serves drivers without shader objects, and the validation layer sees what shaders read only with it (switchport
  `docs/nvn.md`). Dropping it costs both, so a fix may instead only change what NVIDIA cards get by default.
- The user wanted the phone try done (2026-12-26); done as above.
