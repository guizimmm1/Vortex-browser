#!/usr/bin/env python3
"""Compile C/C++ to Xbox 360 PPC32BE objects with OpenXeChain LLVM 20.

Uses the repository's tools/build/xbox360-clang.cfg (same ABI profile as the
VelaBrowser build). Optional bridge headers are opt-in with --bridge-headers.
After compilation each object is checked by verify_ppc32be.py.

Requires Windows (clang.exe in the OpenXeChain package is PE x86-64).
Example:
  python toolchain/vortex-xbox-sdk/tools/compile_xbox.py \
      --bridge-headers platform/xbox360/runtime/c99_api.cpp -o out/c99_api.obj
"""
from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

BRIDGE = Path(__file__).resolve().parents[1]
ROOT = BRIDGE.parents[1]


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sources", nargs="+", help="C/C++ source files")
    ap.add_argument("--toolchain", type=Path, default=Path(os.environ.get("XC_TOOLCHAIN", ROOT / "toolchain/build-msvc-clean/bin")))
    ap.add_argument("--config", type=Path, default=ROOT / "tools/build/xbox360-clang.cfg")
    ap.add_argument("--bridge-headers", action="store_true", help="add toolchain/vortex-xbox-sdk/include to the include path")
    ap.add_argument("--out-dir", type=Path, default=ROOT / "out/xbox-bridge-obj")
    ap.add_argument("--extra", nargs=argparse.REMAINDER, default=[], help="extra clang flags")
    args = ap.parse_args(argv)

    clang = args.toolchain / "clang.exe"
    if not clang.is_file():
        print(f"ERROR: OpenXeChain clang.exe not found: {clang}", file=sys.stderr)
        return 2
    if sys.platform != "win32" and not os.environ.get("WINE"):
        print("ERROR: clang.exe is a Windows PE binary; run this on Windows (or via Wine).", file=sys.stderr)
        return 2
    args.out_dir.mkdir(parents=True, exist_ok=True)

    verify = BRIDGE / "tools/verify_ppc32be.py"
    results = []
    for src in map(Path, args.sources):
        src = src.resolve()
        obj = args.out_dir / (src.stem + ".obj")
        std = ["-std=c++14"] if src.suffix.lower() in (".cpp", ".cc", ".cxx") else ["-std=c11"]
        cmd = [str(clang), f"--config={args.config}", *std, "-O2", "-nostdinc",
               "-fms-extensions", "-fshort-wchar",
               "-mllvm", "-verify-machineinstrs", "-c", str(src), "-o", str(obj)]
        # Match the repository build: clang resource headers and the licensed XDK
        # CRT headers are needed even with -nostdinc. Bridge headers stay first.
        resource = args.toolchain.parent / "lib/clang/20/include"
        xedk = Path(os.environ.get("XEDK", r"C:\Program Files (x86)\Microsoft Xbox 360 SDK"))
        if args.bridge_headers:
            cmd += ["-I", str(BRIDGE / "include")]
        for inc in (resource, xedk / "include/xbox"):
            if inc.is_dir():
                cmd += ["-isystem", str(inc)]
        cmd += [str(x) for x in args.extra]
        print("compile:", " ".join(cmd), flush=True)
        rc = subprocess.run(cmd).returncode
        if rc != 0:
            print(f"FAILED compile: {src}", file=sys.stderr)
            return rc
        vrc = subprocess.run([sys.executable, str(verify), str(obj)]).returncode
        results.append((src.name, obj.name, vrc))
        if vrc != 0:
            print(f"FAILED verification: {obj}", file=sys.stderr)
            return vrc
    print(f"OK: {len(results)} object(s) compiled and verified in {args.out_dir}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
