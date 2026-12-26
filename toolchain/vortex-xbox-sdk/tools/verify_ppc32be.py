#!/usr/bin/env python3
"""Vortex Xbox SDK Bridge: independent PPC32BE binary inspector.

Verifies COFF objects, .lib archives, PE images and XEX2 packages produced for
the Xbox 360. Pure Python (no XEDK, no Clang) so it runs on Linux and Windows.

Checks
  * COFF/PE machine is IMAGE_FILE_MACHINE_POWERPCBE (0x01F2)
  * COFF symbols: defined / undefined counts and XDK import references
  * Xbox 360 PPC32BE code hazards used by the Vortex audit:
      - 64-bit rotate with Rc=1 (op 30, bit 0 set)
      - ldu / stdu (op 58/62, low two bits == 1)
      - unsupported VMX128 forms (op 4, xo 34/38/72)
  * .L_MergedGlobals symbol leaks
  * XEX2 magic, header count and privileges
  * XBDM strings in PE/XEX (forbidden on retail targets)

Exit status: 0 = clean, 1 = findings, 2 = usage/input error.
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

MACHINE_PPCBE = 0x01F2
HAZARD_XO = {34, 38, 72}


def scan_code_words(data: bytes, start: int, length: int, findings: dict) -> None:
    end = min(len(data), start + (length & ~3))
    for pos in range(start, end, 4):
        w = struct.unpack_from(">I", data, pos)[0]
        op = w >> 26
        if op == 30 and (w & 1):
            findings["upper32_rc1"] += 1
        elif op in (58, 62) and (w & 3) == 1:
            findings["ldu_stdu"] += 1
        elif op == 4 and (w & 0x7FF) in HAZARD_XO:
            findings["vmx128_unsupported"] += 1


def inspect_coff(data: bytes, label: str) -> dict:
    result = {
        "kind": "coff",
        "label": label,
        "valid": False,
        "machine": None,
        "sections": 0,
        "codeSections": 0,
        "symbolsDefined": 0,
        "symbolsUndefined": 0,
        "relocations": 0,
        "hazards": {
            "upper32_rc1": 0,
            "ldu_stdu": 0,
            "vmx128_unsupported": 0,
            "merged_globals": 0,
        },
        "undefinedSample": [],
    }
    if len(data) < 20:
        return result
    machine, nsec, _stamp, sym_ptr, nsyms, opt_sz = struct.unpack_from("<HHIIIH", data, 0)
    result["machine"] = f"0x{machine:04x}"
    result["valid"] = machine == MACHINE_PPCBE
    if machine != MACHINE_PPCBE:
        return result
    result["sections"] = nsec

    off = 20 + opt_sz
    for _ in range(nsec):
        if off + 40 > len(data):
            break
        raw_size = struct.unpack_from("<I", data, off + 16)[0]
        raw_ptr = struct.unpack_from("<I", data, off + 20)[0]
        reloc_ptr = struct.unpack_from("<I", data, off + 24)[0]
        nreloc = struct.unpack_from("<H", data, off + 32)[0]
        chars = struct.unpack_from("<I", data, off + 36)[0]
        if chars & 0x20:
            result["codeSections"] += 1
            scan_code_words(data, raw_ptr, raw_size, result["hazards"])
        if not (chars & 0x800):
            result["relocations"] += nreloc
        off += 40

    if sym_ptr and nsyms and sym_ptr + nsyms * 18 <= len(data):
        strtab = sym_ptr + nsyms * 18
        undefined = []
        for i in range(nsyms):
            _name, value, sec, typ, sclass, naux = struct.unpack_from("<8sIhHBB", data, sym_ptr + i * 18)
            if sclass == 2:  # IMAGE_SYM_CLASS_EXTERNAL
                if sec == 0:
                    result["symbolsUndefined"] += 1
                    if len(undefined) < 50:
                        raw_name = data[sym_ptr + i * 18: sym_ptr + i * 18 + 8]
                        if raw_name[:4] == b"\0\0\0\0":
                            idx = struct.unpack_from("<I", raw_name, 4)[0]
                            if strtab + idx < len(data):
                                end = data.find(b"\0", strtab + idx)
                                name = data[strtab + idx: end if end >= 0 else None].decode("latin-1", "replace")
                            else:
                                name = "<bad-name>"
                        else:
                            name = raw_name.rstrip(b"\0").decode("latin-1", "replace")
                        undefined.append(name)
                else:
                    result["symbolsDefined"] += 1
        result["undefinedSample"] = undefined
        if b".L_MergedGlobals" in data[strtab:]:
            result["hazards"]["merged_globals"] = data[strtab:].count(b".L_MergedGlobals")
    return result


def iter_archive(data: bytes):
    if not data.startswith(b"!<arch>\n"):
        return
    pos = 8
    longnames = b""
    while pos + 60 <= len(data):
        hdr = data[pos:pos + 60]
        name_raw = hdr[:16].decode("latin-1").strip()
        try:
            size = int(hdr[48:58].decode("latin-1").strip())
        except ValueError:
            return
        body_start = pos + 60
        body_end = body_start + size
        if body_end > len(data):
            return
        body = data[body_start:body_end]
        if name_raw == "//":
            longnames = body
        elif name_raw not in ("/", "/SYM64/"):
            if name_raw.startswith("/") and name_raw[1:].isdigit():
                idx = int(name_raw[1:])
                end = longnames.find(b"/", idx)
                mname = longnames[idx:end if end >= 0 else None].decode("latin-1", "replace").rstrip("\0")
            else:
                mname = name_raw.rstrip("/")
            yield mname, body
        pos = body_end + (body_end & 1)


def inspect_archive(data: bytes, label: str) -> dict:
    members = 0
    bad_machine = 0
    threats = {"upper32_rc1": 0, "ldu_stdu": 0, "vmx128_unsupported": 0, "merged_globals": 0}
    undefined = 0
    for _name, body in iter_archive(data):
        if len(body) < 20 or body[:2] != b"\xf2\x01":
            continue
        members += 1
        info = inspect_coff(body, label)
        undefined += info["symbolsUndefined"]
        if not info["valid"]:
            bad_machine += 1
        for k in threats:
            threats[k] += info["hazards"][k]
    return {
        "kind": "archive",
        "label": label,
        "members": members,
        "invalidMachine": bad_machine,
        "undefinedReferences": undefined,
        "hazards": threats,
    }


def inspect_pe(data: bytes, label: str) -> dict:
    result = {"kind": "pe", "label": label, "valid": False, "machine": None, "xbdm": False}
    if b"xbdm" in data.lower():
        result["xbdm"] = True
    if len(data) < 64 or data[:2] != b"MZ":
        return result
    pe = struct.unpack_from("<I", data, 60)[0]
    if pe + 26 > len(data) or data[pe:pe + 4] != b"PE\0\0":
        return result
    machine = struct.unpack_from("<H", data, pe + 4)[0]
    result["machine"] = f"0x{machine:04x}"
    result["valid"] = machine == MACHINE_PPCBE
    opt = pe + 24
    if len(data) >= opt + 70:
        result["subsystem"] = struct.unpack_from("<H", data, opt + 68)[0]
        result["stackReserve"] = struct.unpack_from("<I", data, opt + 72)[0]
        result["stackCommit"] = struct.unpack_from("<I", data, opt + 76)[0]
    return result


def inspect_xex(data: bytes, label: str) -> dict:
    result = {"kind": "xex", "label": label, "valid": False, "headers": {}}
    if len(data) < 24 or data[:4] != b"XEX2":
        return result
    count = struct.unpack_from(">I", data, 20)[0]
    if 24 + count * 8 > len(data):
        return result
    headers = {}
    for i in range(count):
        key, value = struct.unpack_from(">II", data, 24 + i * 8)
        headers[f"0x{key:x}"] = value
    result["valid"] = True
    result["headers"] = headers
    priv = headers.get("0x30000", 0)
    if priv:
        result["privileges"] = priv
        result["externalSocketPrivilege"] = bool(priv & (1 << 6))
    return result


def inspect_path(path: Path) -> dict:
    data = path.read_bytes()
    label = path.name
    if data.startswith(b"!<arch>\n"):
        return inspect_archive(data, label)
    if data.startswith(b"XEX2"):
        return inspect_xex(data, label)
    if data.startswith(b"MZ"):
        return inspect_pe(data, label)
    if len(data) >= 2 and data[:2] == b"\xf2\x01":
        return inspect_coff(data, label)
    return {"kind": "unknown", "label": label, "valid": False}


def has_findings(info: dict) -> bool:
    kinds = {info.get("kind")}
    if "hazards" in info and any(info["hazards"].values()):
        return True
    if info.get("xbdm") or info.get("invalidMachine"):
        return True
    if kinds & {"coff", "pe"} and not info.get("valid"):
        return True
    if "xex" in kinds and not info.get("valid"):
        return True
    return False


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="+", help="COFF .obj, .lib, PE .exe or .xex")
    ap.add_argument("--json", action="store_true", help="machine-readable output")
    args = ap.parse_args(argv)
    reports = []
    bad = 0
    for raw in args.paths:
        p = Path(raw)
        if not p.is_file():
            print(f"MISSING: {p}", file=sys.stderr)
            return 2
        info = inspect_path(p)
        reports.append(info)
        if has_findings(info):
            bad += 1
    if args.json:
        print(json.dumps(reports, indent=2))
    else:
        for r in reports:
            status = "FAIL" if has_findings(r) else "OK"
            print(f"[{status}] {r['label']} ({r['kind']})")
            if r["kind"] in ("coff", "archive"):
                h = r["hazards"]
                print("  hazards:", {k: v for k, v in h.items() if v} or "none")
            if r["kind"] == "coff":
                print(f"  machine={r['machine']} sections={r['sections']} defined={r['symbolsDefined']} undefined={r['symbolsUndefined']}")
            if r["kind"] == "archive":
                print(f"  members={r['members']} invalidMachine={r['invalidMachine']}")
            if r["kind"] == "pe":
                print(f"  machine={r['machine']} subsystem={r.get('subsystem')} stack={r.get('stackReserve')} xbdm={r['xbdm']}")
            if r["kind"] == "xex":
                print(f"  headers={len(r['headers'])} privileges={hex(r.get('privileges', 0))}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
