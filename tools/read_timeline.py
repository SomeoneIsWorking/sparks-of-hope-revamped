"""Shows where the time of a picture goes, from a running game's control channel (/timeline and /threads) or files
kept from it.

Prints the rate and pacing, how long each emulated core, the renderer and the graphics card were busy per picture,
and what each of the game's threads took. With --chain it walks back from each picture through what it waited for and
adds up what stood on that path; only shortening those makes pictures come sooner. With --picture it prints one typical
picture span by span.
"""

import argparse
import bisect
import collections
import pathlib
import sys
import urllib.request

import run_hidden

TICKS_PER_MS = 19200
CORES = 4
RENDERER, GRAPHICS_CARD, PRESENT = 4, 5, 6
TRACKS = ("core 0", "core 1", "core 2", "core 3", "renderer", "graphics")
STOPPED = ("preempted", "sleep", "objects", "mutex", "condition", "address", "host")
TIMED = ("condition", "address")

Span = collections.namedtuple("Span", "track id reason ready begin end woken_by", defaults=[0])
Step = collections.namedtuple("Step", "thread what core begin end")


def busy(spans: list[Span], start: int, stop: int) -> float:
    """Milliseconds within start..stop covered by at least one span."""
    covered, reached = 0, start
    for span in sorted(spans, key=lambda span: span.begin):
        end = min(span.end, stop)
        if end > reached:
            covered += end - max(span.begin, reached)
            reached = end
    return covered / TICKS_PER_MS


def chain(spans: list[Span], start: int, stop: int) -> list[Step]:
    """What the last picture waited for, latest first, back to `start`: the thread that ran, or what it stood for.

    A thread that only came round by its own timer had nothing before it: from there the path goes back to the thread it held up."""
    runs = collections.defaultdict(list)
    for span in sorted(spans, key=lambda span: span.begin):
        if span.track < CORES:
            runs[span.id].append(span)
    begins = {thread: [span.begin for span in mine] for thread, mine in runs.items()}

    def at(thread: int, time: int) -> int:
        return bisect.bisect_right(begins.get(thread, []), time) - 1

    presents = [span.end for span in spans if span.track == PRESENT]
    presenter = collections.Counter(
        span.id for span in spans if span.track < CORES for time in presents if span.begin <= time <= span.end)
    if not presenter:
        return []  # the thread that shows it is still in its turn, which is not in the timeline yet
    thread = presenter.most_common(1)[0][0]
    steps, held_up = [], []
    time, index = stop, at(thread, stop)
    while time > start and index >= 0:
        span = runs[thread][index]
        steps.append(Step(thread, "runs", span.track, span.begin, min(time, span.end)))
        before = runs[thread][index - 1] if index else None
        preempted = before is not None and before.reason == 0
        ready = before.end if preempted else min(span.ready, span.begin)
        steps.append(Step(thread, "waits for a core", None, ready, span.begin))
        time = ready
        waker = at(span.woken_by, time) if span.woken_by and not preempted else -1
        if waker >= 0:
            if before is not None:
                held_up.append((thread, index - 1, before.end))
            thread, index = span.woken_by, waker
        elif before is not None and STOPPED[before.reason] in TIMED and held_up:
            thread, index, since = held_up.pop()
            time = min(time, since)
        elif before is not None:
            since = min(before.end, time)
            if not preempted:
                steps.append(Step(thread, f"waits for the host ({STOPPED[before.reason]})", None, since, time))
            time, index = since, index - 1
        else:
            break
    return steps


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
    parser.add_argument("--chain", action="store_true", help="also print what the pictures waited for, one after another")
    parser.add_argument("--least", type=float, default=0.3, help="shortest span --picture shows, in ms (default %(default)g)")
    parser.add_argument("--saved", nargs=2, type=pathlib.Path, metavar=("TIMELINE", "THREADS"),
                        help="read these files, kept from /timeline and /threads, instead of a running game")
    arguments = parser.parse_args()

    def get(path: str) -> str:
        return urllib.request.urlopen(f"http://127.0.0.1:{arguments.port}{path}").read().decode()

    if arguments.saved:
        timeline, threads = (path.read_text() for path in arguments.saved)
    else:
        timeline, threads = get("/timeline"), get("/threads")
    spans = [Span(*map(int, line.split())) for line in timeline.splitlines()]
    names = thread_names(threads)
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
    if arguments.chain:
        print("the path from each picture back to the one before, ms a picture:")
        spent = collections.Counter()
        for before, after in zip(shown, shown[1:]):
            for step in chain([span for span in spans if span.end > before and span.begin <= after], before, after):
                spent[f"#{step.thread} {step.what}"] += max(step.end - max(step.begin, before), 0)
        for what, ticks in spent.most_common(20):
            print(f"  {ticks / TICKS_PER_MS / pictures:6.2f} {what}")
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
