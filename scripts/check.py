"""Checks the examples.

python scripts/check.py          the copies of the shared code are equal to shared/
python scripts/check.py --copy   copies shared/ into all projects
python scripts/check.py --run    runs the projects in Renode and compares with output/*.txt
"""

import pathlib
import re
import subprocess
import sys
import threading

ROOT = pathlib.Path(__file__).resolve().parent.parent
TIMEOUT = 900  # seconds for one environment, with the first download of its packages


def check_copies(copy):
    ok = True
    for master in sorted((ROOT / "shared").rglob("*.[ch]")):
        library = master.parent.name
        for target in sorted(ROOT.glob(f"*/*/lib/{library}/{master.name}")):
            if target.read_text("utf-8") == master.read_text("utf-8"):
                continue
            if copy:
                target.write_text(master.read_text("utf-8"), "utf-8", newline="\n")
                print("copied", target.relative_to(ROOT))
            else:
                print("DIFFERENT", target.relative_to(ROOT))
                ok = False
    return ok


def differs(path):
    """The numbers in this output are different in each run: only count the lines"""
    return "# The numbers differ from run to run" in path.read_text("utf-8")


def expected_lines(path):
    lines = path.read_text("utf-8").splitlines()
    return [line.strip() for line in lines if line.strip() and not line.startswith("#")]


def run(project, env, expected, only_count=False):
    """Starts the firmware in Renode and stops it when it has printed enough lines."""
    process = subprocess.Popen(
        ["pio", "run", "-d", str(project), "-e", env, "-t", "upload"],
        stdin=subprocess.DEVNULL,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        encoding="utf-8",
        errors="replace",
        start_new_session=True,
    )
    timer = threading.Timer(TIMEOUT, stop, [process])
    timer.start()
    log, lines = [], []
    try:
        for line in process.stdout:
            log.append(line)
            match = re.search(r"\[INFO\] \w+: \[virt: .*?\)\] (.*)", line)
            if match and match.group(1).strip():
                lines.append(match.group(1).strip())
                if len(lines) == len(expected):
                    break
    finally:
        timer.cancel()
        stop(process)
    # Two jobs at the same millisecond may print in any order
    if sorted(lines) == sorted(expected) or (only_count and len(lines) == len(expected)):
        print("ok", project.relative_to(ROOT), env)
        return True
    print("FAILED", project.relative_to(ROOT), env)
    print("".join(log[-40:]))
    print("expected:", *expected, sep="\n  ")
    return False


def stop(process):
    try:
        import os
        import signal

        os.killpg(process.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass


def main():
    ok = check_copies("--copy" in sys.argv)
    if "--run" in sys.argv:
        for path in sorted(ROOT.glob("*/*/output/*.txt")):
            ok = run(path.parent.parent, path.stem, expected_lines(path), differs(path)) and ok
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
