"""Shows where the time of a picture goes, from a running game's control channel (/timeline and /threads).

Prints the rate and pacing, how long each emulated core, the renderer and the graphics card were busy per picture,
and what each of the game's threads took. With --picture it also prints one typical picture span by span.
"""

import argparse
import collections
import sys
import urllib.request

import run_hidden

TICKS_PER_MS = 19200
CORES = 4
RENDERER, GRAPHICS_CARD, PRESENT = 4, 5, 6
TRACKS = ("core 0", "core 1", "core 2", "core 3", "renderer", "graphics")
STOPPED = ("preempted", "sleep", "objects", "mutex", "condition", "address", "host")

Span = collections.namedtuple("Span", "track id reason ready begin end")


def busy(spans: list[Span], start: int, stop: int) -> float:
    """Milliseconds within start..stop covered by at least one span."""
    covered, reached = 0, start
    for span in sorted(spans, key=lambda span: span.begin):
        end = min(span.end, stop)
        if end > reached:
            covered += end - max(span.begin, reached)
            reached = end
    return covered / TICKS_PER_MS


def thread_names(text: str) -> dict[int, str]:
    names = {}
    for line in text.splitlines():
        if line.startswith("#"):
            words = line.split()
            names[int(words[0][1:])] = f"{words[1]} priority {words[3]}"
    return names


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--port", default=run_hidden.CONTROL_PORT, help="the run's control port (default %(default)s)")
    parser.add_argument("--seconds", type=float, default=4, help="how far back to look (default %(default)g)")
    parser.add_argument("--picture", action="store_true", help="also print the spans of one typical picture")
    parser.add_argument("--least", type=float, default=0.3, help="shortest span --picture shows, in ms (default %(default)g)")
    arguments = parser.parse_args()

    def get(path: str) -> str:
        return urllib.request.urlopen(f"http://127.0.0.1:{arguments.port}{path}").read().decode()

    spans = [Span(*map(int, line.split())) for line in get("/timeline").splitlines()]
    names = thread_names(get("/threads"))
    shown = [span.end for span in spans if span.track == PRESENT]
    shown = [time for time in shown if time >= shown[-1] - arguments.seconds * 1000 * TICKS_PER_MS]
    if len(shown) < 2:
        raise SystemExit("no pictures in that time")
    start, stop, pictures = shown[0], shown[-1], len(shown) - 1
    spans = [span for span in spans if span.end > start and span.begin < stop]
    gaps = sorted((after - before) / TICKS_PER_MS for before, after in zip(shown, shown[1:]))
    rate = pictures * 1000 * TICKS_PER_MS / (stop - start)
    print(f"{rate:.1f} pictures a second; ms between two: median {gaps[pictures // 2]:.1f}, "
          f"90% within {gaps[int(pictures * 0.9)]:.1f}, longest {gaps[-1]:.1f}")
    for track, name in enumerate(TRACKS):
        mine = [span for span in spans if span.track == track]
        print(f"{name:9} busy {busy(mine, start, stop) / pictures:6.2f} ms a picture, {len(mine) / pictures:.0f} spans")
    threads = collections.defaultdict(list)
    for span in spans:
        if span.track < CORES:
            threads[span.id].append(span)
    ran = {thread: busy(mine, start, stop) / pictures for thread, mine in threads.items()}
    for thread in sorted(ran, key=ran.get, reverse=True)[:16]:
        waits = sorted((span.begin - span.ready) / TICKS_PER_MS for span in threads[thread])
        print(f"  #{thread:<3} {names.get(thread, ''):28} {ran[thread]:6.2f} ms in {len(waits) / pictures:5.1f} runs; "
              f"started {waits[len(waits) // 2]:.3f} ms after it could, 95% within {waits[int(len(waits) * 0.95)]:.3f}")
    if arguments.picture:
        middle = sorted(range(pictures), key=lambda index: shown[index + 1] - shown[index])[pictures // 2]
        begin, end = shown[middle], shown[middle + 1]
        for span in sorted(spans, key=lambda span: span.begin):
            if span.end <= begin or span.begin >= end or span.end - span.begin < arguments.least * TICKS_PER_MS:
                continue
            what = f"#{span.id} until {STOPPED[span.reason]}" if span.track < CORES else ""
            if span.track < PRESENT:
                print(f"  {(span.begin - begin) / TICKS_PER_MS:6.2f} to {(span.end - begin) / TICKS_PER_MS:6.2f} "
                      f"{TRACKS[span.track]:9} {what}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
