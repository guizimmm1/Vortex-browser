#!/usr/bin/env python3
"""Static audit of the bridge headers: declared APIs only, no implementations.

Fails if a header defines a function body, carries a fake kernel stub, or lacks
an include guard. Also prints the number of declared entry points per header.
Run: python toolchain/vortex-xbox-sdk/tools/check_headers.py
"""
from __future__ import annotations
import re
import sys
from pathlib import Path

INC = Path(__file__).resolve().parents[1] / "include"
FORBIDDEN = [r"\breturn\b", r"\bstatic\s+inline\b", r"__asm", r"\bmov\s+[a-z]+\s*,", r"\bKeBugCheckEx\s*\(", r"\bDbgPrint\s*\("]

def main() -> int:
    bad = 0
    total = 0
    for h in sorted(INC.glob("*.h")):
        text = h.read_text(encoding="utf-8", errors="replace")
        protos = len(re.findall(r"VX_DECLSPEC_IMPORT", text))
        total += protos
        problems = []
        if "#ifndef" not in text or "#endif" not in text:
            problems.append("missing include guard")
        for pat in FORBIDDEN:
            if re.search(pat, text):
                problems.append(f"forbidden pattern {pat}")
        if "DECLARATION ONLY" not in text:
            problems.append("missing DECLARATION ONLY notice")
        print(f"{'FAIL' if problems else 'OK  '} {h.relative_to(INC)}: {protos} declarations" + (f" ({'; '.join(problems)})" if problems else ""))
        if problems:
            bad += 1
    print(f"HEADERS: {len(list(INC.glob('*.h')))} files, {total} declarations, {bad} problem files")
    return 1 if bad else 0

if __name__ == "__main__":
    sys.exit(main())
