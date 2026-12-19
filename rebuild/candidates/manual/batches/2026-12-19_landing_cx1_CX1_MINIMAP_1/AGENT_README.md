# CX1_MINIMAP_1: CRegionMinimap::ReleaseSurface 0x0066C7A0 defines its PDB name instead of a free stand-in another row also defined

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_MINIMAP_1.tsv`, `logs/edits.patch`). Built at c522d03c3b. Gated at c522d03c3b: `KIT_CX1_MINIMAP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0066C7A0 `?ReleaseSurface@CRegionMinimap@@QAEXXZ` (was `?DetachTarget@@YIXPAUS@@@Z`).

**Headers.** rebuild/include/engine/CRegionMinimap.h gains the guarded add-only opt-in FABLE_RETAIL_CREGIONMINIMAP_RELEASESURFACE (one declaration inside the FABLE_RETAIL_CREGIONMINIMAP_BUILDTGA branch; no layout change; off by default, only this row and its test define it).

**Rows.** 0x0066C7A0 was the free `__fastcall` stand-in `DetachTarget(S*)` over a row-local pad struct (a propagated CRenderTarget label); it is now the member body on the shared header (RELOCATION_MATCH, 16 bytes). Its test is rewritten on the same header (PassPattern unchanged). The caller 0x00829D90 CMiniMapDisplay::InitialiseMiniMapFileLoading_Region renames the callee in its row-local CRegionMinimap model (a name in no PDB before; the model was there at HEAD, the kit adds none).
**Ownership.** 0x0066C7A0 is a Codex-released link-first item (CX1 list). 0x00829D90 is a binder row from plan6 queue P2; reserved.py was run with FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX" (link_first ownership, the LF3 / LF4 form), which refuses only in-flight and pending-kit rows.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0066C7A0 (`CRenderTarget::DetachTarget` -> `CRegionMinimap::ReleaseSurface`).

**Link items cleared (1).** 0x0066C7A0 stops defining `?DetachTarget@@YIXPAUS@@@Z`, which 0x006463F0 also defines (strong duplicate at two addresses: group-1 collision cleared for 0x0066C7A0, and 0x006463F0 is left the only definer); its caller's spelling and the row's spelling now agree (one address, one spelling).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0066c7a0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CRegionMinimap::ReleaseSurface 0x0066C7A0 defines its PDB name instead of a free stand-in another row also defined, 1 rows, 1 tracker moves (CX1 kit CX1_MINIMAP_1)`
- Body: `Link-first group 1 (Codex-released): 0x0066C7A0 defined the free stand-in DetachTarget(S*) that 0x006463F0 also defines; it now defines CRegionMinimap::ReleaseSurface (Ego_r + FableWin) on engine/CRegionMinimap.h behind a guarded add-only opt-in, and its caller 0x00829D90 binds that spelling. Built at c522d03c3b: 1 moves expected (split_unknown -> agree_pdb).`
