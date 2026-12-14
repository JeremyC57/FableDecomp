# Pass 33 rows, kit g05: 8 held rows cleared of LNK2005 by porting 11 landed owners (route R-LNK2005-HEADER) (2026-12-14)

Staged and gated; nothing landed. Base: HEAD b42f9c1fcd (g01-g04 landed). Gated by `land_check.sh` on a clean worktree at that HEAD
(log `logs/land_check.log`). No script from the Codex package was run.

## What this kit does
These eight Codex rows were held because each emits a pick-any (selection 2) copy of a shared-header body whose landed owner
defined it strongly: a new LNK2005 in the real link (`../RECONCILE.tsv`, "new LNK2005, no landed HEAD emitter"). Route
R-LNK2005-HEADER ports the owner instead of holding the row. Each owner below keeps its HEAD comment block, gains a coordinator note
and a full `// Leaf:` line, takes the held row's preprocessor prelude (its `#define` / `#include` block, so the owner's copy is
the held row's copy) and emits the shared body out of line as the one pick-any COMDAT. It does that through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail`. Most helpers take the address. The constructors 0x0043E470 and 0x00C1BD20 use a
placement-new helper at `inline_depth(0)`. The virtual 0x004AAB50 uses a qualified call. This is the h1..h15 form of the pass 32 C32W
units (GOTCHAS nf86 / nf88; 0x004CDAE0, 0x008C7A70). No header changes, so no includer is affected. The owners' HEAD text is kept
in `logs/owner_was/`. `FILES.tsv` lines of kind `replace` carry the HEAD sha1 of the file they replace, and `land_check.sh` refuses a
tree whose text differs.

| Owner | Symbol it now emits pick-any | Held row whose prelude it takes |
|---|---|---|
| 0x0043E4D0 | `?GetVStringWidth@CFontBank@@QBEMABVCWideString@@@Z` | 0x00437D10 |
| 0x0099EFB0 | `??4CCharString@@QAEABV0@ABV0@@Z` | 0x0099FB60 |
| 0x005CC530 | `?GFRoundFloatNear@@YIMMJ@Z` | 0x00AFAE50 |
| 0x00AF8F00 | `?ScaleParticleDimensions@CParticleSystem@NParticleEngine@@QBEXAAVC2DVector@@@Z` | 0x00AFAE50 |
| 0x009A0CF0 | `?AttachTextureToStage@CRenderManagerCore@@QAEXJPBVCTexture@@@Z` | 0x00BAA870 |
| 0x009E1280 | `?PrepareForRender@CShaderRenderManager@@QAEXK@Z` | 0x00BAA870 |
| 0x0043E470 | `??0CRGBFloatColour@@QAE@ABVCRGBColour@@@Z` | 0x00BD3070 |
| 0x00BD8800 | `?GetTextureDecal@CEngineInternalPrimitiveMorphInfo@@QAEPAVCEngineTextureDecal@@JJ@Z` | 0x00BD3070 |
| 0x00C1BD20 | `??0CFloatPair@@QAE@MM@Z` | 0x00C461E0 |
| 0x008ABD10 | `??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z` | 0x00E19560 |
| 0x004AAB50 | `?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z` | 0x00EF9280 |

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x00437D10 | `CPlayerGui::FormatStringForArea` | `?FormatStringForArea@CPlayerGui@@SIXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@@Z` | `rows/00437d10/00437d10.cpp` | A_BYTES_TEST / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x0099FB60 | `_global::GFIntVectorToCharString` | `?GFIntVectorToCharString@@YI?AVCCharString@@ABV?$vector@JV?$allocator@J@std@@@std@@@Z` | `rows/0099fb60/0099fb60.cpp` | B_NAMES / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x00AFAE50 | `NParticleEngine::CPSCRenderSprite::AddToBoundingSphere` | `?AddToBoundingSphere@CPSCRenderSprite@NParticleEngine@@UAE_NAAVC3DBoundingSphere@@MAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@@Z` | `rows/00afae50/00afae50.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00BAA870 | `CEnginePrimitiveManagerRepeatedZSprites::RenderFromSortList` | `?RenderFromSortList@CEnginePrimitiveManagerRepeatedZSprites@@AAEXAAVCEngineInternalPrimitiveRepeatedZSprite@@@Z` | `rows/00baa870/00baa870.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00BD3070 | `CEnginePrimitiveManagerAnimatedMeshesBase::RenderMeshPrimitive` | `?RenderMeshPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@QAEXAAVCEngineSubPrimitiveAnimatedMesh@@W4ERenderPassType@@@Z` | `rows/00bd3070/00bd3070.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x00C461E0 | `CAmbientCube::InterpolateLevel` | `?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z` | `rows/00c461e0/00c461e0.cpp` | B_NAMES / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x00E19560 | `NScript::CQ_WhiteBalverineWWScript::SpawnBalverines` | `?SpawnBalverines@CQ_WhiteBalverineWWScript@NScript@@QAEXXZ` | `owner-checks/white-gates63/selected/00e19560.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | /Og- /d2vol9 |
| 0x00EF9280 | `NScript::Cjoss_test_scriptsScript::Main` | `?Main@Cjoss_test_scriptsScript@NScript@@UAEXXZ` | `rows/00ef9280/00ef9280.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |

- 2 manifest names relabelled (`MANIFEST_RELABEL.tsv`). No new start, no extent gap.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 19 / 19 (8 rows + 11 owners) MATCH or RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged source or test |
| pk_all `--leaf` (rows and owners) | EQ 93, NOADDR 414, **NEQ 0** |
| vtgate2 | 3 objects, 3 GATE2 OK |
| Real VC7.1 link, rows | 8 row objects + 67 landed definers (owners at their new text) v the definers alone: 9 v 4 LNK2005 / LNK1169 lines, **0 new LNK2005 symbols** |
| Real VC7.1 link, owners | 11 new owner objects + the 9 landed definers of what they define v HEAD's 11 owner objects + the same definers: 2 v 2 lines, **0 LNK2005 symbols gained** |
| Tracker | 3 moves == `EXPECTED_MOVES.tsv` (0x0099FB60, 0x00AFAE50, 0x00EF9280 `-` -> agree_pdb; the other five rows were agree_pdb / agree_descriptive through the manifest already); no address gains a spelling |
| Table | 5 adds, 0 misses |
| Booking | UNMATCHED_ROWS -8, UNMATCHED_NOW -8, RESERVED marked 8 |

Last line of a passing run: `P33_G05_GATES_PASS`.

Note: the rows' definer list (`DEFINERS.txt`) is the c93f6c2da2 measurement plus the owners. A g01-g04 row that defines one of these
symbols strongly would be missing from it. Those kits passed the same link gate, so this is unlikely.
