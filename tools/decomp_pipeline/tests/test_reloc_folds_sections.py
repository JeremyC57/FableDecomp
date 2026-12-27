"""Controls for two reloc_identity adoptions of 2026-12-04 (Codex checker review, ranks 18 and 45).

Rank 18: rebuild/oracles/fold_list.tsv records spellings the linker folded into one retail body. check() reads a folded
spelling as the kept one, but only at the ledger's address.
Rank 45: when objdump's length-matched block does not name the leaf, function_relocs reads the exact COFF function public
instead (_coff_function_relocs), and falls back to the objdump choice when that is not possible.
"""
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import reloc_identity as ri

REPO = Path(__file__).resolve().parents[3]
KEPT = "??1CBaseClassNonCopyable@@MAE@XZ"
FOLDED = ("??1CActionBase@CTCScriptedControl@@UAE@XZ", "??1CActionTurnToFacePosition@NTCScriptedControl@@UAE@XZ")
TARGET = 0x0099A300


class FoldLedgerTests(unittest.TestCase):
    def test_repo_ledger(self):
        """The two names of the rank-18 folds left 0x0099A300 with C_ACTPTR_1: every caller names KEPT, and Fable.exe has neither function."""
        ri.registered_function_folds.cache_clear()
        folds = ri.registered_function_folds(str(REPO))
        for name in FOLDED:
            self.assertNotIn(name, {n for _, n in folds})
        self.assertEqual(folds[(0x00A01C10, "??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ")], "??1CBaseIntelligentPointer@@UAE@XZ")

    def _check(self, ledger, target=TARGET):
        """check() on a synthetic span `call FOLDED[0]; call KEPT; ret` whose two calls reach `target`."""
        root = Path(tempfile.mkdtemp())
        (root / "rebuild" / "oracles").mkdir(parents=True)
        (root / "rebuild" / "oracles" / "fold_list.tsv").write_text(ledger, encoding="utf-8")
        addr = 0x00718000
        span = bytearray(b"\xe8\0\0\0\0\xe8\0\0\0\0\xc3")
        for off in (1, 6):
            struct.pack_into("<i", span, off, target - (addr + off + 4))
        rel = [(1, "DISP32", FOLDED[0]), (6, "DISP32", KEPT)]
        saved = (ri.function_relocs, ri._LABELS, ri._BINDINGS)
        ri.function_relocs = lambda *a, **k: (list(rel), {})
        ri._LABELS = {TARGET: "CBaseClassNonCopyable::~CBaseClassNonCopyable"}
        ri._BINDINGS = {}
        ri.registered_function_folds.cache_clear()
        try:
            return ri.check(str(root), None, None, "?Caller@@YAXXZ", "%08x" % addr, bytes(span), built=bytes(11))
        finally:
            ri.function_relocs, ri._LABELS, ri._BINDINGS = saved
            ri.registered_function_folds.cache_clear()

    LEDGER = "address\tkept\tfolded\tevidence\n%08x\t%s\t%s\ttest\n" % (TARGET, KEPT, FOLDED[0])

    def test_folded_spelling_is_the_kept_identity_at_its_address(self):
        hard, warn, _ = self._check(self.LEDGER)
        self.assertEqual((hard, warn), ([], []))

    def test_without_the_ledger_line_the_two_spellings_conflict(self):
        hard, warn, _ = self._check("address\tkept\tfolded\tevidence\n")
        self.assertTrue(any(h.startswith("RELOC_IDENTITY: retail 0099a300") for h in hard), hard)
        self.assertTrue(any(w.startswith("RELOC_NAME: " + FOLDED[0]) for w in warn), warn)

    def test_the_fold_does_not_apply_at_another_address(self):
        hard, _, _ = self._check(self.LEDGER, target=TARGET + 0x10)
        self.assertTrue(any(h.startswith("RELOC_IDENTITY: retail 0099a310") for h in hard), hard)

    def test_inconsistent_ledger_is_rejected(self):
        bad = self.LEDGER + "%08x\t%s\t%s\ttest\n" % (TARGET, "??1CBaseClass@@UAE@XZ", FOLDED[0])
        with self.assertRaises(ValueError):
            self._check(bad)


