# B_CATEGORY_1: the element of vector<NInventory::CCategory> gets its real class name

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding; SR3:CATEGORY). It is also a class rename under the owner decision of 2026-12-22 (EXTRA_RULES), and A handed 0x005C2086 to B.
Built with `respell_batch.py prep / build` (hand row edits; `logs/B_CATEGORY_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 1f209eb7c7. Gated at a2f4f87b63.

**Problem.** The element copy constructor 0x005C2086 was landed as a global struct `CCategory`; its callers name the same 44-byte class `CElement44_005c2086` and
`CRetailVector_CElement44_005c2086`, or a private `CCategory`. The STLport helpers around it have made-up names for the same reason. No caller reaches a row by the row's own name.

**Fix.** All of them use the one shared model, `NInventory::CCategory` in engine/NInventory_CTCInventoryBase.h, which landed rows use already. No header edit.

| Row | Is now | How |
|---|---|---|
| 0x005C2086 | `NInventory::CCategory::CCategory(const CCategory&)` | the implicit copy constructor of the shared class |
| 0x005C2929 | `std::__uninitialized_copy<CCategory*, CCategory*>` | explicit instantiation of the shared template |
| 0x005C2954 | `std::__uninitialized_fill_n<CCategory*, unsigned int, CCategory>` | explicit instantiation |
| 0x005C2C65 | `std::vector<CCategory>::_M_insert_overflow` | explicit instantiation; its two stand-in bodies go |
| 0x005C2D32 | `std::vector<CCategory>::push_back` | explicit instantiation |
| 0x005C024A | caller (CTCInventoryBase::AddCategory) | callee name only: its local `CCategoryVector` becomes the specialisation `std::vector<CCategory>` with the same members |

**Evidence for the class.** CTCInventoryBase.Categories is `vector<NInventory::CCategory>` in Ego_r.pdb. 0x005C024A appends to that member (retail +0x20). The constructor's member copies fit the PDB members
at the retail offsets (44 bytes; 48 in Ego_r, whose vector is 4 bytes longer). 0x005C0121, a landed row outside the kit, already binds 0x005C2D32 under the spelling used here.

**0x005C2086 lands in its compiler-generated form.** The four conditions of the owner decision of 2026-12-19:
1. PDB flag: the type records of Ego_r.pdb and FableWin.pdb both list the copy constructor as compiler-generated (compgen=1). The other constructor is listed with compgen=0.
2. Retail bytes: 0x005C2086 copies every member once, in member order, and does nothing else.
3. Match: RELOCATION_MATCH, 82 bytes, leaf equal to HEAD's. The copies that the four callers emit are comdat_cmp IDENTICAL to it (`logs/copies.txt`).
4. Name: `??0CCategory@NInventory@@QAE@ABV01@@Z` is in the Ego_r and the FableWin name set.
`CopyCategory_005c2086` in that row only makes the compiler emit the constructor. It is scaffolding, not retail.

**Comparison under the trial's rules.** Whole object equal apart from the renamed symbols: 0x005C024A. Own function equal only: the other five, because their objects now come from the shared headers.
`logs/leafeq.txt` has the leaves; no row has a pick-any copy that differs from retail (NEQ), and no copy without an address is reached.
`logs/strongdef.log`: gate step 6b run alone, each new self against the copy of every landed definer.

**Old names left.** `logs/old_names.txt`: a search of the kit tree for `CElement44_005c2086` and `CRetailVector_CElement44_005c2086` in the row sources, tests, headers, self_symbols.tsv and reloc_bindings.tsv.
After the kit there are none in those places: the three staged sources are clean, the three self lines are replaced and the two binding lines are deleted. MANIFEST_RELABEL.tsv gives the four manifest rows
that still had an old or short name (0x005C2086, 0x005C2929, 0x005C2954, 0x005C2C65) the real one. The old names stay only in
- the file names of three row sources (`..._005c2929.cpp`, `..._005c2954.cpp`, `..._005c2d32.cpp`), which a respelling kit does not rename;
- generated or historical files that are rewritten by their own tools or never: `rebuild/oracles/auto-re-candidates.tsv`, `rebuild/oracles/reloc_audit.tsv`, `ghidra_out/labels_manifest_sync_2026-11-03.tsv`, and the
  status, probe and research lists under `rebuild/candidates/manual/naming/`.

**Left for A.** 0x005C024A's own class `CTCInventoryBase_Retail` (and so its self) stays as at HEAD. Other landed rows still bind members of a global `CCategory` or of `CCategory_Retail` (for example 0x005BC9C8,
0x005BD1EB and 0x005BDB68); they call other functions and are not in this kit.

**Link order.** 0x005C2929 and 0x005C2954 are open in group 2 (wrong binding) of LINK_BREAKING_OPEN; 0x005C2086, 0x005C2C65, 0x005C2D32 and 0x005C024A are in group 4. The two helpers cannot get their name alone:
0x005C2C65 calls both, 0x005C2086 is their element copy constructor, and 0x005C2D32 and 0x005C024A reach them through the same class.

**Tests.** `logs/kit_tests.log`. No test text changes. **Headers.** None. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_CATEGORY_1, the element of vector<NInventory::CCategory> gets its real class name
- Body: 6 rows. The copy constructor of NInventory::CCategory lands in its compiler-generated form, and the four STLport vector members and helpers around it, and AddCategory, use the shared class instead of made-up ones.
