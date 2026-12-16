# Plan 3 kit S1_NST1: CScreenMessage and CScriptScreenText move into NPlayerGui, GetCreatureFireAtPos into NThingShot, and three namespaced factories become their static Alloc

Staged and gated by N3 (S1 sweep, round 4, work item 3). Nothing is landed. This is the first nesting kit. The coordinator approved it after three no-build screens: a vftable screen, a header split and a token census over 514 compiled candidate objects.

The coordinator's rule for the kit: **a type moves whole or stays.** Every landed row whose object spells a moved type top-level moves with it, so no old and new spelling of a type coexist.

The kit was built with `naming_batch/respell_batch.py` (prep, hand edits, `build --hand`) and gated by the shared kit gate (stub `land_check.sh`).

- **8 landed rows change**, all below 0x00840000. No header, test or catalog change. No row is made thin, renamed or deleted.
- **Tables:** `reloc_bindings.tsv` gets 3 deletes and 5 adds. `self_symbols.tsv` gets 8 replaced lines.
- **11 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker; see below).
- **Scope:**
  - No identity-screen, excl10, K04-K07 or TWO_HOMES_TRIAGE address among the owners.
  - No pending N1_* / S2_* kit names them.
  - No rename-map line holds a `??_7` / `??_R` / `??_G` / `??_E` symbol. None of the 8 objects emits a vftable (vtgate2: 0 objects).
