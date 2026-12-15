# Plan 3 kit S2_FC1: four GetDef / GetSubDef rows replace a referenced fake stand-in copy with the home's real body

Staged and gated; nothing landed. N2 round 10, work item 4 (family (c): stand-in def-side swaps). Each caller's PDB-named pick-any copy held a fake stand-in body and is referenced by its graded call: an open copy defect of the 2026-12-15 ruling. In catalog order (`shared_gates.catalog_order()`) every home of these pairs precedes its caller, so they are rank 3 (home-first: the link keeps the home's copy). An earlier draft ranked them caller-first by address; that was wrong (corrected before landing).
- 4 landed rows change their sources (tests are standalone copies, unchanged):
  - 0x005EA3C0 CTCTavernGame::GetBanter
  - 0x00692C30 CCreatureActionBase::GetActionSpeedParameter
  - 0x006C5630 CTCHeroOpinionDeedLog::PeekPDeedEffectsDef
  - 0x006BF9E0 CTCBuyableHouse::OnCreate
- They are below 0x00840000, in the GetDef / GetSubDef copy family assigned to N2.
- 1 shared header gains an add-only opt-in: CCreatureStatsDef.h, `FABLE_RETAIL_CCREATURESTATSDEF_TYPENAME_INLINE`. Its evidence is FableWin.pdb `?StatGetTypeName@CCreatureStatsDef@@SI?AVCCharString@@XZ`, 47 B in debug creature_action_base.obj with no Ego_r / Fable.exe copy. Step 4b: 10 includers, only the kit row differs.
- No table, catalog or tracker change: the callee names were already the PDB spellings; only the bodies behind them were fake. Selves unchanged.
- T3: fixes `S2_K002 0x005ED4A0 open copy defect (pick-any)` (its one referenced caller copy, 0x005EA3C0, is now IDENTICAL). `nf306 0x00696130` stays open (its binders 0x00858A20 / 0x00838BC0).
- No excl10 address (26 lines), and no N1 / K02 / K02b / n13 row.
- Gated on origin/FullDecomp 0f7a535beb (regated after the comment correction) (`logs/GATED_AT.txt`). The run ends with `KIT_S2_FC1_GATES_PASS`.

## The census at the tip
I compiled every caller and home of the S2_SELFIX2 DIFF_CAUSES and S2_K002 PICKANY_HOME_COPIES stand-in pairs at the tip (137 objects, excl10 left out):
- 120 pairs are still DIFFERENT and 6 are IDENTICAL now.
- None is caller-first in catalog order. This kit takes four of the smallest rows.
- 0x006700F0 is held (FINDINGS -3).

## The fix (S2_SUBDEF's def-side move)
In each row:
- the local def class, def-pointer models, local CDefClassBase / CDefinitionManager and same-TU stand-in body (with its made-up FindDef callee) go;
- the def side comes from the shared engine/<T>.h, CThingBaseDef.h and CDefinitionManager.h, whose visible noinline body is the real one:
  - GetSubDef: `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY`;
  - GetDef by global index: `..._GETDEF_GLOBAL_BODY`, with `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD` for the 108 B form;
  - GetDef<CThingBaseDef>: the home's size-mode body `..._GETDEF_CTHINGBASEDEF_SIZE_BODY`.
- the shared CDefPointer's destructor is the landed hand release.

The landed CThing / component models stay (HDR_AS_HEAD, 0 gained). Each graded body's disassembly is unchanged (LEAFEQ 4 / 4, no map line beyond the self).

| caller | symbol | home (selection) | before (caller) | after |
|---|---|---|---|---|
| 0x005EA3C0 | GetSubDef<CTavernGameDef> | 0x005ED4A0 (pick-any) | pick-any 11 B stand-in | 182 B 2e58f93c83a8, IDENTICAL |
| 0x00692C30 | GetSubDef<CCreatureStatsDef> | 0x00696130 (NODUPLICATES) | pick-any 25 B | 182 B f85733152ff9, IDENTICAL |
| 0x006C5630 | GetDef<COpinionDeedEffectsDef> | 0x006C76B0 (pick-any) | **strong** 25 B (an LNK2005 in HEAD) | pick-any 108 B c3706f98d915, IDENTICAL |
| 0x006BF9E0 | GetSubDef<CBuyableHouseDef> | 0x006C1B00 (NODUPLICATES) | pick-any 25 B | 182 B efa7ffd010ba, IDENTICAL |
| 0x006BF9E0 | GetDef<CThingBaseDef> | 0x0042AF3C (pick-any) | pick-any 25 B | 98 B e56672cd39e3, IDENTICAL |

## NODUPLICATES homes (FINDINGS -2)
- 0x00696130 and 0x006C1B00 are NODUPLICATES.
- Their callers' copies were pick-any in HEAD too: 6b counts them as HEAD debt, and 7b shows the same two LNK2005 lines on both sides. Now those copies are identical.
- Per the S2_SUBDEF-4 ruling, the homes' selection fix is my next kit, S2_FC1S.
- HEAD's LNK2005 line for GetDef<COpinionDeedEffectsDef> is gone with 0x006C5630's strong stand-in. tools02g's selection-change check reads that symbol: no other definer of it is strong or DIFFERENT.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (HDR_AS_HEAD: the 4 owners' landed local models) |
| self multi-address (3c) | 1,028 -> 1,028 |
| residual census (3b) | 0 |
| regrade | 4 / 4 RELOCATION_MATCH with test PASS (strict leaf) |
| header equivalence (4b) | 10 includers of CCreatureStatsDef.h, only the kit row differs |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 2 HEAD debt (the NODUPLICATES homes above), 1 selection change (0x006C5630, strong -> pick-any) read |
| leaf equality | LEAFEQ 4 / 4 |
| owner link (7b, with the 5 homes) | HEAD 3 LNK2005 lines, kit 2 (the gate's `lines=` count adds LNK1169), 0 gained |
| tracker | 0 moves == EXPECTED_MOVES |

Leaf line completed: 0x006BF9E0 (bare `OnCreate`).

## Landing
Independent of the other pending kits. S2_FC1S, the selection fix of 0x00696130 and 0x006C1B00, follows it.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC1 \
      "land: four GetDef / GetSubDef rows replace a referenced fake stand-in copy with the home's real body on the shared def headers (PLAN3 kit S2_FC1)" \
      "PLAN3 N2 S2_FC1: 5 caller copies DIFFERENT -> IDENTICAL, 1 strong stand-in copy gone, 1 add-only def-header opt-in, 0 tracker moves."
