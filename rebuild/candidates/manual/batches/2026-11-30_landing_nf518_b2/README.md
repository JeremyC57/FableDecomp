# NF518 landing, B2: 0x00655B4E's self onto the STLport `_List_base<CEnginePrimitive2DText>` ctor (F517-2)

The landing's common checks are in `../2026-11-30_landing_nf518_a1/README.md`.

- **The self:** the stand-in `?std_list_allocate_sentinel_0x34@@YIPAPAXPAPAXPAX1@Z` becomes
  `??0?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAE@ABV?$allocator@VCEnginePrimitive2DText@@@1@@Z`,
  the spelling K1's 0x0064DA8A object already binds (pick-any EQ 27).
  - The row relabels to module `std::_List_base<CEnginePrimitive2DText>`, name `_List_base`.
- **Binders:** 0x0064DA8A, and 0x006561B6, which has no catalog row (F518-2). No source, test, table line or hash-keyed line uses the
  old spelling.
- **Gates:**
  - RELOCATION_MATCH on the first spelling; strict PASS on both sides; leaf raw-equal; pk 0 NEQ.
  - Definers PASS. Definer link 0 -> 0, with the plant adding +2.
- **Tracker:** split_unknown -> agree_std.