def _coff(sections, symbols):
    """A minimal i386 COFF object. sections: [(name, chars, data, [(offset, symbol index, type)])];
    symbols: [(name, value, section number, type, storage class)], no aux records."""
    nsec = len(sections)
    head = 20 + 40 * nsec
    blobs, hdrs, pos = [], [], head
    for name, chars, data, relocs in sections:
        rel = b"".join(struct.pack("<IIH", o, s, t) for o, s, t in relocs)
        hdrs.append((name, len(data), pos, pos + len(data), len(relocs), chars))
        blobs.append(data + rel)
        pos += len(data) + len(rel)
    strtab = b""
    syms = b""
    for name, value, sec, typ, cls in symbols:
        raw = name.encode()
        if len(raw) <= 8:
            field = raw.ljust(8, b"\0")
        else:
            field = struct.pack("<II", 0, 4 + len(strtab))
            strtab += raw + b"\0"
        syms += field + struct.pack("<IhHBB", value, sec, typ, cls, 0)
    out = struct.pack("<HHIIIHH", 0x14C, nsec, 0, pos, len(symbols), 0, 0)
    for name, size, ptr, prel, nrel, chars in hdrs:
        out += name.encode().ljust(8, b"\0") + struct.pack("<IIIIIIHHI", 0, 0, size, ptr, prel, 0, nrel, 0, chars)
    out += b"".join(blobs) + syms + struct.pack("<I", 4 + len(strtab)) + strtab
    return out


TEXT = 0x60000020
LEAF = "?Wanted@?A0x1234abcd@@YAXXZ"


class CoffFunctionTests(unittest.TestCase):
    def _obj(self, rel_type=20, wanted_len=11, leaf=LEAF):
        # section 1: the wanted function (call ext; ret 0) padded to wanted_len; section 2: another function of 11 bytes
        wanted = (b"\xe8\0\0\0\0\xc2\0\0" + b"\x90" * 16)[:wanted_len]
        other = b"\xb8\0\0\0\0\xe8\0\0\0\0\xc3"
        symbols = [
            (leaf, 0, 1, 0x20, 2),
            ("?Other@@YAXXZ", 0, 2, 0x20, 2),
            ("?Ext@@YAXXZ", 0, 0, 0x20, 2),
            ("_g_data", 0, 0, 0, 2),
        ]
        sections = [(".text", TEXT, wanted, [(1, 2, rel_type)]),
                    (".text", TEXT, other, [(1, 3, 6), (6, 2, 20)])]
        path = Path(tempfile.mkdtemp()) / "t.obj"
        path.write_bytes(_coff(sections, symbols))
        return path

    def test_reads_the_exact_named_function(self):
        rel, labs = ri._coff_function_relocs(self._obj(), LEAF, 11)
        self.assertEqual(rel, [(1, "DISP32", "?Ext@@YAXXZ")])
        self.assertEqual(labs, {})

    def test_anonymous_namespace_hash_is_a_wildcard(self):
        rel, _ = ri._coff_function_relocs(self._obj(), "?Wanted@?A0x0badf00d@@YAXXZ", 11)
        self.assertEqual(rel, [(1, "DISP32", "?Ext@@YAXXZ")])

    def test_falls_back_on_length_mismatch_missing_leaf_or_unknown_relocation(self):
        self.assertIsNone(ri._coff_function_relocs(self._obj(wanted_len=12), LEAF, 11))
        self.assertIsNone(ri._coff_function_relocs(self._obj(), "?Missing@@YAXXZ", 11))
        self.assertIsNone(ri._coff_function_relocs(self._obj(rel_type=7), LEAF, 11))   # SECREL is not a code operand

    def test_function_relocs_prefers_the_exact_function_over_a_misnamed_block(self):
        obj = self._obj()
        # objdump attributes the other section's 11-byte block to a different name (the rank-45 failure)
        fake = "\n".join([
            "Disassembly of section .text:",
            "00000000 <?Other@@YAXXZ>:",
            "   0:\tb8 00 00 00 00       \tmov    $0x0,%eax\t1: dir32\t_g_data",
            "   5:\te8 00 00 00 00       \tcall   a\t6: DISP32\t?Ext@@YAXXZ",
            "   a:\tc3                   \tret",
        ])
        saved = ri.subprocess.run
        ri.subprocess.run = lambda *a, **k: type("R", (), {"stdout": fake})()
        try:
            self.assertEqual(ri.function_relocs("objdump", obj, LEAF, 11), [(1, "DISP32", "?Ext@@YAXXZ")])
            # a leaf that is not in the object keeps the objdump choice
            self.assertEqual(ri.function_relocs("objdump", obj, "?Missing@@YAXXZ", 11),
                             [(1, "dir32", "_g_data"), (6, "DISP32", "?Ext@@YAXXZ")])
        finally:
            ri.subprocess.run = saved


if __name__ == "__main__":
    unittest.main()
