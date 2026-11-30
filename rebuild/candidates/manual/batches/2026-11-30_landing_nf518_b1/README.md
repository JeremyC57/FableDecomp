# NF518 landing, B1: 0x00440770's self onto the std `_List_base<CEnginePrimitive2DText>::clear` (a narrowing)

The landing's common checks are in `../2026-11-30_landing_nf518_a1/README.md`.

- **The self:** the stand-in `?clear@?$_List_base@UCListRecordWithWideStringAt24@@@std@@QAEXXZ` becomes the STLport
  `?clear@?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAEXXZ`.
  - 0x00443140 and 0x00646567 already bind that spelling.
  - The row relabels to module `std::_List_base<CEnginePrimitive2DText>`, name `clear`.
  - RELOCATION_MATCH on the first spelling; leaf raw-equal; strict PASS on both sides; pk 0 NEQ.
  - Definer link 0 -> 0, with the plant adding +2.
- **Binder census by retail call site:** 0x00440770 is called from 0x00440EC0, 0x004422F0, 0x00443140, 0x00646567 and 0x006541D1.
- **The guard (the brief's item 2):**
  - **0x00440EC0 and 0x004422F0:** they bind 0x00440770 through `list_T_<addr>` stand-ins. Nothing in the retail image references either
    one, so their element type cannot be proven. They are not respelled; they are research HOLDS lines (F518-2).
  - **0x006541D1:** its element type is provable, but moving it is a port of its row-local model. That is NF519's item 3 (F518-1).
- **R518-2: two hand lines** (HAND_TABLE_CHANGES.tsv): `?clear@list_T_00440ec0@std@@QAEXXZ` and `?clear@list_T_004422f0@std@@QAEXXZ` ->
  0x00440770. The landed objects carry these bindings (reloc_identity resolves both), but the table never recorded them.
  - Spelling counts: 3 -> 2 from the respell alone, and 4 with the repair.
  - The status is split_unknown either way.
- **R518-1: the definer FAIL is one like-for-like rename.** The compiler-generated pick-any `??_GCListRecordWithWideStringAt24@@QAEPAXI@Z`
  becomes `??_GCEnginePrimitive2DText@@QAEPAXI@Z`.
  - Its instructions are identical HEAD v new with the class name masked, as are those of the `??1` beside it. It is in no PDB set,
    and no object or table line names it.
  - FableWin spells the element destructor `??1CEnginePrimitive2DText@@QAE@XZ`: non-virtual, matching the row's element model.
  - No retail address is known, so both copies read NOADDR (unchecked, not clean). Booked in DEBT_BY_CLASS.
