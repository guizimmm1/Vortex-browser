#!/usr/bin/env python3
"""Inspect the Vortex Xbox SDK Bridge environment and report gaps.

Never prints credentials. Reports which parts come from this bridge, which from
OpenXeChain LLVM, and which still need a licensed XEDK installation.

  python toolchain/vortex-xbox-sdk/tools/sdk_env.py [--json]
Exit status: 0 if the bridge + compiler are usable for object compilation,
1 if a forkiller tool (OpenXeChain clang) is missing. XEDK is reported as a
separate, expected dependency.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SDK = Path(__file__).resolve().parents[1]
CLANG_SHA256 = "42ff3a7dbf91c239a2643a190730b85a919ba9cc8070453ca88c3f5b2c51a451"
# Files Vortex's build scripts request from the licensed XDK.
XEDK_TOOLS = ["bin/win32/cl.exe", "bin/win32/link.exe", "bin/win32/lib.exe",
              "bin/win32/imagexex.exe", "bin/win32/dumpbin.exe"]
XEDK_HEADERS = ["include/xbox/xtl.h", "include/xbox/d3d9.h", "include/xbox/xboxkrnl.h"]
XEDK_LIBS = ["xboxkrnl.lib", "xapilib.lib", "xmcore.lib", "xgraphics.lib",
             "d3d9.lib", "d3dx9.lib", "xnet.lib", "xaudio2.lib",
             "nuiapi.lib", "st.lib", "xhv2.lib"]


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    xedk = Path(os.environ.get("XEDK", r"C:\Program Files (x86)\Microsoft Xbox 360 SDK"))
    toolchain = Path(os.environ.get("XC_TOOLCHAIN", ROOT / "toolchain/build-msvc-clean/bin"))
    zip_path = ROOT / "OpenXeChain-LLVM20-Xbox360-Toolchain.zip"

    report = {
        "bridgeRoot": str(SDK),
        "bridgeHeaders": sorted(str(p.relative_to(SDK)) for p in (SDK / "include").rglob("*.h")),
        "openxechain": {
            "binDir": str(toolchain),
            "clang": (toolchain / "clang.exe").is_file(),
            "clangPlusPlus": (toolchain / "clang++.exe").is_file(),
            "llvmReadobj": (toolchain / "llvm-readobj.exe").is_file(),
            "llvmObjdump": (toolchain / "llvm-objdump.exe").is_file(),
            "zipPresent": zip_path.is_file(),
            "zipSha256Ok": (hashlib.sha256(zip_path.read_bytes()).hexdigest() == CLANG_SHA256) if zip_path.is_file() else None,
            "hostPlatform": sys.platform,
            "runnableHere": sys.platform == "win32" or bool(shutil.which("wine")),
        },
        "xedk": {
            "root": str(xedk),
            "present": xedk.is_dir(),
            "missingTools": [t for t in XEDK_TOOLS if not (xedk / t).is_file()],
            "missingHeaders": [h for h in XEDK_HEADERS if not (xedk / h).is_file()],
            "missingLibs": [l for l in XEDK_LIBS if not (xedk / "lib/xbox" / l).is_file()],
        },
        "hostTools": {
            "perl": bool(shutil.which("perl")),
            "ruby": bool(shutil.which("ruby")),
            "gperf": bool(shutil.which("gperf")),
            "python": bool(shutil.which(sys.executable)),
            "hostVc": bool(os.environ.get("XC_HOST_VC")),
            "hostSdk": (ROOT / "toolchain/host-sdk").is_dir() or bool(os.environ.get("XC_HOST_SDK")),
        },
    }
    report["canCompileObjects"] = all(
        report["openxechain"][k] for k in ("clang", "llvmReadobj", "llvmObjdump")) and report["openxechain"]["runnableHere"]
    report["canLinkAndPackXex"] = (
        report["xedk"]["present"] and not report["xedk"]["missingTools"]
        and not report["xedk"]["missingHeaders"] and not report["xedk"]["missingLibs"]
        and report["canCompileObjects"])

    if args.json:
        print(json.dumps(report, indent=2))
    else:
        ox = report["openxechain"]
        print(f"Bridge headers: {len(report['bridgeHeaders'])}")
        print(f"OpenXeChain clang.exe present: {ox['clang']} (runnable on this host: {ox['runnableHere']})")
        print(f"XEDK root: {report['xedk']['root']} present={report['xedk']['present']}")
        if report["xedk"]["missingTools"]:
            print("XEDK missing tools:", ", ".join(report["xedk"]["missingTools"]))
        if report["xedk"]["missingHeaders"]:
            print("XEDK missing headers:", ", ".join(report["xedk"]["missingHeaders"]))
        if report["xedk"]["missingLibs"]:
            print("XEDK missing libs:", ", ".join(report["xedk"]["missingLibs"]))
        ht = report["hostTools"]
        missing_host = [k for k, v in ht.items() if not v]
        print("Host tools missing:", ", ".join(missing_host) or "none")
        print(f"Can compile PPC32BE objects: {report['canCompileObjects']}")
        print(f"Can link and pack VelaBrowser.xex: {report['canLinkAndPackXex']}")
    ok = report["openxechain"]["clang"] and report["openxechain"]["llvmReadobj"]
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
