#!/usr/bin/env python3
"""Self-tests for verify_ppc32be.py using synthetic COFF/XEX fixtures.

Run: python toolchain/vortex-xbox-sdk/tools/test_verify.py
"""
from __future__ import annotations

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify_ppc32be as v  # noqa: E402


def make_coff(code_words: list[int], symbols: list[tuple[str, int, int]], merged: bool = False) -> bytes:
    header = struct.pack("<HHIIIHH", 0x01F2, 1, 0, 0, 0, 0, 0)
    code = b"".join(struct.pack(">I", w) for w in code_words)
    raw_ptr = 20 + 40
    sym_ptr = raw_ptr + len(code)
    sym_ptr = (sym_ptr + 3) & ~3
    strings = b"\0"
    symtab = b""
    for name, section, sclass in symbols:
        if len(name) <= 8:
            raw = name.encode().ljust(8, b"\0")
        else:
            off = len(strings)
            strings += name.encode() + b"\0"
            raw = struct.pack("<II", 0, off)
        symtab += struct.pack("<8sIhHBB", raw, 0, section, 0, sclass, 0)
    if merged:
        name = b".L_MergedGlobals"
        off = len(strings)
        strings += name + b"\0"
        symtab += struct.pack("<8sIhHBB", struct.pack("<II", 0, off), 0, 1, 0, 3, 0)
    # pad header with correct symbol pointer
    header = struct.pack("<HHIIIHH", 0x01F2, 1, 0, sym_ptr, len(symtab) // 18, 0, 0)
    nsec = 1
    sec = struct.pack("<8sIIIIIIHHI", b".text\0\0\0", 0, 0, len(code), raw_ptr, 0, 0, 0, 0, 0x60000020)
    blob = header + sec + code
    pad = sym_ptr - len(blob)
    blob += b"\0" * pad + symtab + strings
    return blob


class VerifyTests(unittest.TestCase):
    def test_clean_object(self):
        # li r3, 1  (addi r3,0,1); blr (0x4E800020)
        obj = make_coff([0x38600001, 0x4E800020], [("vortex_main", 1, 2)], merged=False)
        info = v.inspect_coff(obj, "clean.obj")
        self.assertTrue(info["valid"])
        self.assertEqual(info["hazards"]["upper32_rc1"], 0)
        self.assertEqual(info["hazards"]["merged_globals"], 0)
        self.assertFalse(v.has_findings(info))

    def test_hazards(self):
        rldicl_rc1 = (30 << 26) | 1          # op 30, Rc=1
        ldu = (58 << 26) | 1                 # op 58, low bits 1
        vmx_bad = (4 << 26) | 34             # op 4, xo 34
        obj = make_coff([rldicl_rc1, ldu, vmx_bad], [("bad", 1, 2)], merged=True)
        info = v.inspect_coff(obj, "bad.obj")
        self.assertEqual(info["hazards"]["upper32_rc1"], 1)
        self.assertEqual(info["hazards"]["ldu_stdu"], 1)
        self.assertEqual(info["hazards"]["vmx128_unsupported"], 1)
        self.assertEqual(info["hazards"]["merged_globals"], 1)
        self.assertTrue(v.has_findings(info))

    def test_wrong_machine_rejected(self):
        obj = bytearray(make_coff([0x4E800020], [("x", 1, 2)]))
        obj[0:2] = struct.pack("<H", 0x8664)  # x86-64
        info = v.inspect_coff(bytes(obj), "wrong.obj")
        self.assertFalse(info["valid"])
        self.assertTrue(v.has_findings(info))

    def test_undefined_symbols(self):
        obj = make_coff([0x4E800020], [("KeBugCheck", 0, 2)])
        info = v.inspect_coff(obj, "undef.obj")
        self.assertEqual(info["symbolsUndefined"], 1)
        self.assertIn("KeBugCheck", info["undefinedSample"])

    def test_xex_headers(self):
        xex = b"XEX2" + b"\0" * 16 + struct.pack(">I", 2)
        xex += struct.pack(">II", 0x30000, 0x40) + struct.pack(">II", 0x40001, 0)
        info = v.inspect_xex(xex, "test.xex")
        self.assertTrue(info["valid"])
        self.assertTrue(info["externalSocketPrivilege"])
        self.assertFalse(v.has_findings(info))

    def test_not_xex(self):
        info = v.inspect_xex(b"NOPE" + b"\0" * 40, "fake.xex")
        self.assertFalse(info["valid"])
        self.assertTrue(v.has_findings(info))


if __name__ == "__main__":
    unittest.main(verbosity=2)
