# NF517 landing, K1: the CDraw2DText ctor 0x0064DA8A onto engine/NPlayerGui_CDraw2DText.h

The landing's common checks are in `../2026-11-30_landing_nf517_g1/README.md`.

- **The row:** the ctor drops its local CDrawBase / CDraw2DText / list models and builds on HP22's header, with no header change. It
  relabels to module `NPlayerGui::CDraw2DText`, name `CDraw2DText`.
- **The vftable:** it now emits `??_7CDraw2DText@NPlayerGui@@6B@` (retail 0x0125A5D0) with two DIR32 slots:
  - slot 0, `?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ` -> 0x00646567. HAND_TABLE_CHANGES.tsv adds it (R495-2) and
    replaces the R495-2 `?v00@CDraw2DText@@UAEXXZ` hand line, which is deleted.
  - slot 1, `?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ` -> 0x00442760 (that row's Leaf).
    - HEAD's local model had one slot only.
    - HAND_TABLE_CHANGES_2.tsv tried to add the pair, but apply_table reports a duplicate: the table keys a binding on
      (symbol, target), and line 37439 (witness 0x0064D2A9) already records it. No line was added.
- **Table:** 2 replaces.
  - `??_7CDraw2DText@@6B@` -> the NPlayerGui spelling.
  - The `CRetailList_node0x34` ctor -> STLport `??0?$_List_base<CEnginePrimitive2DText>`, pick-any, EQ 27 at 0x00655B4E.
  - The 0x00655B4E row's own self is still a stand-in (F517-2, naming lane).
- **Debt:** DEBT_BY_CLASS line 429 is narrowed: 0x0064DA8A's strict HEADER_POLICY now passes on the shared header.
- **Moves:** 0x0064DA8A, 0x00646567 and 0x0125A5D0 move to agree_pdb.
