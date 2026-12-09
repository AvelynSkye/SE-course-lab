"""Small mutation fuzzer for the repaired csv_fuzz_target.exe; Python 3.8+.

Usage: python tests/run_fuzz.py BUILD_DIR [--iterations 300]
       python tests/run_fuzz.py BUILD_DIR --replay tests/fuzz_crashes/id_null.bin

Replay succeeds only when the known pre-fix crash input exits safely.
The pre-fix crash-reproduction script is preserved in lab4/test/修复前测试副本.zip.
"""

import argparse
import hashlib
import random
import subprocess
from pathlib import Path


def execute(target: Path, data: bytes) -> int:
    try:
        return subprocess.run(
            [str(target)], input=data, capture_output=True, timeout=5, check=False
        ).returncode
    except subprocess.TimeoutExpired:
        return 124


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("build_dir", type=Path)
    parser.add_argument("--iterations", type=int, default=300)
    parser.add_argument("--replay", type=Path)
    args = parser.parse_args()
    target = args.build_dir / "csv_fuzz_target.exe"
    if args.replay:
        data = args.replay.read_bytes()
        code = execute(target, data)
        safe_exit = code == 0
        print(
            f"replay={args.replay} bytes={data!r} exit_code={code} "
            f"safe_exit={safe_exit}"
        )
        if not safe_exit:
            raise SystemExit(1)
        return

    rng = random.Random(20261208)
    corpus = [b"Nx", b"I0", b"Btrue", b'C"a,b"', b"C1,2,3"]
    alphabet = b"0123456789-+xtrue,\"\n"
    crashes = {}
    timeouts = 0
    for number in range(args.iterations):
        base = bytearray(rng.choice(corpus))
        position = rng.randrange(1, len(base) + 1)
        op = rng.randrange(3)
        if op == 0 and position < len(base):
            base[position] = rng.choice(alphabet)
        elif op == 1:
            base.insert(position, rng.choice(alphabet))
        elif position < len(base):
            del base[position]
        data = bytes(base)
        code = execute(target, data)
        if code == 124:
            timeouts += 1
            print(f"TIMEOUT iteration={number + 1} input={data!r}")
        if code not in (0, 124):
            key = code
            if key not in crashes:
                crashes[key] = data
                path = Path(__file__).parent / "fuzz_crashes" / "id_null.bin"
                path.parent.mkdir(exist_ok=True)
                path.write_bytes(data)
                print(
                    f"CRASH iteration={number + 1} exit_code={code} "
                    f"input={data!r} sha256={hashlib.sha256(data).hexdigest()} "
                    f"saved={path}"
                )
    print(
        f"executions={args.iterations} unique_exit_codes={len(crashes)} "
        f"timeouts={timeouts}"
    )


if __name__ == "__main__":
    main()
