# NF517 landing, J1: the 2DText / QuickAccessIcons DeleteData and Reset rows (R514-1, NF515 E1's form)

The landing's common checks are in `../2026-11-30_landing_nf517_g1/README.md`.

- **0x00445120** `Reset<CDraw2DText>`: its stored deleter is now the PDB `DeleteData<CDraw2DText>`. The table replaces
  `?Destroy_00444d70@@YIXPAX@Z`, and 0x00444D70 moves to agree_pdb. This closes DEBT_BY_CLASS line 431.
- **0x00443890** `@OnDie@4` -> `DeleteData<CDrawQuickAccessIcons>`. Relabelled to
  `CCountedPointer<NPlayerGui::CDrawQuickAccessIcons>::DeleteData`.
- **0x00444750** `Reset<CDrawQuickAccessIcons>`. The table replaces `?Destroy_00443890@@YIXPAX@Z`.
- **Checks:**
  - Each row's own RHP5-9 census came first, and the catalog was relabelled.
  - In a fresh 0x0043B570 object (RELOCATION_MATCH, unchanged), pk_all `--leaf` reads all four addresses EQ:
    - 0x00443890 and 0x00444D70, 23 v 23 each;
    - 0x00444750 and 0x00445120, 103 v 103 each.
  - That object's other 37 NEQ copies belong to drawers outside this batch.
- **Table:** 2 replaces.
