# Pass 33 rows, kit g03: 17 new Codex pass 33 rows whose only open gate was a LNK2005 that HEAD already has (2026-12-14)

Staged and gated; nothing landed. Base: HEAD fe0a15508f (g01 landed in 56dc425e6a + 0bda203336, g02 in fe0a15508f). Gated by `land_check.sh` on a clean
worktree at fe0a15508f (log `logs/land_check.log`). No script from the Codex package was run.

## Why these rows were not in g01 / g02
Each row object, linked with the landed definers of the symbols it defines, gives a LNK2005 that the definers' own link does not: the
row emits a pick-any copy of a header body whose landed owner is strong. For every such symbol this kit names a landed row that already
defines the same symbol at HEAD (`HEAD_DUPLICATES.tsv`, 18 row / symbol lines, 13 symbols; found by compiling HEAD's sources and reading
`llvm-objdump -t`; 0x0064D3A5 alone covers `CBaseIntelligentPointer::GetPItem` for 6 rows). Those landed rows are in `DEFINERS.txt`, so
the definers-alone link already reports the duplicate: it is HEAD's own (the owner port, rule R-LNK2005-HEADER, is debt that exists
without these rows). The land_check link gate refused five candidates whose "HEAD emitter" was the strong owner itself (0x00437D10,
0x00AFAE50, 0x0094AB00, 0x00BAA870, 0x00BD3070); they are held (`../RECONCILE.tsv`).

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x00507070 | `CWorldMap::BuildStaticMapGenerationVisibilityInfo` | `?BuildStaticMapGenerationVisibilityInfo@CWorldMap@@QAEXAAVCStaticMapGenerationVisibiilityInfo@@@Z` | `rows/00507070/00507070.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x0059FC17 | `CTCInventoryTrade::AlreadyHaveSpecial` | `?AlreadyHaveSpecial@CTCInventoryTrade@@AAE_NJ@Z` | `rows/0059fc17/0059fc17.cpp` | A_BYTES_TEST / EXACT | RELOCATION_MATCH PASS | - |
| 0x005F59C7 | `CTCInventoryAbilities::ConstructPCExpressionsList` | `?ConstructPCExpressionsList@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@PAV23@@Z` | `rows/005f59c7/005f59c7.cpp` | A_BYTES_TEST / EXACT | RELOCATION_MATCH PASS | - |
| 0x00621F70 | `CTCInventoryQuests::TakeQuest` | `?TakeQuest@CTCInventoryQuests@@QAEXJ@Z` | `rows/00621f70/00621f70.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00651273 | `NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::DrawAt` | `?DrawAt@CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@UAEMABVC2DVector@@ABVCEnginePrimitivePrepareInfo@@@Z` | `rows/00651273/00651273.cpp` | A_BYTES_TEST / EXACT | RELOCATION_MATCH PASS | /Os |
| 0x007542B0 | `CTCLook::OnAppearanceDraw` | `?OnAppearanceDraw@CTCLook@@UAE_NAAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@3@@Z` | `rows/007542b0/007542b0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x007A76F0 | `CTCBattleCharge::CreateStartUpEffect` | `?CreateStartUpEffect@CTCBattleCharge@@AAEXXZ` | `rows/007a76f0/007a76f0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x007D75A0 | `CTCTavernGameCardPairs::GetRandomCard` | `?GetRandomCard@CTCTavernGameCardPairs@@UAEXAAJ0JJ@Z` | `rows/007d75a0/007d75a0.cpp` | A_BYTES_TEST / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x007E0F20 | `CTCAICreatureWillPowerIndicator::FrameUpdate` | `?FrameUpdate@CTCAICreatureWillPowerIndicator@@UAEXXZ` | `rows/007e0f20/007e0f20.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x007F6200 | `CTCTargetingAI::UpdatePBestEnemyCreatureForAttack` | `?UpdatePBestEnemyCreatureForAttack@CTCTargetingAI@@QAEX_N@Z` | `rows/007f6200/007f6200.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x00807C30 | `std::__find_if<NPlayerTargeting::CTargetPoint *, CFilter_Bind3<CThingFilter_IsInFOV, `anonymous namespace'::CTargetPointFilter_FurtherFromPosThan, std::unary_negate<`anonymous namespace'::CTargetPointFilter_IsLockedTarget>>>` | `??$__find_if@PAVCTargetPoint@NPlayerTargeting@@V?$CFilter_Bind3@VCThingFilter_IsInFOV@@VCTargetPointFilter_FurtherFromPosThan@?A0x679bfd01@@V?$unary_negate@VCTargetPointFilter_IsLockedTarget@?A0x679bfd01@@@std@@@@@std@@YIPAVCTargetPoint@NPlayerTargeting@@PAV12@0V?$CFilter_Bind3@VCThingFilter_IsInFOV@@VCTargetPointFilter_FurtherFromPosThan@?A0x679bfd01@@V?$unary_negate@VCTargetPointFilter_IsLockedTarget@?A0x679bfd01@@@std@@@@ABUrandom_access_iterator_tag@0@@Z` | `rows/00807c30/00807c30.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x00807F20 | `std::__find_if<NPlayerTargeting::CTargetPoint *, `anonymous namespace'::CTargetPointIsNotEnemyOfThing>` | `??$__find_if@PAVCTargetPoint@NPlayerTargeting@@VCTargetPointIsNotEnemyOfThing@?A0x286e887b@@@std@@YIPAVCTargetPoint@NPlayerTargeting@@PAV12@0VCTargetPointIsNotEnemyOfThing@?A0x286e887b@@ABUrandom_access_iterator_tag@0@@Z` | `rows/00807f20/00807f20.cpp` | B_NAMES / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x00871CB0 | `CCombatActionBase::GetTarget` | `?GetTarget@CCombatActionBase@@QBEPBVCThing@@XZ` | `rows/00871cb0/00871cb0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x008E9B70 | `NCreatureMode::CModeStrafe::AnimUpdate` | `?AnimUpdate@CModeStrafe@NCreatureMode@@UAEXAAVCAnimateThing@@@Z` | `rows/008e9b70/008e9b70.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00A3A410 | `CWADBank::AddFile` | `?AddFile@CWADBank@@QAEXABVCWideString@@@Z` | `rows/00a3a410/00a3a410.cpp` | A_BYTES_TEST / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x00BCA510 | `CEngineVertexBufferPool::GetBuffer` | `?GetBuffer@CEngineVertexBufferPool@@QAEPAV?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@W4EVertexType@@JJKW4EVertexBufferPool@@@Z` | `rows/00bca510/00bca510.cpp` | B_NAMES / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | - |
| 0x00F277F0 | `std::vector<CHeroSoulsCreatureDef, std::allocator<CHeroSoulsCreatureDef>>::_M_fill_insert` | `?_M_fill_insert@?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAEXPAVCHeroSoulsCreatureDef@@IABV3@@Z` | `rows/00f277f0/00f277f0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | /Og- /d2vol5 |

- 0x00871CB0 `CCombatActionBase::GetTarget` is a BUCKETS row (TAIL_NEW) that is not in UNMATCHED_ROWS.tsv, so booking drops 16 lines
  from UNMATCHED_ROWS / UNMATCHED_NOW and marks 16 in RESERVED, for 17 rows.
- 7 manifest names relabelled from placeholders (`MANIFEST_RELABEL.tsv`); no new function start, no extent gap (`GAPS.tsv` is empty).
- Devices with precedent (owner decision 2026-11-08: inline-budget devices with an `// Inline-budget:` line; size / frame pragmas):
  `optimize("s"/"t"/"y")` and `auto_inline` regions in 0x0059FC17, 0x005F59C7, 0x00651273 (a size region around the row-local
  `CEnginePrimitive2DSprite` constructor), 0x008E9B70; `inline_depth(0)` in 0x007F6200 and 0x00F277F0 (with `optimize("g",on)`);
  `// Inline-budget:` lines in 0x00507070, 0x0059FC17, 0x005F59C7, 0x007F6200, 0x008E9B70, 0x00F277F0. `#pragma intrinsic(sqrt / memcmp)`
  in 0x007F6200 and 0x00A3A410. No compile-order scaffolding, no `__asm`.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 17 / 17 MATCH or RELOCATION_MATCH, test PASS; no swept flag or pragma |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged source or test |
| pk_all `--leaf` | EQ 188, NOADDR 808, **NEQ 0** |
| vtgate2 | 6 objects: 5 GATE2 OK; 1 as recorded in `VT_ACCEPT.tsv`: 0x00F277F0 (no RTTI for `??_7CHeroSoulsCreatureDef`; vtnortti against retail table 0x012FB500 from the binding table is GATE2 OK, `logs/vtnortti_00f277f0.txt`) |
| Real VC7.1 link | 17 row objects + 142 landed definers (the HEAD emitters of `HEAD_DUPLICATES.tsv` included) v the definers alone: 30 v 26 LNK2005 / LNK1169 lines, **0 new LNK2005 symbols** (`logs/LINK_new.txt` empty) |
| Tracker | 9 moves == `EXPECTED_MOVES.tsv` (8 rows `-` -> agree_pdb; 0x0129CFD0 `??_7CWADBankStateBlock@@6B@` `-` -> agree_pdb through 0x00A3A410's table add); no address gains a spelling outside it |
| Table | 28 adds, 0 misses; multi-target 20 -> 20 |
| Booking | UNMATCHED_ROWS -16, UNMATCHED_NOW -16, RESERVED marked 16 |

Last line of a passing run: `P33_G03_GATES_PASS`.
