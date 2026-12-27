#!/usr/bin/env python3
"""
Golden Paint — Long-Running Autonomous Bug-Hunter & ASan/UBSan Audit Runner
---------------------------------------------------------------------------
Compiles Golden Paint with AddressSanitizer + UndefinedBehaviorSanitizer
(optional, enabled by default) and runs continuous fuzzing + deterministic
tests for minutes or hours, producing a mega log + Markdown report.

Examples:
  python3 goldenPaint/scripts/run_bug_hunter.py --seconds 30
  python3 goldenPaint/scripts/run_bug_hunter.py --minutes 30
  python3 goldenPaint/scripts/run_bug_hunter.py --hours 4
"""

import argparse
import datetime
import os
import subprocess
import sys
from pathlib import Path


def run_cmd(cmd, env, log_file, cwd=None):
    header = f"\n$ {' '.join(cmd)}\n"
    print(header, end="", flush=True)
    log_file.write(header)
    log_file.flush()
    proc = subprocess.Popen(
        cmd,
        cwd=cwd,
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1,
    )
    assert proc.stdout is not None
    for line in proc.stdout:
        print(line, end="", flush=True)
        log_file.write(line)
        log_file.flush()
    return proc.wait()


def main() -> int:
    parser = argparse.ArgumentParser(description="Golden Paint Long-Running Bug-Hunter")
    parser.add_argument("--seconds", type=float, default=0.0, help="Run duration in seconds")
    parser.add_argument("--minutes", type=float, default=0.0, help="Run duration in minutes")
    parser.add_argument("--hours", type=float, default=0.0, help="Run duration in hours")
    parser.add_argument("--seed", type=int, default=0, help="PRNG seed (0 = random timestamp)")
    parser.add_argument("--no-asan", action="store_true", help="Use standard Release build instead of ASan+UBSan")
    args = parser.parse_args()

    total_seconds = args.seconds + args.minutes * 60.0 + args.hours * 3600.0
    if total_seconds <= 0.0:
        total_seconds = 60.0

    repo_dir = Path(__file__).resolve().parent.parent
    build_dir = repo_dir / ("build" if args.no_asan else "build-asan")
    report_md = repo_dir / "bug_hunter_report.md"
    raw_log = repo_dir / "bug_hunter.log"

    env = os.environ.copy()
    env["QT_QPA_PLATFORM"] = "offscreen"
    env["ASAN_OPTIONS"] = "detect_leaks=0:halt_on_error=0:abort_on_error=0:print_stacktrace=1"
    env["UBSAN_OPTIONS"] = "print_stacktrace=1:halt_on_error=0"

    with raw_log.open("w", encoding="utf-8") as lf:
        lf.write(f"=== Golden Paint Mega Bug-Hunter Log ({datetime.datetime.now().isoformat()}) ===\n")
        lf.write(f"Build dir: {build_dir}\n")
        lf.write(f"Sanitizers: {'OFF (Release)' if args.no_asan else 'ON (ASan + UBSan)'}\n")
        lf.write(f"Target duration: {total_seconds:.1f}s\n")

        cmake_cfg = [
            "cmake", "-S", str(repo_dir), "-B", str(build_dir), "-G", "Ninja",
            "-DCMAKE_BUILD_TYPE=RelWithDebInfo" if not args.no_asan else "-DCMAKE_BUILD_TYPE=Release",
        ]
        if not args.no_asan:
            flags = "-fsanitize=address,undefined -fno-omit-frame-pointer -g"
            cmake_cfg += [
                f"-DCMAKE_CXX_FLAGS={flags}",
                f"-DCMAKE_EXE_LINKER_FLAGS={flags}",
            ]

        rc = run_cmd(cmake_cfg, env, lf)
        if rc != 0:
            return rc

        rc = run_cmd(["cmake", "--build", str(build_dir), f"-j{os.cpu_count() or 4}"], env, lf)
        if rc != 0:
            return rc

        rc_tests = run_cmd(
            ["ctest", "--test-dir", str(build_dir), "--output-on-failure", "--verbose"], env, lf
        )

        hunter_cmd = [
            str(build_dir / "bug_hunter"),
            "--seconds", str(total_seconds),
            "--report", str(report_md),
        ]
        if args.seed != 0:
            hunter_cmd += ["--seed", str(args.seed)]

        rc_fuzz = run_cmd(hunter_cmd, env, lf)

    log_text = raw_log.read_text(encoding="utf-8", errors="replace")
    sanitizer_hits = [
        ln for ln in log_text.splitlines()
        if "runtime error:" in ln or "ERROR: AddressSanitizer" in ln or "ERROR: LeakSanitizer" in ln
    ]
    if sanitizer_hits and report_md.exists():
        with report_md.open("a", encoding="utf-8") as rf:
            rf.write(f"\n## Sanitizer Findings ({len(sanitizer_hits)})\n\n```\n")
            rf.write("\n".join(sanitizer_hits[:50]))
            rf.write("\n```\n")

    print(f"\nSanitizer findings: {len(sanitizer_hits)}")
    print(f"Mega Markdown report saved to: {report_md}")
    print(f"Full raw log saved to:         {raw_log}")
    return 0 if (rc_tests == 0 and rc_fuzz == 0 and not sanitizer_hits) else 1


if __name__ == "__main__":
    sys.exit(main())
