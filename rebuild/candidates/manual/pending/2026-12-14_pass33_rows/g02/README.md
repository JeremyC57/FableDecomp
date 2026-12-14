# Pass 33 rows, kit g02: 22 new Codex pass 33 rows, staged and gated (2026-12-14)

Staged and gated; nothing landed. Base: HEAD c93f6c2da2 **with g01 applied** (land g01 first). Gated by `land_check.sh` on a clean
worktree with g01 applied (log `logs/land_check.log`). No script from the Codex package was run; sources and tests are the files
`SELECTION.tsv` selects (three come from `owner-checks/`: 0x00D6BAC0, 0x00E8D2D0, 0x00EE82D0; see the table).
Overview and the state of every other row: `../README.md`, `../RECONCILE.tsv`.

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x009A23E0 | ``anonymous namespace'::GFUpdateFontTextureCache` | `?GFUpdateFontTextureCache@?A0xfe46a155@@YIXXZ` | `rows/009a23e0/009a23e0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00A04200 | ``anonymous namespace'::TransformControllerInputFromRadiallyToRectangularlyLimited` | `?TransformControllerInputFromRadiallyToRectangularlyLimited@?A0x9ab0773c@@YI?AVC2DVector@@ABV2@@Z` | `rows/00a04200/00a04200.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x00A10B80 | `WordWrap_String::TokenizeA` | `?TokenizeA@WordWrap_String@@QAEHPAPAD@Z` | `rows/00a10b80/00a10b80.cpp` | B_NAMES / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x00A36D70 | `C3DMeshObject::HasEvent` | `?HasEvent@C3DMeshObject@@QBE_NABVCCharString@@ABVC3DAnimationBlendState@@ABVC3DAnimationManager@@@Z` | `rows/00a36d70/00a36d70.cpp` | A_BYTES_TEST / EXACT | RELOCATION_MATCH PASS | - |
| 0x00A43EE0 | `std::_Destroy<CLipSyncFrameData>` | `??$_Destroy@VCLipSyncFrameData@@@std@@YIXPAVCLipSyncFrameData@@@Z` | `rows/00a43ee0/00a43ee0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | /Gr |
| 0x00A69180 | `CVolumeTexture::LoadFromDataStreamToExistingVolume` | `?LoadFromDataStreamToExistingVolume@CVolumeTexture@@QAEXAAVCDataInputStream@@@Z` | `rows/00a69180/00a69180.cpp` | A_BYTES_TEST / CODE_FOLLOWS_UNRECORDED | RELOCATION_MATCH PASS | - |
| 0x00AC8360 | `QuadricOptimiserInternals::CVertexPairContraction::IsIllegal` | `?IsIllegal@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NXZ` | `rows/00ac8360/00ac8360.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | /Gr /d2inlT64 |
| 0x00AC9A60 | `QuadricOptimiserInternals::COptimisedPrimitive::FindAdjacentFaces` | `?FindAdjacentFaces@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ` | `rows/00ac9a60/00ac9a60.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x00ADD690 | `C3DBoundingSphere::FastBuildFromPoints` | `?FastBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@J@Z` | `rows/00add690/00add690.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00BC7660 | `CEnginePrimitiveManagerText::Render2DPrimitive` | `?Render2DPrimitive@CEnginePrimitiveManagerText@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCEngineSubPrimitiveChain@@W4ESubPrimitiveType@@@Z` | `rows/00bc7660/00bc7660.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00D27D20 | `NScript::CQ_EndGameScript::DoTheCoolEffects` | `?DoTheCoolEffects@CQ_EndGameScript@NScript@@QAEXXZ` | `rows/00d27d20/00d27d20.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00D34B30 | `std::vector<CScriptThing, std::allocator<CScriptThing>>::_M_fill_insert` | `?_M_fill_insert@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXPAVCScriptThing@@IABV3@@Z` | `rows/00d34b30/00d34b30.cpp` | B_NAMES / EXACT | RELOCATION_MATCH PASS | /d2inlT1 /d2inlS21 |
| 0x00D6BAC0 | `NScript::CQ_HangingTreeEvilScript::CHTE_AmbushPoint::Main` | `?Main@CHTE_AmbushPoint@CQ_HangingTreeEvilScript@NScript@@EAEXXZ` | `owner-checks/wait-flags/selected/00d6bac0/00d6bac0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00DAADD0 | `NScript::CQ_NewOakValeIntroScript::Init` | `?Init@CQ_NewOakValeIntroScript@NScript@@UAEXXZ` | `rows/00daadd0/00daadd0.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | /Gr /d2vol6 |
| 0x00E0CA50 | `NScript::CQ_UndeadRisingScript::CUndeadRisingFirefly::Main` | `?Main@CUndeadRisingFirefly@CQ_UndeadRisingScript@NScript@@EAEXXZ` | `rows/00e0ca50/00e0ca50.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00E200B0 | `NScript::CQR_EscortTraderScript::WatchForTraderDead` | `?WatchForTraderDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z` | `rows/00e200b0/00e200b0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00E8D2D0 | `NScript::CV_GhostGrannyNecklaceScript::GhostGrannyHints` | `?GhostGrannyHints@CV_GhostGrannyNecklaceScript@NScript@@QAEXXZ` | `owner-checks/bandit-movie/granny/revised/00e8d2d0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00EE82D0 | `NScript::CCS_OakValeRevisitedScript::Main` | `?Main@CCS_OakValeRevisitedScript@NScript@@UAEXXZ` | `owner-checks/wait-flags/selected/00ee82d0/00ee82d0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00EEA240 | `NScript::CExpression_FollowScript::FollowThread` | `?FollowThread@CExpression_FollowScript@NScript@@QAEXXZ` | `rows/00eea240/00eea240.cpp` | A_BYTES_TEST / EXACT | RELOCATION_MATCH PASS | - |
| 0x00F3C990 | `CTriangleStripifier2::FillInPolygons` | `?FillInPolygons@CTriangleStripifier2@@AAEXABV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@0ABV?$CArray@_N@@AAV?$CArray@J@@AAV2@_N@Z` | `rows/00f3c990/00f3c990.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | /GS /Gr |
| 0x01223F00 | `_global::`dynamic initializer for 'g_StreamingFontCacheBufferData''` | `_$E7` | `rows/01223f00/01223f00.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x01223F60 | `_global::`dynamic initializer for 'g_StreamingFontCacheBufferData2''` | `_$E9` | `rows/01223f60/01223f60.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |

- Four rows are new function starts with no manifest line (the Codex T1B rows 0x00D27D20, 0x00E200B0, 0x00E8D2D0, 0x00EEA240, named by
  `pending/2026-12-06_alloc_factories/POOL_T1B.tsv` and `function_partition/REFERENCED_QUEUE.tsv`, both PDB name sets): `apply_new_rows.py`
  adds their manifest lines (the batch_template form) and `BOUNDS.tsv` their boundary starts. 0x00EEA240 and 0x00D27D20 / 0x00E200B0 /
  0x00E8D2D0 were held earlier as compile-order / source / frame residue (T1B14, T1B10 notes); Codex's sources match in plain C++ under
  today's headers (no inline-budget or compile-order device; 0x00E8D2D0 has only a self-address helper naming its own leaf), so no device
  ruling applies.
- 11 manifest names relabelled from placeholders (`MANIFEST_RELABEL.tsv`); the two `_$E` rows take the catalog form
  `` _global::`dynamic initializer for '<global>'' `` from Codex's LABELS.
