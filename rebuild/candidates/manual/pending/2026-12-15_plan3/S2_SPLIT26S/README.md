# Plan 3 kit S2_SPLIT26S: nine thing-component hooks take their PDB selves, and three of them call their GetSubDef homes by PDB name

Staged and gated; nothing landed. N2 round 9, the selves that follow S2_SPLIT26 (landed 6b8c46a2a9). The coordinator assigned these 9 addresses below 0x00840000 to this kit, and N1 excludes them.
- 9 landed rows change (sources; 3 tests). 0x004DC83E and 0x007B2A90 also change file names: catalog Module / Source / TestSource, and the manifest relabel.
- 6 shared headers gain a declaration-only opt-in each, with no layout change: CTCDecapitation.h, CTCHasName.h, CTCBoastingPodium.h, CTCHeroCentre.h, CTCGuard.h, CTCActionUseReadable.h.
- Tables:
  - self_symbols: 9 replaced (SELF_SYMBOLS / RENAMED).
  - reloc_bindings: 3 `replace` lines (the callee stand-ins of the three wrong-class binders) and 2 deletes. The deletes are the row-local stand-ins of the base CTCBase::OnInitialActivate 0x00686870, `?BaseOnCreate@CTCActionUseBuyHouse@@QAEXXZ` (0x004DC83E) and `?OnCreate@CTCActionUseBase@@QAEXXZ` (0x007B2A90). Its PDB name is bound already, witness 0x005D9C90.
  - No descriptive_names line for any of the 9 addresses before or after.
- 12 tracker moves (EXPECTED_MOVES):
  - 9 selves to agree_pdb: 3 standin, 6 agree_unverified;
  - 3 homes split_fixable -> agree_pdb: 0x004DC858, 0x007B44E0, 0x007E8200.
- 0x00686870 stays split_fixable. Its last stand-in binder is 0x0076C830 (`?CTCEnemy_base_OnInitialActivate@@YIXPAVCTCEnemy@@@Z`), outside this kit (FINDINGS S2_SPLIT26S-2).
- The multi-address self name `?OnCreate@CTCActionUseBuyHouse@@QAEXXZ` (0x004DC83E, 0x0072E7F0, 0x007B2A90) is gone. The count only shrinks, and every new self is held by one address.
- No excl10 / N1 / K02 / K02b / n13 address.
- Gated on origin/FullDecomp f79b47a740 (after S2_SPLIT26's landing 6b8c46a2a9; tools02i's step 3c applied). The run ends with `KIT_S2_SPLIT26S_GATES_PASS`.

## Selves (evidence per row: the vftable slot, the PDB function sets and the Ego_r PDef layout line)
In rtti-vtables-full.tsv, slot 4 is CTCBase::OnCreate and slot 6 is OnInitialActivate. The function sets are `ghidra_out/egor_obj_functions.tsv` (release objects) and `fablewin_obj_functions.tsv`. The layout lines come from `ghidra_out/struct_layouts_egor.tsv`.

| row | was | now (Ego_r + FableWin) | vftable slot | Ego_r layout line (PDef) | def type, home |
|---|---|---|---|---|---|
| 0x004DC83E | `?OnCreate@CTCActionUseBuyHouse@@QAEXXZ` | `?OnInitialActivate@CTCInterestingToVillagers@@EAEXXZ` (private virtual; release tc_register.obj, 29 B) | ??_7CTCInterestingToVillagers@@6B@ 0x012402F4 slot 6 | `CTCInterestingToVillagers 16 12 CDefPointer<CInterestingToVillagersDef_const_> PDef` | CInterestingToVillagersDef, 0x004DC858 |
| 0x007B2A90 | `?OnCreate@CTCActionUseBuyHouse@@QAEXXZ` | `?OnInitialActivate@CTCGuard@@UAEXXZ` (release tc_guard.obj, 29 B) | ??_7CTCGuard@@6B@ 0x0126D80C slot 6 | `CTCGuard 68 12 CDefPointer<CGuardDef_const_> PDef` | CGuardDef, 0x007B44E0 |
| 0x0072E7F0 | `?OnCreate@CTCActionUseBuyHouse@@QAEXXZ` | `?OnCreate@CTCActionUseBuyHouse@@UAEXXZ` (release tc_action_use_buy_house.obj, 29 B) | ??_7CTCActionUseBuyHouse@@6B@ 0x01266A7C slot 4 | `CTCActionUseBuyHouse 32 20 CDefPointer<CBuyHouseDef_const_> PDef` | CBuyHouseDef, 0x0072EF60 |
| 0x007E8140 | `?OnCreate@Owner@@QAEXXZ` | `?OnCreate@CTCActionUseReadable@@UAEXXZ` (release tc_action_use_readable.obj, 28 B) | ??_7CTCActionUseReadable@@6B@ 0x0123F234 slot 4 | `CTCActionUseReadable 28 20 CDefPointer<CReadableDef_const_> PDef` | CReadableDef, 0x007E8200 |
| 0x0077D3D0 | `?OnCreate@CTCHeroCentre@@QAEXXZ` | `?OnCreate@CTCHeroCentre@@UAEXXZ` (tc_hero_centre.obj, 19 B) | 0x0126AF94 slot 4 | `CTCHeroCentre 60 12 CDefPointer<CHeroCentreDef_const_> PDef` | CHeroCentreDef, 0x0077E430 |
| 0x00785150 | `?OnCreate@CTCVolumeContainmentTracker@@QAEXXZ` | `...@@UAEXXZ` (tc_volume_containment_tracker.obj, 19 B) | 0x0126B66C slot 4 | `CTCVolumeContainmentTracker 36 28 CDefPointer<CTCVolumeContainmentTrackerDef_const_> PDef` | 0x00785010 |
| 0x007EF700 | `?OnCreate@CTCDecapitation@@QAEXXZ` | `...@@UAEXXZ` (tc_decapitation.obj, 19 B) | 0x01240534 slot 4 | `CTCDecapitation 20 16 CDefPointer<CDecapitationDef_const_> PDef` | 0x007EFC50 |
| 0x007F4C80 | `?OnCreate@CTCHasName@@QAEXXZ` | `...@@UAEXXZ` (tc_has_name.obj, 19 B) | 0x01240AA4 slot 4 | `CTCHasName 16 12 CDefPointer<CHasNameDef_const_> PDef` | 0x007F4C90 |
| 0x00813B70 | `?OnCreate@CTCBoastingPodium@@QAEXXZ` | `...@@UAEXXZ` (tc_boasting_podium.obj, 19 B) | 0x0124346C slot 4 | `CTCBoastingPodium 48 44 CDefPointer<CBoastingPodiumDef_const_> PDef` (retail +0x28: its CVectorMap is 4 bytes smaller) | 0x008148C0 |

