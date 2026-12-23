# B_OWN_4: ~CGraphicFrame and CGraphicFrame::ReleaseData take their own names, with the rows that held other copies of them

Account B link-first kit (B7), the part of B_OWN_3 that A sent back. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_OWN_4.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** Two functions stand on another function's name. Under their own names their homes become pick-any, and landed units hold copies of `~CGraphicFrame` that differ from the retail body. This kit names the functions and brings these copies to the home's bytes.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0041C150, 0x0041C700 | `CGraphicFrame::UnInitialise` twice | `~CGraphicFrame`, `CGraphicFrame::ReleaseData` | FableWin.pdb; by order: ~ stands directly before ReleaseData in the sprite unit, so the first body is the destructor. Both are equal and uncalled |

0x0041C090 `CGraphicFrameData::Release` keeps its name. The object of 0x0041C150 and 0x0041C700 holds a copy of it, so its home must be pick-any too: its local class goes, the body is the member of engine/CGraphicFrame.h.

**Cured copies of `~CGraphicFrame`.** Each of these rows still matches its own retail bytes, and its copy is now identical to the 94 bytes of 0x0041C150:
- 0x009FE780, 0x00A69F70, 0x00B2D330: the header's existing opt-in `FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE`.
- 0x009FF220: the new opt-in below. 0x0041AC20: its own class of that name gets the same store, `FrameData = 0` after the release.

**Header.** engine/CGraphicFrame.h, `FABLE_RETAIL_CGRAPHICFRAME_DTOR_NULL_STORE`: add-only, off by default, no layout change. The destructor of the UPLOADFRAME form also clears the pointer, as the retail body does. Asserts below keep their line numbers.

**Copies.** `logs/ALLCOPIES.txt`. No row object of the kit holds a copy that differs from the retail body of its home.

__OUTSIDE__

**Home changes, strong -> pick-any (rule 3).** Homes: 0x0041C090, 0x0041C150, 0x0041C700 (3). They are no templates (`HOME_CHANGE.tsv`). Both PDBs that have them take them from ui_sprite.obj, and Fable.exe has the same body expanded in functions of three other objects: 0x009FE780 and 0x009FF220 (lib_graphic_data_bank.obj), 0x00A69F70 (lib_texture_manager_2.obj) and 0x00B2D330 (engine_surface_composition_manager.obj). So the three stand inline in the class's header. 0x0041C700 has the body of 0x0041C150, byte for byte.
All 101 landed copies of these three names outside their homes, in 44 objects, were compared with the home; every one is identical.

**Names.** DESCRIPTIVE.tsv: 0x0041C150 and 0x0041C700 (one PDB, told apart by the order of the unit, basis one-source:tu-order; accepted by A).

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Left.** 0x00B2B120 still binds 0x00A69F70 by a private name, as at HEAD.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged.

## Landing

- Queue subject: land: B_OWN_4, ~CGraphicFrame and CGraphicFrame::ReleaseData take their own names, 8 rows
- Body: 8 rows, one add-only header opt-in, three homes strong -> pick-any with all outside copies identical.
