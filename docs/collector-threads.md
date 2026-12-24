# Collector threads

`src/sparks_of_hope/collector_threads.*` closes a race that is described in `external/decomp/docs/notes/collectors.md`: "LoadObjectGC Thread" and
"RuntimeDataPackGC Thread" are started before the event they wait for is made. On the console the gap is a few dozen instructions;
here code is translated when it first runs, which makes it far longer.

The repair puts the ten instructions in the right order: the event and the end flag first, the thread last.

To check: three sleeps (`svc #0xb`) put both threads into the making of the event at once, each in a page of its own reached by a jump:
30 ms after the thread's start, 60 ms at `main+0x144260` (the waiting thread has claimed the event) and 90 ms at `main+0x14c9b4` (the
event is marked as made, its pointer is not there yet). Without the repair every start then stops at `sdk+0x37fb04` (12 of 12 on the
ROG Ally); with it all go on (12 of 12).
