# Plan 3 kit S2_FC5: three rows replace referenced fake stand-in GetDef / GetSubDef copies with the homes' real bodies

Staged and gated; nothing landed. Gated on origin/FullDecomp 30d696da09; the run ends with `KIT_S2_FC5_GATES_PASS`.
N2 round 10, family (c): single-caller pairs, home-first in catalog order (rank 3). Every home is already pick-any, so **no S kit**: this kit can land in any order.

- 3 landed rows change (sources only; tests unchanged):
  - 0x00747480 CTCStealth::UpdateViewability
  - 0x00894B90 CGameScriptInterface::SetCreatureBrain
  - 0x00801A50 CTCIdleScheduler::ChooseNewIdle. Its Leaf line was completed as `?ChooseNewIdle@CTCIdleScheduler@@QAEXXZ` (Ego_r.pdb, as the row's own comment cites).
- No header, table, catalog or tracker change (0 moves); selves unchanged.
- No excl10 address, no N1 / K02 / K02b / n13 row.
- The graded disassembly is unchanged in the lane for all three (SAME_TEXT against the HEAD objects).

| caller | symbol | home | HEAD caller copy | kit copy |
|---|---|---|---|---|
| 0x00747480 | GetDef<CEngineThemeDef> (by index) | 0x0063F3A0 | pick-any 25 B stand-in | 108 B c3706f98d915, IDENTICAL |
| 0x00894B90 | GetDef<CBrainDef> (by name) | 0x006D3E80 | pick-any 33 B stand-in | 104 B e3c4b031fc91, IDENTICAL |
| 0x00801A50 | GetSubDef<CIdleSchedulerDef> (+ its StatGetTypeName) | 0x00801670 | **NODUPLICATES** 27 B stand-in (explicit specialization) | 182 B fa4b5ea21a00 (19 B 301af6adba0e), IDENTICAL, pick-any |
| 0x00801A50 | GetDef<CThingBaseDef> | 0x0042AF3C | **NODUPLICATES** 31 B stand-in | 98 B e56672cd39e3, IDENTICAL, pick-any |

## Devices
- **0x00747480.** GETDEF_GLOBAL_BODY with the REREAD SetDynamicCast, over the shared CDefClassBase / CDefPointer / CDefinitionManager / CGameDefinitionManager (retail variant), as 0x007F0300 (NF49).
  - CEngineThemeDef stays a local model on the shared CDefClassBase, as in 0x007F0300: the shared engine/CEngineThemeDef.h is the minimap PASS31 variant.
  - The +0x88 float the row reads was the made-up `StealthFactor`. It is Ego_r CoverValue: Ego_r +0x8C, retail 4 below, as the header's MinimapTheme +0x90 and 0x007F0300's MaterialDef +0x8C show.
- **0x00894B90.** GETDEF_NAME_BODY in its ORIGINAL_PASS26 form (the `def.Get()` test, SetDynamicCast on a hit) with REREAD gives the home's 104 B form; without REREAD it is 112 B.
  - This answers nf346, which found the 0x008338D0 by-name copy at 112 B and unchanged by REREAD alone: the ORIGINAL_PASS26 text plus REREAD is the 104 B form (FINDINGS -2).
- **0x00801A50.** GETSUBDEF_BODY and the GetDef<CThingBaseDef> size body with GETDEF_GLOBAL_BODY and REREAD (this TU is /O2).
  - CIdleSchedulerDef is the home 0x00801670's model (: CParentDefClassBase, in-class inline StatGetTypeName), with Ego_r Period at +0x3C; a compile-time check asserts the offset.
  - This removes one of nf360's eleven strong same-TU GetDef<CThingBaseDef> definers, and a strong GetSubDef<CIdleSchedulerDef> one.

## T3
- Fixes `S2_K002 0x0063F3A0 open copy defect (pick-any)`: its one copy, 0x00747480, is now IDENTICAL.
- `S2_K002 0x006D3E80` stays open: 1 of 3 copies is fixed; 0x006D1E30 and 0x008338D0 remain.
- `nf360 0x0042AF3C`: 0x00801A50 no longer defines GetDef<CThingBaseDef> strongly, so 10 strong binders remain. The line stays open.
- T3_ADD: three port lines for the pairs set aside, which are not copy fixes:
  - 0x006B1F30 (GetDef<CSoundThemeDef>; local CDefPointer / CCharString header debt plus a GetAllThingsInRoughArea stand-in)
  - 0x007317D0 (a CDefPointer without a destructor, plus a strong fake GetEffectFromString body)
  - 0x007363A0 (two GetDef<CMeleeCombatAbilityDef> stand-ins, a stand-in _M_insert_overflow and a fake SetCombatType body)

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged sources, 0 gained warnings (HDR_AS_HEAD: the landed local models) |
| regrade | 3 / 3 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 0 HEAD debt; selection-change check: 2 symbols now pick-any (0x00801A50's two copies), every copy IDENTICAL; new-self check 0 |
| LEAFEQ | 3 / 3 (119 B / 95 B / 390 B) |
| owner link (7b, with the 4 homes) | LNK2005 2 -> 0 (HEAD: 0x00801A50's strong copies against 0x0042AF3C and 0x00801670), 0 LNK1169 lines in the saved logs, rc 145 -> 0 |
| tracker | 0 moves |
| 8b | 3 T3_PORT_QUEUE lines added |

## Landing
Any order (no S kit).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC5 \
      "land: three rows replace referenced fake stand-in GetDef / GetSubDef copies with the homes' real bodies on the shared def headers (PLAN3 kit S2_FC5)" \
      "PLAN3 N2 S2_FC5: 5 caller copies DIFFERENT -> IDENTICAL (2 of them strong), 0 tracker moves, no S kit."
