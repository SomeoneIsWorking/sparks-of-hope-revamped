---
id: 0003
title: The game ended by itself once while starting
status: open
symptom: the process is gone during the first minute, exit code 0, no crash dump
state_items: [S001]
tags: [start-up]
created: 2026-12-23
updated: 2026-12-23
---

Seen once on the ROG Ally, in a hidden run with three workers, the build of switchport's issue 0015. The next run replaced the log,
so the cause is not known. Exit code 0 means the program stopped itself or had a fault, which the port did not tell apart.

Since then 28 starts up to loading the map went well (12 with four workers, 16 with three).

- A fault now ends the port with an error message and exit code 1.
- To look into it again: the log says "stopped:" with the registers and the call chain.
