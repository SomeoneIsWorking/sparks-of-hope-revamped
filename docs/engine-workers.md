# Engine workers

`src/sparks_of_hope/engine_workers.*` owns how many threads share the work of a picture. The console's game has three, one for each core a
program may use. With four, walking on Beacon Beach on the ROG Ally shows 2 to 3 more pictures a second. `SPARKS_WORKERS` sets 3 or 4.

How the engine keeps its workers is in `external/decomp/docs/notes/jobs.md`. A fourth needs three things, all done before the
program starts:

- the count in the engine's start-up code;
- a larger table for the workers' graphics contexts, in a page from `Process::add_page`;
- a fourth emulated core (`GameOptions::cores`), which the engine asks for by itself.

To check: `/threads` lists "Short Task 3" on core 3, and `tools/read_timeline.py` shows how the work is shared.
