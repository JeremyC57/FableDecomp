# HP37 landing (2026-12-01): the RHP34-3 Reset unit (0x00905FD0, four OnCreate callers, four strafe ctors)

Hand-back: `pending/2026-12-01_hp37_handback/` (snapshot of unit hp37_u2; HP37 continues). Rulings RHP37-1 / RHP37-2 in BRIEF_NF_BATCH.md.
agree_pdb 32,648 -> 32,650 (0x008BFC40 / 0x008BFCA0 split_unknown -> agree_pdb; 0x00905FD0 6 -> 4, 0x008BFD00 4 -> 2, 0x008BFD60 5 -> 3 narrow).

## Rows (unit 00905fd0, no header change)
0x00905FD0's self -> FableWin `?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z` (one PDB) on the existing
declaration-only opt-in `FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL` (engine/CCountedPointer.h); the OnCreate callers 0x00909BA0 /
0x009064B0 / 0x00908A20 / 0x00908B50 onto the engine CCombatAction / CCountedPointer classes; the four ctor selves 0x008BFC40 / 0x008BFCA0 /
0x008BFD00 / 0x008BFD60 -> `(CThingCreatureBase&, CThingCreatureBase&)` (FableWin + Ego_r). Table: 3 delete + 2 replace; HAND: the AddAction
stand-in rewitnessed to 0x00908C80 (still emitted by four landed rows).

## Coordinator checks
- Layout: HP37's 35 lines reproduced 35 / 35 by the coordinator (plain and forcing modes), and the sizeof pairs read off the raw clang dumps
  by hand: CCountedPointer view (object@0, count@4, 8) v CCombatAction (CreatureAction.Data@0, .Info@4, 8); SCountBlock v CCPPointerInfo
  (12, pointer @8) (RHP37-1). The layout tool itself is under RHP37-2's interim rule (calibration in BRIEF_NF_BATCH).
- New-self census (precheck): each ctor class has one other landed definer (0x008BFC20 / 80 / E0, 0x008BFD40), each the default `()` ctor,
  a different spelling.
- land_all: pre, lander 9 landed / 0 held, multi-target 21 -> 21, HAND rewitness 1 (misses 0), relabel 1, tracker exactly the 2 expected
  moves, pk clean, witness: 28 derived slot adds = HP37's 27 HEAD-debt lines plus one witnessed by the unchanged rewitness row 0x00908C80;
  none applied (other spelling, unchanged by the unit).
- T3: nf295 0x00905FD0 closed into `naming/T3_CLOSED_HP37.tsv`; five lines pulled and restored.