- 0x00A69180 is an extent row: `GAPS.tsv` records the code after it (0x00A694E0 `CVolumeTexture::SaveToFile`, 0x00A69510 `LoadFromFile`,
  Codex answers section 7) in `manifest-gaps.tsv`.
- Devices with precedent: `/Og- /d2vol6` in 0x00DAADD0 (with its `// Inline-budget:` line; the GOTCHAS 2026-11-13 lever), `/d2inlT1 /d2inlS21`
  in 0x00D34B30 and `/d2inlT64` in 0x00AC8360 (owner decision 2026-11-08, flag form), `// Inline-budget:` regions in 0x00E0CA50; the nf88 own-class
  Alloc helper in 0x00D6BAC0 (R2) and 0x00DAADD0.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 22 / 22 MATCH or RELOCATION_MATCH, test PASS; no swept flag or pragma |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged source or test |
| pk_all `--leaf` | EQ 124, NOADDR 391, **NEQ 0** |
| vtgate2 | 8 objects: 6 GATE2 OK; 2 as recorded in `VT_ACCEPT.tsv` (land_check compares the verdict lines to `logs/vt_<addr>.expected`): 0x00D6BAC0 (no retail table for `??_7CHTE_AmbushPoint`, no RTTI; the landed 0x00D69D50 emits the same table with the same verdict at HEAD; vtnortti: CEntityScriptBase 7 / 7 OK) and 0x00DAADD0 (RETAIL_LONGER on CLevelScriptBase / CQ_NewOakValeIntroScript, header declares 5 slots; the landed 0x00DBEFC0 / 0x00DAAC00 emit both at HEAD with the same RETAIL_LONGER and 3 more BAD slots) |
| Real VC7.1 link | 22 row objects + 82 landed definers v the definers alone: 14 v 11 LNK2005 lines, **0 new LNK2005 symbols** |
| Tracker | 13 moves == `EXPECTED_MOVES.tsv` (9 `-` -> agree_pdb, 2 `_$E` rows -> agree_unverified, 0x009A23E0 agree_unverified -> agree_pdb, 0x0044B110 standin -> agree_std through 0x00DAADD0's binding); no address gains a spelling |
| Table | 21 adds, 0 misses; multi-target 20 -> 20 |
| Booking | UNMATCHED_ROWS -16, UNMATCHED_NOW -15, RESERVED marked 20 |

Last line of a passing run: `P33_G02_GATES_PASS`.

## Taken out of this kit
0x00E2EC30 and 0x00F1EED0 (gated with g02 at first): both bind `?NullString@CScriptThing@@1VCCharString@@A` (protected; the PDB spelling)
where the landed binder 0x00E39140 binds the public `@2`, which moves 0x0143E8EC agree_unverified -> split_fixable. The NullString
family is an open owner decision (HANDOFF 2026-12-14), so they are held (`../RECONCILE.tsv`).
