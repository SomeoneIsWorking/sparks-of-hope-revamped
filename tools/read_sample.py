"""Shows the samples of a frame that a run left in its log, step by step.

With a second log, of the same scene on a card that draws it right, only the steps show where the first log has nothing
but zeros and the second has not, or the other way round, or where a value is not a number. Texels are hexadecimal, formats
are Vulkan's numbers.
"""

import argparse
import re
from dataclasses import dataclass, field
from pathlib import Path

LINE = re.compile(r"\[sample\] (?:(\d+):((?: [0-9a-f]{16})*)|(\d+) ((?:format|buffer)[^:]*):(.*)|(the frame ends))\s*$")
# How the texels of Vulkan's floating formats part into numbers: bits of the exponent and of the fraction.
HALVES = {76, 83, 97}
WHOLES = {100, 103, 106, 109, 126, 130}


@dataclass
class Step:
    number: int
    shaders: str
    results: list[tuple[str, list[str]]] = field(default_factory=list)


def read_samples(log: Path) -> list[list[Step]]:
    samples: list[list[Step]] = [[]]
    steps: dict[int, Step] = {}
    for line in log.read_text(errors="replace").splitlines():
        found = LINE.search(line)
        if not found:
            continue
        number, shaders, result, what, values, _ = found.groups()
        if number:
            if number == "1" and samples[-1]:
                samples.append([])
            steps[int(number)] = Step(int(number), shaders.strip())
            samples[-1].append(steps[int(number)])
        elif result and int(result) in steps:
            steps[int(result)].results.append((what, values.replace(" all ", " ").split()))
    return [sample for sample in samples if sample]


def is_zero(values: list[str]) -> bool:
    return all(set(value) == {"0"} for value in values)


def has_no_number(what: str, values: list[str]) -> bool:
    kind = re.match(r"format (\d+)", what)
    if kind and int(kind[1]) in HALVES:
        parts = [int(value[at : at + 4], 16) for value in values for at in range(0, len(value), 4)]
        return any(part & 0x7C00 == 0x7C00 for part in parts)
    if kind and int(kind[1]) in WHOLES:
        parts = [int(value[at : at + 8], 16) for value in values for at in range(0, len(value), 8)]
        return any(part & 0x7F800000 == 0x7F800000 for part in parts)
    return False


def keep_by_work(sample: list[Step]) -> dict[tuple[str, int, int], tuple[str, list[str]]]:
    """Results by shaders, how often they came before, and place among the step's results."""
    seen: dict[str, int] = {}
    kept = {}
    for step in sample:
        turn = seen[step.shaders] = seen.get(step.shaders, 0) + 1
        for place, result in enumerate(step.results):
            kept[step.shaders, turn, place] = result
    return kept


def show(step: Step, what: str, values: list[str], note: str = "") -> None:
    print(f"{step.number:4} {step.shaders[:33]:33} {what}: {' '.join(values)}{note}")


def compare(sample: list[Step], other: list[Step]) -> None:
    right = keep_by_work(other)
    seen: dict[str, int] = {}
    for step in sample:
        turn = seen[step.shaders] = seen.get(step.shaders, 0) + 1
        for place, (what, values) in enumerate(step.results):
            match = right.get((step.shaders, turn, place))
            if has_no_number(what, values):
                show(step, what, values, "   NOT A NUMBER")
            elif match and is_zero(values) != is_zero(match[1]):
                show(step, what, values, f"   ELSEWHERE {' '.join(match[1])}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("log", type=Path)
    parser.add_argument("other", type=Path, nargs="?", help="a log of the same scene where it is drawn right")
    parser.add_argument("--sample", type=int, default=1, help="which of the log's samples, counted from 1")
    arguments = parser.parse_args()
    sample = read_samples(arguments.log)[arguments.sample - 1]
    if arguments.other:
        compare(sample, read_samples(arguments.other)[0])
        return
    for step in sample:
        for what, values in step.results or [("nothing", [])]:
            show(step, what, values)


if __name__ == "__main__":
    main()
