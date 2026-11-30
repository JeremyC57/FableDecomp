# NF519 landing (2026-11-30): the Melee / MiniMap DeleteData and Reset rows, 0x006541D1 CDraw2DText::Draw on its header

The hand-back is in `pending/2026-11-30_nf519_handback/`. No rulings were needed.
- `_b1/` is the same landing.
- 5 rows, 0 held. agree_pdb 31,982 -> 31,985.
- Item 2 (the MiniMap ctor 0x0064E83F) moved to HP26. The typed class declares neither virtual override.

## A1 (this batch): 4 rows, one unit each
- **Melee:**
  - 0x00443AA0 `DeleteData<CDrawMeleeActionButtonEffects>` and 0x00444B40 `Reset<...>` keep their selves.
  - 0x00443AA0 drops its row-local bodiless class for the HP24 header form: strict HEADER_POLICY -> PASS, and a full Leaf line.
- **MiniMap:**
  - 0x00445350: `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@SIXPAX@Z`, relabelled to
    `CCountedPointer<NPlayerGui::CDrawMiniMap>::DeleteData`.
  - 0x00445400: `?Reset@CCountedPointer_00445350@@QAEXPAX@Z` -> the PDB `Reset<CDrawMiniMap>`.
  - Both are on CDrawMiniMap.h `_TYPED_PASS26` (RHP24-2).
- **NF519's form check:** the DeleteData rows reuse the landed pair texts. Each object's symbols, relocations and non-debug sections
  equal its pair's object.
- **NF519's gates:**
  - vland 4/4 RELOCATION_MATCH; leaf raw-equal 4/4; `.drectve` equal; name_gate no worse.
  - Definer link 1 -> 0 duplicates (`@OnDie@4` goes); the plant adds 4.
- **Table:** a replace of `?Destroy_00445350` with `DeleteData<MiniMap>`, and a delete of the R495-2 line
  `?Cleanup_00443cf0@T@@QAEXXZ 00443cf0 00445350`.
- **T3:** nf334 line 2848 (0x004420D0) closes (T3_CLOSED.tsv). The last row-local binder of the Melee `??1` is gone.

## The coordinator's checks (both batches)
- **Staleness:** the NF519 claim was set to done first. orig/ (10 files) equals HEAD, and both head/payload.json files equal a fresh
  recheck.py payload. No T3 line names a unit row in columns 2 / 3.
- **Lander:** 4 + 1 landed, 0 held. Multi-target lines: 21 -> 21.
- **pk_all `--leaf`** on all five landed objects: 0 NEQ, and each `# leaf` line names the row's self.
  - The two Reset objects carry no copies, so pk says nothing about them. The coordinator therefore reran pk_all `--leaf` on the
    HP25-landed 0x0043B570 object against the new table: 107 EQ / 6 NEQ (the same six RHP25-2 debt copies). All four NF519 names read
    EQ there: DeleteData<Melee> / <MiniMap> 23 v 23, and Reset<Melee> / <MiniMap> 103 v 103, leaf-referenced.
- **Old spellings:** 0 code hits for `Cleanup_00443cf0`, `CCountedPointer_00445350`, `Destroy_00445350` and `CRetailTextList`.
- **Tracker** against the post-HP25 base (31,982): exactly 3 moves, 0 new splits.
  - 0x00443CF0 and 0x00445400: split_fixable -> agree_pdb.
  - 0x00445350: split_unknown -> agree_pdb.
  - 0x00440770 stays split_unknown, 4 -> 3 spellings.
- **Re-witness** of the 5 rows plus 0x00443CF0, 0x004420D0 and 0x00440770: 0 missing pairs. The control reproduces 5 of 5.
- **Records:** research HOLDS line 93 closes and line 89 is reworded. DEBT_BY_CLASS line 399 narrows 12 -> 11 and line 429 narrows.
