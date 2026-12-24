---
id: 0012
title: The game's threads as threads of the PC
status: planned
created: 2026-12-24
---

Asked on 2026-12-24: whether the game's threading can be native.

It can. Today the game's threads take turns on four threads of the PC, one for each core of the console, in the console's order of
priority. The scheduler and its locks are already native code; the four cores are what is emulated. A PC with 8 or 16 threads leaves
the rest unused for the game's own code, and a ready thread can wait although the PC has a free core: in the winter world 4 ms of a
picture of 20.7.

## Design

1. Each thread of the game gets a thread of the PC with a processor state of its own; the PC's system decides where it runs.
   Translated code shared by all of them, made for the first minutes' stutter, is what makes this possible: before, each core
   translated for itself.
2. The game's locks, condition variables and address waits put the PC's thread to sleep directly, and take the kernel's
   lock only when a thread really has to wait.
3. The console's priorities become the PC's, so that sound and drawing go before loading.

## Risks

- On the console two threads of one core never run at the same moment. Code that relies on it breaks here, rarely and at random.
  The number of threads that run at once stays an option until long runs show no difference.
- An earlier trial, letting threads take any idle one of the four cores, gave 55.2 and 53.7 pictures a second against 54.7 and 50.0, with
  more processor time: inside the spread, not landed. That trial still had one translation cache for each core.

- With the shared translations the same trial does pay: 2 to 3 pictures a second more, landed on 2026-12-24 (plan 0004). Two more threads of the PC
  beside the four brought nothing on top, so this plan has little left to win in those scenes: about 1 ms of waiting, most of it handing over.
- The program never asks which core it is on, so it keeps no data for each core (`external/decomp/docs/notes/threads.md`).

## Proof

A small test without the game first: many threads with the kernel's locks, for right results and time. Then the winter world and the walk on
Beacon Beach on the ROG Ally, before and after, alone on the machine.
