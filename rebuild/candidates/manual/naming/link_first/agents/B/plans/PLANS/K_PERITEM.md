# K_PERITEM RELEASE OF THE ITEM DATA: READY, 16 rows; graded and tested 2026-12-23 (SR29)

Closes 1 name: 005c04bf = `?ReleaseData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXXZ`, the 44-byte release. The destructor of CCountedPointer<NInventory::CPerItemData> is a 5-byte jump to it at 005c077a.

Evidence: FableWin.pdb has the name at 0x01F922D0; ShareData 005c04eb and Reset 005c1946 call the address on live pointers; the same pair exists for CComponent (004291de, jump at 00429c53).

No header edit. The home takes FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA; all other rows take only FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY.
- Ten rows bind the destructor today: 005c0e41 005c12a1 005c1390 005c19a3 005c20d8 005c2118 005c2831 005c2a5c 005c2aa9 005c2ad8. The destructor is expanded there and ReleaseData is called.
- Five more rows (005bf00b 005c1946 005bedcb 005c0c24 005c1ecc) have a used 44-byte copy of ReleaseData that differs from the home from byte 24 on (the two stores in the other order). Gate 6b would refuse the kit without them. With the declaration only, the copy is gone and the name stays as at HEAD.

005bf00b and 005c1946 are in K1_12 as well, with the opposite names. Here they are built from HEAD's text, and src4/ holds these texts now. K1_12's lines and drafts for the two rows are void (its old drafts: SR29/p4/var/005bf00b_K1_12.cpp, 005c1946_K1_12.cpp).

Copies: the used copy in 005bec92 equals the home. The other used copies are byte for byte as at HEAD. Ten rows and 005c1ecc still emit an unused 5-byte destructor copy (a jump to ReleaseData, as retail's 005c077a); before it had 44 bytes.
Test: 005c2118's test needs a stub for ReleaseData (src4t/005c2118_test.cpp); the others are unchanged.
005c077a is not landed: a search for direct calls and jumps in Fable.exe finds none to it (tables were not searched). It stays out.
Stays open for other names: see the stays_open lines.

Rows (16):

- 005c04bf `<plans>/src4/005c04bf.cpp`: RELOCATION_MATCH; test PASS; new self ?ReleaseData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXXZ
- 005c0e41 `<plans>/src4/005c0e41.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c12a1 `<plans>/src4/005c12a1.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c1390 `<plans>/src4/005c1390.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c19a3 `<plans>/src4/005c19a3.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c20d8 `<plans>/src4/005c20d8.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c2118 `<plans>/src4/005c2118.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); self stays
- 005c2831 `<plans>/src4/005c2831.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c2a5c `<plans>/src4/005c2a5c.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c2aa9 `<plans>/src4/005c2aa9.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c2ad8 `<plans>/src4/005c2ad8.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005bf00b `<plans>/src4/005bf00b.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c1946 `<plans>/src4/005c1946.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005bedcb `<plans>/src4/005bedcb.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c0c24 `<plans>/src4/005c0c24.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005c1ecc `<plans>/src4/005c1ecc.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (6): 005c04bf 005c0e41 005c19a3 005c1ecc 005c20d8 005c2a5c.

Lines table: `<plans>/K_PERITEM_lines.tsv` (16 self, 16 source, 16 test, 10 call, 7 stays_open, 6 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
