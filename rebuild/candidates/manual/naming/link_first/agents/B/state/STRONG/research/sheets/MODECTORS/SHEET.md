# MODECTORS: constructors defined twice (OPEN_1 findings 13 and 14)
Problem: 00743600 and 008ac4d0 (implicit destructors) each hold a strong second body of their class constructor, only to make the compiler emit the destructor. 008ac4d0's is wrong (no target, empty filter name).

## Names
- 00742da0 ??0CModeGuildmasterPowerUpShield@NCreatureMode@@QAE@AAVCThing@@@Z: Ego_r 007560e0, FableWin 024beaf0. 00743600 ??1: FableWin 024bec50. Both tc_creature_mode_manager.obj.
- 008ac3f0 ??0CModeScreamerSuperAttack@NCreatureMode@@QAE@AAVCThing@@ABV2@@Z: Ego_r 008ea130, FableWin 02aabf30. 008ac4d0 ??1: FableWin 02aac090. Both game_script_interface_actions.obj.

## Rows to edit
- 00742da0 owner: takes 00743600's text on the shared header (its local STLport, stand base and CRC models go). 00743600 thin.
- 008ac3f0 owner: one define added (..._IMPLICIT_DTOR). 008ac4d0 thin.
- 008ac4b0 is already thin on 008ac3f0: regrade only.
- No table line changes; tests of the two thin rows follow the kit's usual form.

## Settled: do not decide again
- Callers 007435b0 and 008a08a0 bind the right names: nothing to edit.
- All four edited rows are claimed by B for B_ANIMFILTER_2 / _3, which only add FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 to them. The drafts carry that define.

## Conflict and recommendation
- Kit folders p9_b7/k41x (00743600 008ac3f0 008ac4d0) and k42x (00742da0) both hold copies. Build this group inside B_ANIMFILTER_2 and take 00742da0 out of B_ANIMFILTER_3; do not build it twice.

## Follow-up (needs a grant from account A, see BUILD_NOTES on thin deleting-destructor rows)
- 007435e0 (`scalar deleting destructor') has a made-up __fastcall self and calls 00743600 by a made-up name. As a thin row of 00742da0 it becomes ??_GCModeGuildmasterPowerUpShield@NCreatureMode@@UAEPAXI@Z. Same form as the landed 008ac4b0.

## Read or inferred
- Read: all six sources, headers, xrefs, PDB names. 00743600's own comment says its constructor copy was graded at the retail 151 bytes.
- Inferred: that 008ac3f0 keeps its bytes with the implicit destructor (class layout and vtable slots are the same).
- Fallback for 008ac3f0: keep HEAD and move the constructor into the header as an inline opt-in; then both rows emit one pick-any copy (rule 3).

STATUS: READY TO TRY (compile 00742da0 and 008ac3f0, compare the ??1 copies with 00743600 and 008ac4d0)