- **Includer grep (case-insensitive):** no landed source or test includes any of the 8 files. include_gate.py: 8 changed paths, 0 includer lines.
- **Gated on origin/FullDecomp** 2c0936ade1, which is after 620c90ea47 (N4_TOOLS3 patch 01) (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_NST1_GATES_PASS`.

## The types and rows (every new self Ego_r + FableWin)
| type | rows | new selves | how |
|---|---|---|---|
| NPlayerGui::CScreenMessage (player_gui.obj) | 0x00438020, 0x004380A0, 0x004381B0: every landed object that spells the type | `??0CScreenMessage@NPlayerGui@@QAE@ABVCWideString@@JJ@Z`, `?GetText@CScreenMessage@NPlayerGui@@QBE?AVCWideString@@XZ`, `?IsHardCoded@CScreenMessage@NPlayerGui@@QBE_NXZ` | Each row's local layout model is wrapped in `namespace NPlayerGui`. `engine/CPlayerGui.h` only forward declares the class, inside that namespace, so no header line is needed. 0x004380A0's bare `// Leaf: GetText` becomes the full self. |
| NPlayerGui::CScriptScreenText | 0x0043F490 | `??0CScriptScreenText@NPlayerGui@@QAE@ABV01@@Z` | struct -> class (U -> V), members public, in `namespace NPlayerGui`. |
| NThingShot::GetCreatureFireAtPos (tc_shot_definition_base.obj) | 0x007BEDF0 | `?GetCreatureFireAtPos@NThingShot@@YI?AVC3DVector@@ABVCThing@@@Z` | Defined on `engine/NThingShotHelpers.h`'s declaration; the creature is passed by const reference (the same pointer). Its three landed callers 0x007BC15A / 0x007BC8FC / 0x007BCA30 already bind this spelling (S2_CST-2: they are in OWNER_DEFINERS.txt and link with the kit). |
| NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes (Alloc in tc_register.obj) | 0x004D5E44 | `?Alloc@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@SIPAVCTCBase@@AAVCThing@@@Z` | The local model is wrapped in its namespace in place. The factory returns the component as its CTCBase (offset 0). The ctor binding moves to the ctor's own landed self `??0CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@QAE@PAVCThing@@@Z` (0x007E14C0). |
| NCreatureMode::CModeScorpionKingExhausted / CModeDragonFireBeam (Alloc in tc_creature_mode_manager.obj) | 0x0073A290, 0x0073A540 | `?Alloc@CModeScorpionKingExhausted@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z`, `?Alloc@CModeDragonFireBeam@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` | `engine/NCreatureMode.h` declares neither class, so the local models are wrapped in place (coordinator ruling). Both lines go on that header's later round. The return type `CTCCreatureModeManager::CModeBase` comes from `engine/CTCCreatureModeManager.h` (with `ETCInterfaceType.h`, as the landed 0x00742460 includes it). The ctor bindings move to the ctors' landed selves 0x008D82B0 / 0x008D8620, the S1 side of a straddle; those rows are not changed. |

Proof: OBJEQ_RENAME on all 8 rows. The map holds the self plus, for the three factories, the ctor binding (HAND lines). Each row carries a `// Naming (N3 S1_NST1)` comment.

## Types read and left (not built)
| type | lines | reason |
|---|---|---|
| NPlayerTargeting::CTargetPoint | 0x004D7A76 (self), owner 0x00805A90 | Ego_r places the ctor in tc_register.obj at proc 439, its trailing header-inline block, so retail 0x004D7A76 is that unit's pick-any copy. Landed 0x00804020 already emits a pick-any copy of the nested name from `engine/NPlayerTargeting.h`'s inline body. The type therefore takes the header-inline ctor route (S2_PGC amendment: a thin row of the tc_register.obj unit), not an in-place move. 0x00805A90's `??R` is a functor in an anonymous namespace with no PDB spelling, which takes `const CTargetPoint&` in `engine/TargetingPlayerSupport.h`. T3_ADD. |
| CLevelLoader::CObject | 0x006C2710 -> 0x006C2170 | The PDB `Load` is a private member of the nested class, so the row must move onto `engine/CLevelLoader.h`. That header's ObjectList is the STLport `std::list<CCountedPointer<CObject> >`, and the row's local list model (erase 0x006C2BA0) is STLport work. T3_ADD. |
| CTCBase::CRegisteredTCInfo | 0x004D2EF0 (self), owner 0x004E6D8A | The type's other owner 0x004E6D8A is the stand-in `CRegisteredTCTable_004e6d8a::Register` over a local `SPair` bound to the STLport `std::pair<CCharString, CTCBase::CRegisteredTCInfo>` ctor (sweep line 0x004D9D2F, N1 STLport). Moving the type would only respell one stand-in as another: the PerCreatureInfo / nf308 case. T3_ADD. |
| CTCUnholyPower::PerCreatureInfo | 0x00798330 -> 0x00793A80 | Coordinator ruling: LEFT beside nf308 for the STLport step (the self stays a stand-in map `operator[]` instance). 0x00793A80 is the PerCreatureInfo copy constructor: its landed self is the stand-in `??0SIcicleRecord_00793a80@@QAE@ABU0@@Z` and its Leaf line names `??0PerCreatureInfo@...`. Round 3's files name this address only in `nest_lines.tsv`; I found no separate identity-swap listing of it there. |

The item 3 screen also left these lines, reported to the coordinator, who passes the vft_coupled ones to N1:
- the CQuestManager::CActiveQuest lines go to the CQuestManager header round (0x004BA740 stays on TWO_HOMES);
- vftable symbol in the rename map: CUIMiniMapMarker 0x00612980, CQuestInfoElementBar 0x00656B1B, and the NThingShot x4 / CModeCarryingWeaponStand / CModeBerserk Alloc rows;
- STLport: CThemeChannel x3 (nf305);
- K05 / K06: CEnvironmentGameTickState 0x006B63C0;
- E1 / N1: 0x0051A3D0's deleting-destructor stand-in;
- header_test_first: 0x00811100 (NEntityEvents_CEventHitBase.h);
- separate kit: CCombatRing / CProng (S1_NST2 candidate).

## Copies and definers
- **Hand definer check** (`orphan_check.py --symbols` on the 8 new selves, N4_TOOLS3 patch 01): 316 candidate objects. No landed object defines a new self. The only users are references from callers that already bind the PDB names:
  - 0x00438AA0 (CScreenMessage ctor);
  - 0x0043A2A0 (CScriptScreenText copy ctor);
  - 0x004EE23F (the MultipleStaticMeshes Alloc);
  - 0x0073B130 (both NCreatureMode Allocs);
  - 0x007BC15A / 0x007BC8FC / 0x007BCA30 (GetCreatureFireAtPos).
  - All 7 are in OWNER_DEFINERS.txt (step 7b links them with the new owners: 0 LNK2005).
- The renamed selves GetText / IsHardCoded: 0 definers or referrers.
- No copy is gained or changed. pk_all EQ 1, NOADDR 9, NEQ 0. No no-home copy. No COMDAT selection change.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| include gate (step 1) | 8 changed paths, 0 includer lines |
| header policy | 8 staged sources, 0 gained warnings, 0 notes; HDR_AS_HEAD 1 row (0x0043F490 keeps its HEAD local models) |
| tables | 3 deletes + 5 adds, misses 0; multi-target 44 -> 44, none new; self_symbols 8 replaced; 2+-address symbols 1027 -> 1027 |
| 3d orphans | 11 symbols leave the tables, 0 still a live self; 337 landed candidate objects; 0 define or reference any |
| 3b residual binders | 0 |
| regrade | 8 / 8 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | EQ 1, NOADDR 9, NEQ 0 gained; debt copies changed 0 |
| no-home copies | 0 gained |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt, 0 selection changes; new-self check 8 selves, 64 candidates, 0 define them |
| 7c | OBJEQ_RENAME PASS 8 / 8 |
| owner link 7b | 8 owner objects + 7 definers: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 11 moves = EXPECTED_MOVES; no address gains a spelling outside it |
| 8b | 3 T3 lines added |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0.
- Orphan census: 11 symbols (8 old selves and the 3 old ctor bindings), 337 candidates, 0 definers or referrers.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44.

## Tracker moves (11)
- **split_fixable -> agree_pdb (6):** 0x00438020, 0x0043F490, 0x004D5E44, 0x0073A290, 0x0073A540, 0x007BEDF0.
- **split_unknown -> split_fixable (2):** 0x004380A0, 0x004381B0. The self now has the PDB spelling. One wrong-class binder is left, 0x0064560D, which binds 0x004380A0 as `?GetText@SScriptLine@@...` (respell_batch predicted no move here; the tracker check in `FINDINGS.tsv` records the difference, and EXPECTED_MOVES is the tracker).
- **split_unknown -> agree_unverified (3):** the ctors 0x007E14C0, 0x008D82B0, 0x008D8620. Their last old-spelling binder is respelt.

## Rate per kind (this kit)
| kind | lines | passed | failed (T3) | LEFT | unopened |
|---|---|---|---|---|---|
| classmove (nest lines) | 7 approved (items 1-5, 7) of 21 | 3 (0x00438020, 0x0043F490, 0x007BEDF0) | 0 | 3 types read and left with T3 (0x004D7A76, 0x006C2710, 0x004D2EF0), plus PerCreatureInfo by ruling | 0 |
| other (a) Alloc, namespaced | 3 approved of 9 | 3 (0x004D5E44, 0x0073A290, 0x0073A540) | 0 | 6 vft_coupled (N1) | 0 |

The remaining nest lines are: 2 CActiveQuest lines for the CQuestManager round, 3 CCombatRing / CProng lines for S1_NST2, and 8 LEFT as screened.

## T3
- **Added (3):** CTargetPoint (unit membership), CLevelLoader::CObject (header port, STLport list), CRegisteredTCInfo (stand-in owner on the STLport pair) (`T3_ADD.tsv`).
- **Fixed:** none. No T3 line names the 8 changed rows.

## S kit
No S kit follows. There is no COMDAT selection change and no GetDef / GetSubDef copy change.

## Landing
This kit is independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_NST1 \
      "land: CScreenMessage and CScriptScreenText move into NPlayerGui, GetCreatureFireAtPos into NThingShot, and three namespaced factories become their static Alloc (PLAN3 kit S1_NST1)" \
      "N3 nesting kit (S1 round 4, item 3), each type moved whole: NPlayerGui::CScreenMessage (0x00438020 / 0x004380A0 / 0x004381B0), NPlayerGui::CScriptScreenText (0x0043F490, U -> V), NThingShot::GetCreatureFireAtPos (0x007BEDF0, on engine/NThingShotHelpers.h; its 3 callers already bound it), and the Ego_r + FableWin static Alloc of NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes (0x004D5E44) and NCreatureMode::CModeScorpionKingExhausted / CModeDragonFireBeam (0x0073A290 / 0x0073A540), whose ctor bindings move to the ctors' nested selves. OBJEQ_RENAME 8/8; 3 table deletes + 5 adds; 11 tracker moves (6 split_fixable -> agree_pdb, 2 split_unknown -> split_fixable, 3 split_unknown -> agree_unverified); 3 T3 lines (CTargetPoint, CLevelLoader::CObject, CRegisteredTCInfo)."
