import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TOOLS))
import reloc_identity as identity


class ImportThunkIdentity(unittest.TestCase):
    def check_import(self, symbol, target, label, binding=None):
        with patch.object(identity, "labels", return_value={target: label}), \
             patch.object(identity, "bindings_table", return_value=binding or {}), \
             patch.object(identity, "function_relocs", return_value=([(0, "dir32", symbol)], {})):
            return identity.check(TOOLS.parents[1], "", "", "", "00400000", struct.pack("<I", target))[:2]

    def test_import_library_spelling_and_address(self):
        self.assertEqual(self.check_import("_strncmp", 0xBFEAF8, "MSVCR71.DLL::strncmp"), ([], []))
        self.assertEqual(self.check_import("__CxxThrowException@8", 0xBFEB84,
                                           "MSVCR71.dll::_CxxThrowException"), ([], []))

    def test_requires_verified_address_export_provider_and_x86_decoration(self):
        for symbol, target, label in [
            ("_strncmp", 0xBFEAFC, "MSVCR71.DLL::strncmp"),
            ("_strncmp", 0xBFEAF8, "OTHER.DLL::strncmp"),
            ("_strncmp", 0xBFEAF8, "MSVCR71.DLL::strcmp"),
            ("_strncmp@12", 0xBFEAF8, "MSVCR71.DLL::strncmp"),
            ("__imp__strncmp", 0xBFEAF8, "MSVCR71.DLL::strncmp"),
            ("__CxxThrowException@4", 0xBFEB84, "MSVCR71.DLL::_CxxThrowException"),
        ]:
            with self.subTest(symbol=symbol, target=target, label=label):
                self.assertTrue(self.check_import(symbol, target, label)[1])

    def test_existing_catalog_conflict_survives_exact_import(self):
        _, warnings = self.check_import("_strncmp", 0xBFEAF8, "MSVCR71.DLL::strncmp",
                                        {"_strncmp": (0xBFEAF0, "00401000")})
        self.assertTrue(any("RELOC_CONFLICT" in warning for warning in warnings))

    def test_absent_signatures_do_not_supply_evidence(self):
        with tempfile.TemporaryDirectory() as root:
            self.assertEqual(identity.verified_import_thunks(root), set())


if __name__ == "__main__":
    unittest.main()