Binders of the old selves: none.
- The census binders column holds `self` only for all nine.
- No reloc_bindings line names any old self.
- The vftables are not landed rows that bind them.
- RENAMED.tsv feeds the residual census (3b) all the same.

The three wrong-class binders' callees (0x004DC83E, 0x007B2A90, 0x007E8140) went with their selves, as S2_SPLIT26 held them:
- `?Register@Registrar@@QAEXPAUCMemberArg@@@Z`, `?DoThing@SomeInner@@QAEXPAUVec3@@@Z` and `?Consume@Consumer@@QAEXPAH@Z`
- become `??$GetSubDef@V<T>@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBV<T>@@@@@Z`, letters only (declared with no body, so no copy).

## Device
Each row now defines its member on the shared class header, with the PDB access:
- the generated tiny-body local models are gone;
- `ParentThing->PeekBaseDef().GetSubDef(&PDef);` on engine/CThing.h, plus the base call where retail makes one:
  - `CTCBase::OnInitialActivate()` tail jump for the two OnInitialActivate rows;
  - `CTCActionUseBase::OnCreate()` before the lookup in 0x007E8140, a tail jump after it in 0x0072E7F0.

Headers:
- CTCInterestingToVillagers.h and CTCVolumeContainmentTracker.h (FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE) already declare the member.
- The six opt-ins:
  - FABLE_RETAIL_CTCDECAPITATION_ONCREATE
  - FABLE_RETAIL_CTCHASNAME_ONCREATE (with NPCSHORTNAME)
  - FABLE_RETAIL_CTCBOASTINGPODIUM_ONCREATE
  - FABLE_RETAIL_CTCHEROCENTRE_ONCREATE (with CTCHEROCENTRE_CLASS)
  - FABLE_RETAIL_CTCGUARD_ONINITIALACTIVATE (with GUARD_REACT_TO_BRIBE_PASS27)
  - FABLE_RETAIL_CTCACTIONUSEREADABLE_ONCREATE (with PASS24 and CREADABLEDEF_USEINFO_PASS24)
- Every assert in those headers is pinned `_AT`, so step 4b sees no includer text change.

CTCActionUseBuyHouse has no engine header. 0x0072E7F0 keeps a local model, now derived from the shared CTCActionUseBase (FABLE_RETAIL_CTCACTIONUSEBASE_ONCREATE) with the Ego_r members.

0x004DC83E keeps HEAD's `optimize("s", on)`, placed after the includes; its TU is tc_register.obj.

Tests:
- 0x004DC83E, 0x007B2A90 and 0x007E8140 become mangled-name models linked against the row. HEAD's 0x007B2A90 test redefined the function itself.
- Each keeps its catalog PassPattern.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings; HDR_AS_HEAD empty: every new text is clean under strict headers |
| self multi-address (3c) | 1,032 -> 1,031 names at 2+ addresses, 0 widened or new; 9 respelt selves, 0 descriptive lines on an old spelling |
| residual census | 0 |
| regrade | 9 / 9 RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| header equivalence (4b) | 39 includers of the 6 headers; only the kit rows differ |
| pk_all | 0 NEQ gained |
| 6b | 9 new selves, 717 candidate objects read, none defines one; 0 clashes |
| leaf equality | LEAFEQ 9 / 9 (self map plus the callee / base maps) |
| owner link (7b, with the 3 + 8 homes and bases) | HEAD 3 LNK2005 lines (the old self shared by three objects), kit 0 |
| tracker | 12 moves == EXPECTED_MOVES; 0 addresses gain a spelling outside it |

## Findings (`FINDINGS.tsv`)
- S2_SPLIT26S-1: the six opt-ins are declaration only.
- S2_SPLIT26S-2: 0x00686870 CTCBase::OnInitialActivate keeps one stand-in binder, 0x0076C830. It is a free `__fastcall` stand-in; its respell is a member-call model change outside this kit.

## Landing
After S2_SPLIT26 (landed 6b8c46a2a9). Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SPLIT26S \
      "land: nine thing-component hooks take their PDB selves on the shared class headers, and three of them call their GetSubDef homes by PDB name (PLAN3 kit S2_SPLIT26S)" \
      "PLAN3 N2 S2_SPLIT26S: 9 self respells (2 renamed files), 3 callee and 2 base respells (LEAFEQ 9 / 9), 6 declaration-only header opt-ins, 12 tracker moves to agree_pdb, 1 fewer multi-address self."
