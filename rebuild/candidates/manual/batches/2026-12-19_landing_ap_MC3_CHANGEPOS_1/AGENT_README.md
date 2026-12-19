# MC3_CHANGEPOS_1

This is a replace kit. It respells one landed row and adds the row that really owns the old spelling. Both are RELOCATION_MATCH.

| Address | Was | Now |
|---|---|---|
| 0x0055B9F0 | ?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z | ?ChangePosition@CHoverable@NUISystem@@UAEXABVC2DVector@@M_N@Z (same bytes) |
| 0x0055A630 | (no row) | ?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z (new row + test) |

Evidence:
- 0x0055B9F0 is slot 31 of every CHoverable-derived vtable that does not override ChangePosition: CMenuEntry 0x0124662C, CFrontEndButton 0x01249554, CKeyRedefiner 0x0124ADBC, CNavButton 0x0124B04C, CClickable 0x0124BD2C and CHoverable 0x0124BFB4. The same slot in those classes' Ego_r.pdb and FableWin.pdb vtables is CHoverable::ChangePosition, and the neighbouring slots agree.
- CDraggable's own vtable 0x0124BA94 (and CScrollBar's 0x0124B7E4) has 0x0055A630 at slot 31, the PDBs' CDraggable::ChangePosition. Its body calls 0x0055B9F0 and then UpdateMouseCursor (+0x264, slot 153). The landed CDraggable::Update 0x0055A3E0 already notes "slot31=55A630 ChangePosition".

Respelled row 0x0055B9F0:
- It moves from engine/NUISystem_CScrollBar.h to the CHoverable class in engine/NUISystem_CClickable.h, which already declares ChangePosition, so no header change is needed.
- Its files are renamed: the old paths are deleted and the new ones added. The kit carries CATALOG_EDITS for Module, Source and TestSource, an OWNERS line, a SELF_SYMBOLS replacement, a label, an ORACLE_EDITS name change and a HEAD_LEAF line.

Tracker: 0x0055A630 `-` → agree_pdb (EXPECTED_MOVES). 0x0055B9F0 keeps its tracker state.

Binders of the old spelling: none. grep of rebuild/src, rebuild/include and rebuild/oracles finds ?ChangePosition@CDraggable only in 0x0055B9F0's own row and its self_symbols line. CDraggable::Update 0x0055A3E0 calls slot 31 through the vtable, and reloc_bindings has no line for it. So there are no caller respells.

## Landing
Queue subject: land: MC3_CHANGEPOS_1, 0x0055B9F0 is respelled CHoverable::ChangePosition and the real CDraggable::ChangePosition 0x0055A630 gets its row (missing code, 1 respell + 1 row)
Body: RTTI vtable slots in retail and in both debug builds show that the landed CDraggable::ChangePosition is CHoverable's slot-31 body. The real CDraggable override at 0x0055A630 calls it, then UpdateMouseCursor. Same bytes for the respelled row; no binders of the old spelling.
