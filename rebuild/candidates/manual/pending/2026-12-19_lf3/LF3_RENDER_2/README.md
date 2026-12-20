# LF3_RENDER_2: CEnginePrimitiveRenderer UpdateStaticMeshAlpha / UpdateRepeatedZSprite and their manager callees define their PDB names

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_RENDER_2.tsv`, `logs/edits.patch`). Built at d66c45e117. Gated at d66c45e117: `KIT_LF3_RENDER_2_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00B31FF0 `?UpdateStaticMeshAlpha@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@J@Z` (was `?Run_00b9d650@Sub@@QAEXXZ`), 0x00B32000 `?UpdateRepeatedZSprite@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z` (was `?Run_00baa780@Sub@@QAEXXZ`), 0x00BAA780 `?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z` (was `?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites_Methods@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z`), 0x00B9D650 `?UpdateStaticMeshAlpha@CEnginePrimitiveManagerStaticMeshesBase@@QAEXABVCEnginePrimitiveHandle@@J@Z` (was `?M@S@@QAEXPAUA@@D@Z`).

**Headers.** engine/CEnginePrimitiveRenderer.h, CEnginePrimitiveManagerStaticMeshesBase.h, CEnginePrimitiveManagerRepeatedZSprites.h: guarded opt-ins (declarations only; the renderer opt-in also declares UpdateRepeatedStaticMesh with forward-declared descriptions, unreferenced here). 0x00B9D650 uses the shared engine/CEnginePrimitiveHandle.h (FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA) and CEngineInternalPrimitiveBase.h (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS) instead of a local handle view (MATCH).

**Forwarders and callers.** 0x00B31FF0 / 0x00B32000 forward to the manager callees 0x00B9D650 / 0x00BAA780; 0x00BFA8A0 (CLocalDetailPrimitiveMeshZSpriteBatch::AddObjectsToPrimitiveRenderer) calls UpdateRepeatedZSprite and now also binds the PDB ?SetupPrimitiveDesc@CLocalDetailPrimitiveMeshZSpriteBatch@@AAE?AUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@XZ that 0x00BF9FA0 already defines (HAND_ADD; the old made-up QAE spelling was unresolved). 0x00B9D650 was the address-local stand-in `S::M`.
**Split.** The repeated-static-mesh trio (0x00B31FE0 forwarder, 0x00B991D0 manager, binder 0x00BF9CC0) is held out: on the shared headers 0x00BF9CC0 binds the PDB ?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ, which nothing defines yet (0x00BF9BC0 defines the made-up `?SetupPrimitiveDesc@RepeatedMeshView@@QAE?AUCAddMeshDesc@@XZ`, also called by 0x00BFABA0); that needs 0x00BF9BC0 ported onto engine/CLocalDetailPrimitiveRepeatedMesh.h first.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Link items cleared (4).** 0x00B31FF0, 0x00B32000 (C_strong) stop defining shared stand-in spellings; 0x00BAA780, 0x00B9D650 (U_split_alias_fixes) define the spellings their forwarders call; 0x00BFA8A0 resolves its SetupPrimitiveDesc call.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00b31ff0 split_fixable -> agree_pdb; 00b32000 split_unknown -> agree_pdb; 00b9d650 split_unknown -> agree_pdb; 00baa780 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CEnginePrimitiveRenderer UpdateStaticMeshAlpha / UpdateRepeatedZSprite and their manager callees define their PDB names, 4 rows, 4 tracker moves (LF3 kit LF3_RENDER_2)`
- Body: `The CEnginePrimitiveRenderer forwarders 0x00B31FF0 / 0x00B32000 and their manager callees take their PDB names; the repeated-static-mesh trio is held for a later kit. Built at d66c45e117: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
