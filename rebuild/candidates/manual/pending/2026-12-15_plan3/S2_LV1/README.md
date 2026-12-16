# Plan 3 kit S2_LV1: ten RTTI-placed virtual members take their PDB selves, two callee splits close, and the third CastAssassinRush constructor moves onto the shared counted pointer

Staged and gated; nothing landed. N2 round 15, the first kit of the route-first order: kind `letters_virtual` of the cheap pool
(`triage/s2_open_cheap.tsv`, 28 lines across S2_08..S2_46), plus work item 1 (0x008CEF50). Built with `naming_batch/respell_batch.py`
(prep, hand edits, `build --hand HAND`), gated by the shared kit gate (stub `land_check.sh`).
- 11 landed rows change, all at or above 0x00840000. No header, test, catalog or label change.
- `reloc_bindings.tsv`: 4 deletes, 12 adds (TABLE_CHANGES.tsv). `self_symbols.tsv`: 10 replaced (in place).
- No excl10 address, no K04-K07 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address. No other pending kit's FILES.tsv names these rows.
  No staged file has `__asm` text.
- Gated on origin/FullDecomp 110a0fe10b (`logs/GATED_AT.txt`). The run ends with `KIT_S2_LV1_GATES_PASS` (`logs/land_check.log`).

## The changes (each self is in Ego_r + FableWin unless marked)
| row | was | now | how |
|---|---|---|---|
| 0x008D03A0 CGameScriptThing::SetToKillOnLevelUnload | `QAEXJ` on a vptr-less pad | `?SetToKillOnLevelUnload@CGameScriptThing@@UAEX_N@Z` | vptr takes 4 pad bytes (m_thing stays +0x0C); the flag goes through as `bool`, so the callee binding moves `?SetToKillOnLevelUnload@CThing_Retail@@QAEXJ@Z` -> `...QAEX_N@Z` (the 0x004C9C40 self is `?SetToKillOnLevelUnload@CThing@@QAEX_N@Z`; only the stand-in class token stays wrong: T3 nf291) |
| 0x00902233 CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Initialise | `...JJABVCCharString@@@Z` | `...JW4EScriptAIPriority@@ABVCCharString@@@Z` | MS forward enum; the base call binds the 0x008FCEC0 self (was the non-virtual `QAE...JJ` stand-in) |
| 0x00957940 CAIStateGroupBehaviourBase::Initialise | `...JJ...` | `...JW4EScriptAIPriority@@...` | same; the base call was `UAE...JJ` |
| 0x00966A90 CAIStateGroup_TavernServer::InitCreaturePosition | `QAEJXZ` | `?InitCreaturePosition@CAIStateGroup_TavernServer@@MAE_NXZ` | protected virtual bool; `return IsRunnable() && (creature = PBrain->Creature, ...)` keeps the named local and the int-typed `&&` exits (`mov eax,1` / `xor eax,eax`), the form the landed sibling 0x009681A0 uses |
| 0x009F4E70 CInputManager::SetExclusiveMode | `QAE_NJ` | `?SetExclusiveMode@CInputManager@@UAE_N_N@Z` | virtual, `bool` parameter; the device slots take `bool` as their PDB members (`?SetExclusiveMode@CMouseDX / CKeyboardDX / CJoystick@@UAE_N_N@Z`) |
| 0x00A18EA0 CNavigatorFlyer::MoveToPos | `QAEXJJJJJJJJJJJ` | `?MoveToPos@CNavigatorFlyer@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MAAV3@_N22222M@Z` | slot 3; forwards to slot 4 MoveToPosProximity (engine/CNavigatorBase.h order) |
| 0x00A1FB00 / 0x00A1FB50 / 0x00A1FBA0 CNavigatorAStar::MoveToPos / MoveToPosProximity / MoveToNavLineOfSightProximity | eleven / twelve `long` slots, non-virtual | their PDB virtuals (`UAE?AW4ENavigatorReturn@@ABVC3DVector@@0M[M]AAV3@_N22222M@Z`) | the callee 0x00A1E5C0 binds its self `?CalculateAndMoveToPosProximity@CNavigatorAStar@@AAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N222222M@Z` (was the stand-in `?MoveTowardGoal@CNavigatorAStar@@QAEXJJJJJJJJJJJJJ@Z`, its only binders) |
| 0x00A472F0 CNavigatorBase::GetNextNeighbour | `QAEPAVCANavQuadTreeNode@@PBV2@0...` on a local class over the flat layout | `?GetNextNeighbour@CNavigatorBase@@UAEPBVCANavQuadTreeNode@@ABV2@PBV2@ABVC2DVector@@@Z` | the row now uses engine/CNavigatorBase.h's polymorphic FABLE_RETAIL_CNAVIGATORBASE branch, which declares slot 16 (a local `virtual` over the vptr-less flat layout moved NavigationManager to +0x20: probed, DIFFER) |
| 0x008CEF50 CCreatureAction_CastAssassinRush copy constructor (work item 1) | local `CCountedPointer_CCreatureActionBase` stand-in | engine/CCountedPointer.h's `CCountedPointer<CCreatureActionBase>`, as its siblings 0x008CE040 / 0x008CE100 (S2_08) | self unchanged; LEAFEQ 153 B with the map line for the stand-in's pick-any copy constructor. Its behaviour test keeps its own standalone model (unchanged) |

