# LF5_GAPPCLEAR_1: Five NGraphicAppearance appearance components define OnAppearanceClear by its PDB name instead of the shared T::Clear stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_GAPPCLEAR_1.tsv`, `logs/edits.patch`). Built at 1d17ddcc40. Gated at 1d17ddcc40: `KIT_LF5_GAPPCLEAR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0077B240 `?OnAppearanceClear@CTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@UAEXXZ` (was `?Clear@T@@QAEXXZ`), 0x0077B9A0 `?OnAppearanceClear@CTCGraphicAppearanceStaticMesh@NGraphicAppearance@@UAEXXZ` (was `?Clear@T@@QAEXXZ`), 0x0077BE30 `?OnAppearanceClear@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UAEXXZ` (was `?Clear@T@@QAEXXZ`), 0x0077C350 `?OnAppearanceClear@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAEXXZ` (was `?Clear@T@@QAEXXZ`), 0x007A6690 `?OnAppearanceClear@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@UAEXXZ` (was `?Clear@T@@QAEXXZ`), 0x0077C3D0 `?GetMeshesUsed@CTCGraphicAppearanceSprite@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z` (was `?Hook@T@@QAEXH@Z`).

**Headers.** engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h, ..._CTCGraphicAppearanceStaticMeshFadeOutOnProximity.h and ..._CTCGraphicAppearanceReplaceableMesh.h: guarded opt-ins FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ONAPPEARANCECLEAR / FABLE_RETAIL_CTCSMFADE_ONAPPEARANCECLEAR / FABLE_RETAIL_CTCREPLACEABLEMESH_ONAPPEARANCECLEAR (the override declaration of the CAGraphicAppearanceComponent slot: no new slot, no layout change). AnimatedMesh and StaticMesh headers already declare it. The Sprite header also gets FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_GETMESHESUSED (GetMeshesUsed override declaration, same shape).

**Rows.** CTCGraphicAppearanceAnimatedMesh 0x0077B240, StaticMesh 0x0077B9A0, StaticMeshFadeOutOnProximity 0x0077BE30, Sprite 0x0077C350, ReplaceableMesh 0x007A6690: `PrimHandle = 0` through the component base (+0x0C) that introduces the slot (`mov dword ptr [ecx+N],0 ; ret`, N = PrimHandle - 0x0C). All MATCH. Ego_r + FableWin name each (two PDBs); the symbol map places each at its class's slot (`cdx`).
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).
**Extra row.** 0x0077C3D0 CTCGraphicAppearanceSprite::GetMeshesUsed (empty, `ret 4`), on the same Sprite header through a second add-only opt-in FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_GETMESHESUSED (declaration only, an override of the CAGraphicAppearanceComponent slot). MATCH. Leaves the made-up `?Hook@T@@QAEXH@Z` (19 definers).

**Link items cleared (6).** all five are group-1 collisions on the made-up stand-in `?Clear@T@@QAEXXZ` (6 definers at HEAD): each stops defining it and defines its own PDB spelling. Also 0x0077C3D0 leaves the made-up `?Hook@T@@QAEXH@Z` (19 definers) for its PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 0077b240 standin -> agree_pdb; 0077b9a0 standin -> agree_pdb; 0077be30 standin -> agree_pdb; 0077c350 standin -> agree_pdb; 0077c3d0 standin -> agree_pdb; 007a6690 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five NGraphicAppearance appearance components define OnAppearanceClear by its PDB name instead of the shared T::Clear stand-in, 6 rows, 6 tracker moves (LF3 kit LF5_GAPPCLEAR_1)`
- Body: `Five NGraphicAppearance appearance components define OnAppearanceClear by its PDB name and leave the shared T::Clear stand-in. Built at 1d17ddcc40: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
