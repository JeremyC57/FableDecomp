# Agent BEH59 (2026-12-07): the 30 remaining tier-1 rows (worktree wt_BEH59)
Tools: BEH58's tools/ copied and repointed (agentBEH59 / wt_BEH59 / --claim BEH59; combo.sh's oracle glob and r1wrap's tag fixed). New: ngrade.sh (new-row batch:
payload + rows.tsv + oracle from spec.tsv, strict vland, cl watchdog), slots.py (a retail vftable's slots with tracker status / self). Shared vtgate2 / vtnortti / symeq
from $S/w23/tools, unpatched. No git (stock land_check ran without the shim on PATH). Every grade / compile / pk / vtgate / land_check waited on
$S/LANDING_IN_PROGRESS (one DEF50 landing happened mid-run; the worktree stays at its HEAD, land_check reads the repo HEAD: stale stage passed).
Header set: the CAIStateGroup headers (BEH lane); none of them is in BRIEF_DEF50's set (DEF50: DEF49's set + CSubDefClassBase + NUISystem CActionParam*).

## Running count (of 30)
| state | n | rows |
|---|---:|---|
| landed-ready | 10 | nS4: 009029a2 HoverAttackUnlessTargetIsFleeing (after rS4); nS1: 009025c7 GameMaster, 00901dc5 SkillPractice, 00902777 MazeTutorialBattleTeleport (after rS1); nS2: 00901e45 AvoidRegionExit, 009027bf MazeTutorialBattleUseShield (after rS2); nS3: 0090272f MazeShieldedChase, 009033a4 CreatureAdvanceInCover, 009033e4 CreatureTakeCover, 009034b5 CreatureFindCover (after rS3; RULINGS_NEEDED 1 for the three Cover rows) |
| held (reason) | 1 | 00900d9e MinionLeaveRegion: its slot-12 row 0x0091E4B0's port onto the VIRTUAL_MODEL keeps a one-register DIFF (HELD.tsv) |
| not attempted | 19 | the rest of tier1_left.tsv |

## Landing order
1. rS1 (land_scripted; T3_SETASIDE.tsv: nf423 / nf293 pulled for pre / land and restored unchanged), then nS1 (batch form). Every n-run (nS1-nS4) needs its rows' manifest lines added first (landed-pool format; GOTCHAS beh39).
2. rS2 (land_scripted), then nS2 (batch form). Independent of 1.
3. rS3 (land_scripted), then nS3 (batch form; its header overlay engine/CAIStateGroup_CreatureUseCoverBase.h). Independent of 1 and 2.
4. rS4 (land_scripted; T3_PULL.tsv retires nf319; T3_SETASIDE.tsv sets nf322 and nF325 aside and restores them), then nS4 (batch form). Independent of 1-3.
nS1 and nS3 both carry MazeBase-derived derived slot lines (OnReplace / OnActivate of MazeBase): identical lines, apply once.
EXPECTED_MOVES_ALL.tsv: 7 moves over rS1 / rS2 / rS3 / rS4 (the n runs move nothing).

## Findings
- A row-local struct that derives the FLAT engine/CAIStateGroupBase.h (explicit `__vftable` member) cannot take a `virtual` respell: the compiler adds a second vptr
  and every member shifts (0x0094C850 DIFFER). Switch the row to the polymorphic retail branch (FABLE_RETAIL_CAISTATEGROUPBASE + _MEMBERS) first.
- Landed ctor row 0x0090082B (Teleport) binds its base call as ??0CAIStateGroupBehaviourBase@@QAE@XZ, which the table binds to 0x009009A7, while retail calls 0x00900720
  (NAME_FIXES open line).
- Slot rows modelled as a stand-in class on the FLAT header (row-local base + flat layout, multiple inheritance) port cleanly onto the class header's existing
  VIRTUAL_MODEL over the polymorphic retail base: keep the stand-in's getters as a row-local forceinline view derived from the real class (no symbol), and call them
  through `((View*)this)->`. AvoidRegionExit, UseShield and UseCoverBase came out instruction- and relocation-identical to HEAD (fdiff 0). MinionLeaveRegion did not.