Every row's `// Leaf:` line is now its full PDB self, with a `Name fix (PLAN3 S2_LV1)` note. Bytes and relocations are unchanged.

## Copies
- 0x008CEF50 now emits `??1?$CCountedPointer@VCCreatureActionBase@@@@QAE@XZ` (pk_all EQ to its home 0x0048C5C0) and the unreached no-home copy
  constructor `??0?$CCountedPointer@VCCreatureActionBase@@@@QAE@ABV0@@Z` (listed, as in S2_08). It no longer emits the stand-in
  `??0CCountedPointer_CCreatureActionBase@@QAE@ABU0@@Z` (no address).
- No other row gains a COMDAT. No non-identical copy is gained. No GetDef / GetSubDef copy changes.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 11 staged sources, 0 gained warnings; 1 note (0x008D03A0: a declaration added to the existing local CGameScriptThing model) |
| tables | 4 deletes + 12 adds, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1027, kit 1027 |
| 3d (orphan census) | 14 symbols lose their last address (the 10 old selves, the two base `Initialise` stand-ins, `MoveTowardGoal`, the `CThing_Retail` `QAEXJ` binding); 14,366 candidate objects; 0 define or reference any of them |
| 3b (residual binders) | 0; RESIDUAL_OK carries the text-grep answers (two by hand for `CAIStateGroupBase::Initialise`: the 2 rows with no census entry, 0x0094D780 / 0x0097BB30, compiled at HEAD and bind only the enum spelling) |
| regrade | 11 / 11 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | EQ 4, NOADDR 23, 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 stopping, 1 listed (unreached), 0 booked |
| vtgate2 | 2 objects with a vftable, 2 OK (verdicts unchanged) |
| 6b | 11 row objects, 0 clashes, 0 HEAD debt; new-self check: 10 new selves, 824 candidate objects read, 0 define them |
| rename equality | OBJEQ_RENAME PASS 0x008D03A0, 0x00902233, 0x00957940, 0x00966A90, 0x009F4E70, 0x00A472F0; LEAFEQ PASS 0x008CEF50 (153 B), 0x00A18EA0 (70 B), 0x00A1FB00 (72 B), 0x00A1FB50 (70 B), 0x00A1FBA0 (70 B) |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 12 moves = EXPECTED_MOVES; 0 addresses gain a spelling outside it |
| 8b | 10 T3 lines added |

**Tracker moves (12):** 0x008D03A0, 0x00902233, 0x00957940, 0x00966A90, 0x009F4E70, 0x00A18EA0, 0x00A1FB00, 0x00A1FB50, 0x00A1FBA0,
0x00A472F0 rtti_identified -> agree_pdb; 0x008FCEC0 and 0x00A1E5C0 split_fixable -> agree_pdb. 0x004C9C40 stays split_fixable (2 spellings
before and after). 0x008CEF50: no move (its self was already right).

**Per kind (letters_virtual, 28 lines):** passed 10, failed 0, unopened 18. The 18: 3 prior round (0x0095E870, 0x00A1BFC0, 0x00B6D6A0:
measured DIFFER in rounds 11-12; the triage did not subtract them; T3_ADD now), 7 Clone header ports read and not built (T3_ADD), 2 STLport
(0x00A1D5D0, 0x00BEC8B0, for N1), 6 with prior findings or T3 lines (0x00A39C80, 0x00B28B60, 0x00BA8070, 0x00BDC130, 0x00BF3840,
0x009CC9F0). Each is in LEFT.tsv with its reason. Work item 1 (0x008CEF50): passed, 0 moves.

Multi-target before/after: 0x008FCEC0 3 -> 1 spelling, 0x00A1E5C0 2 -> 1, 0x004C9C40 2 -> 2 (the stand-in binding's letters change),
each respelt self 2 -> 1. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 1 listed (0x008CEF50's `??0?$CCountedPointer@VCCreatureActionBase@@@@QAE@ABV0@@Z`, unreached), 0 booked.
- Orphan census: 14 symbols, 14,366 candidate objects, 0 definers or referrers. Every old self has a census line (all 10 are in the 14).

## T3
- Fixes nf476 (0x008FCEC0): both remaining stand-in binders are respelt; strike after landing.
- Fixes nf303 (0x00A1E5C0): every `MoveTowardGoal` stand-in binder is respelt; strike after landing.
- Narrows nf291 (0x004C9C40): the parameter is now `bool`; only the local class CThing_Retail (the CThing port) is left. Reword to that.
- Adds 10 (T3_ADD.tsv): the 7 Clone header ports, and the three prior-round DIFFER rows 0x0095E870 / 0x00A1BFC0 / 0x00B6D6A0.

No S kit follows: no COMDAT selection changes and no GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_LV1 \
      "land: ten RTTI-placed virtual members take their PDB selves, two callee splits close, and the third CastAssassinRush constructor moves onto the shared counted pointer (PLAN3 kit S2_LV1)" \
      "PLAN3 N2 S2_LV1: objeq_rename 6 + LEAFEQ 5, 0 LNK2005, 12 tracker moves, 4 table deletes + 12 adds; no header; 10 T3 adds; strikes nf476 / nf303, rewords nf291."
