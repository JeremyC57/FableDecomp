# DEF2: getdatapackage run + b2 (2026-12-06, Account A)

- **getdatapackage:** 0x009F17A0 made-up `CopyToBuffer` -> `?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z` (both PDB name sets;
  the table and 23 landed callers already bind it), strict LEAF_MISMATCH -> MATCH PASS. Header: engine/CGameEventDataPackage.h, new add-only
  opt-in `_FRIEND_CGAMEEVENT` (a friend declaration; outside DEF2's listed set, accepted: no other agent edits it); 25 landed includers PASS
  (MATCH 1, RELOCATION_MATCH 24). land_check: pre OK; land 1 / 0 held, multi-target 22 -> 22; tracker exactly the 1 expected move
  (split_fixable -> agree_pdb), agree_pdb 33,373; pk 0 NEQ; rename OK; witness 0 missing.
- **b2 (`../2026-12-06_landing_def2_b2`):** 0x00629A50 CWorld::EASpiritAttack, RELOCATION_MATCH strict, test passing. Its ctor call binds
  `??0CCreatureAction_SpiritAttack@@QAE@AAVCThingCreatureBase@@@Z` 0x008546C0, the self of BEH4's landed ctorref run (new binding; no address
  gains a second spelling); every other external is a PDB spelling already bound or a landed self.

## Held, with the coordinator's rulings on DEF2's questions
1. **RN-DEF2-1, run previousselected (0x00621C80 / 0x00621720) held.** It binds `?GPreviousSelected@CList@NUISystem@@2V...` (public), which is
   in no PDB name set. Ego_d gives the protected static `@@1V...` and FableWin the public fastcall accessor `GetPreviousSelected`; engine/
   NUISystem_CList.h models both under `FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT`. Redo through that form. The round-six deletecomponents row
   0x0059C8AE (landed by this coordinator) emits the same non-PDB 2V spelling; it and every other emitter at 0x013B8A98 are queued as
   `PRIORITY def7` (NAME_FIXES_QUEUE.tsv), superseding the `PRIORITY def6` line.
2. **RN-DEF2-2:** the `.drectve` `/alternatename:` line VC7.1 writes for the declaration-only `__destroy_aux<CCategory*>` is accepted (the landed
   0x00770AC0 carries the same kind of line); it applies when previousselected returns.
3. **RN-DEF2-3, run showwarning (0x0059DABB) held, with b1 (0x0062B3F0, BEST AFTER it).** pk_all reads a leaf-referenced NEQ copy of LowerBound
   0x0040F020; RN-W2B-1 holds such a row even when HEAD's object has the same copy. The unblock is a form whose LowerBound copy reads EQ
   (DEF2: moving the `#pragma optimize` lines after the includes instead adds a NEQ HasTC copy).