- vland's pragma ladder leaves the LAST attempt's object (optimize off) in lvw when every attempt DIFFERs: compile the /O2 object yourself before reading a diff.
- A row whose base's VIRTUAL_MODEL models members as raw bytes gets a trivial implicit base ctor that inlines (RELOC_CONFLICT to ??0CAIStateGroupBase): Maze rows need
  FABLE_RETAIL_MAZE_TUTORIAL_PASS29 (typed CIntelligentPointer), Cover rows the new UseCoverBase CTOR_DECL.
- Maze ctor rows (0x0090082B, 0x0090088F, 0x009007C7 ...) bind their MazeBase base call as ??0CAIStateGroupBehaviourBase@@QAE@XZ, which the table binds to 0x009009A7, not 0x00900720.

## Combined check (runs/ALL_sim_logs: all 8 runs in landing order)
18 / 18 RELOCATION_MATCH; moves = exactly EXPECTED_MOVES_ALL.tsv's 8; control 11 / 11 reproduced; one missing pair, ??_7CIntelligentPointerThing@@6B@ (0x0094C850's
row-local stand-in table, the same relocation at HEAD, a made-up spelling: not proposed).

## Not attempted (19): blocker map for the next agent
- MinionKidGroupTag 0x00901FFD: slots 5 0x00934100 (`_Methods` QAEH -> PDB ?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ, int -> bool, const) and 11 0x00934920
  (QAE -> UAE). Likely the rS2 VIRTUAL_MODEL recipe.
- MinionReactToNoise 0x00900B01: slot 1 0x0091CC90 (`_Methods` Initialise() with no parameters -> the PDB 5-parameter UAE Initialise) and slot 11 0x0091CDC0.
- BirdFlyToFood 0x008FF88E (no header; slot 1 0x008FD860 `_Retail` QAE ...JJ -> UAE ...JW4EScriptAIPriority), CreatureGoUnderground 0x00900FFA (no header; slot 11 0x00920710
  free function -> ?IsRunnable@CAIStateGroup_CreatureGoUnderground@@MAE_NXZ).
- PerformAction 0x00902021: slot 11 0x009352B0 is `jmp 0x00935160` (C stub); the Alloc's base ctor 0x008FE95B has a made-up non-template self (PDB
  ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ); engine/CAIStateGroup_PerformAction.h is flat-only. 0x00935160 is likely
  ?CanFire@?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE_NXZ (one inference). A unit: ctor respell + its callers, IsRunnable port, header VIRTUAL_MODEL.
- MeleeCombatNearby2 0x0090236E: slot 15 0x0093D720 UAE -> MAE needs engine/CAIStateGroup_MeleeCombatNearbyBase.h's two branches changed (public -> protected), which
  changes the landed Alloc 0x00902392's table: respell it in the same run; slot 8 0x008FF9A0 (`_Methods` -> FableWin-only GetStateGroupType MBE) needs the base's class model (T3 nf319 / nf322 / nF325).
- WorkAtSchool 0x00902466 / TellStory 0x0090248A: slot 3 0x009429C0 long -> bool (regrade first) and engine/CAIStateGroup_WorkAtSchool.h is flat (`_base_0x04`): a VIRTUAL_MODEL opt-in.
- Base-model rows (BEH58 carried): 0x00902180, 0x00902D95 (+ slot 5 0x00939060), 0x00902C83, 0x009032BC. MinionLeaveRegion 0x00900D9E: HELD.tsv.
- Class units: 0x0073A2E0, 0x00742710, 0x00744250, 0x00744160 (BEH58 HELD.tsv). Rest: 0x00EE9450 (R57-2), 0x00CD4A60, 0x009D8690 (R56-4).
