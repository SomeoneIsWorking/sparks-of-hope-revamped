---
id: 0010
title: A Windows version
status: in-progress
created: 2026-12-24
---

Asked for on 2026-12-24 (passed on by the coordinating session) as the next step after the first release.

## Design

- Cross-compiled on Linux with the shared `target-platform` (llvm-mingw Clang), as a ZIP with the program and what it needs beside it; it needs
  nothing but Windows 10 and a Vulkan driver.
- The two .NET libraries are compiled ahead of time for Windows on Linux: `dotnet publish -r win-x64` with `lld-link` and Microsoft's libraries
  from `xwin`.
- The game's addresses stay the process's own. Other things may already lie in the low 512 GB of a Windows process, so the console's regions
  are put where there is room.
- Windows drivers rarely place Vulkan memory at a chosen address. There the driver takes the game's own pages (`VK_EXT_external_memory_host`).
- The updater, the settings and the setup window are the same as on Linux.

## Steps

1. The .NET libraries as DLLs.
2. Memory, graphics memory and the build in switchport.
3. The program under Wine: setup window, title, a battle, as a user with an accent in the name and in the folder.
4. The ZIP, its checks, an update of itself under Wine.
5. A real Windows PC, which no agent has: a player reported on 2026-12-25 that 0.1.2 runs well on Windows 11 with an AMD card. NVIDIA is issue 0020.

## Progress

- 2026-12-24: steps 1 to 4 work under Wine 11 on the ROG Ally, as user Łukasz from "Łukasz's games": setup window, title and menus at 60 pictures
  a second, the save on Beacon Beach, walking, into a battle and a move in it. The ZIP of version 0.0.8 updated itself to 0.0.9 from a trial server.
- Beacon Beach runs at about 30 pictures a second under Wine: AMD's Linux driver looks through all lent pages at each submission. Windows
  keeps such pages fixed, so this says nothing about Windows.
- Open: step 5, a real Windows PC.
