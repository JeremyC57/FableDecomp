# runs/uSB (agent BEH29, 2026-12-06): 0x00833010 SetNewBrain ported, 0x004C7AA0 respelt to CThing::GetWorld, 0x004C7A00's last made-up binders -- READY

Worktree HEAD 712c26e952; independent of uWF / uDD / uUE (any order). BEH29 brief scope 2.

| address | role | old self | new self | grade |
|---|---|---|---|---|
| 0x00833010 | full port | `?SetNewBrain@CThingAICreature@@QAEXV?$CDefPointer@$$CBVCBrainDef@@@@@Z` | same | RELOCATION_MATCH PASS, strict headers + strict leaf |
| 0x004C7AA0 | self respell + port | `?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ` (made up, catalog `_global`) | `?GetWorld@CThing@@IAEAAVCWorld@@XZ` (Ego_r 0x004C9640 + FableWin) | RELOCATION_MATCH PASS, strict |
| 0x0083C800 | R522-7 in-place callee rebind | `?TriggerPlayerResetWhenLeaves@CThingSwitch@@IAEXXZ` | same | RELOCATION_MATCH PASS, non-strict (= HEAD) |
| 0x0083CA90 | R522-7 in-place callee rebind | `?SwitchTriggerPlayerOnlyOnceInArea@CThingSwitch@@IAEXXZ` | same | RELOCATION_MATCH PASS, non-strict (= HEAD) |

- 0x00833010: the local model (stand-in CThing / CThingAICreature / CTCIdleScheduler / CAIBrain, a tuned free GetThingManager() helper) replaced by
  engine/CThingAICreature.h (PBrain +0x1A8 under the existing `_DEBUGRENDER`, SetNewBrain under `_SETNEWBRAIN`), CThing.h (`GetTC<CTCIdleScheduler>`
  under `GETTC_EXPANDED`, the member `GetThingManager()` under `GETTHINGMANAGER`), CAIBrain.h (`CAIBRAIN_CTOR_PASS23`), CTCIdleScheduler.h. It now binds
  `?Clear@CTCIdleScheduler@@QAEXXZ` 0x008018B0, `?GetPlayerManager@CThing@@IAEAAVCPlayerManager@@XZ` 0x004C7A00, `?GetWorld@CThing@@IAEAAVCWorld@@XZ`
  0x004C7AA0, `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ` 0x004C7A70 (all Ego_r + FableWin). Matched on the first compile (the member
  GetThingManager() keeps retail's `mov ebx,[0x013B8A1C]` ahead of the getters, as the old helper did). BEH28 NAME_FIXES 1-2 done.
- 0x004C7AA0 callers (callsites.py: 19 landed): 0x00833010 (this run), 0x00661ED0 and 0x00834760 (made-up spellings, table lines, HELD), and 16 rows
  that already bind `?GetWorld@CThing@@IAEAAVCWorld@@XZ` (the witness 0x00663C40's spelling; source scan of each file): 8 through the shared CThing
  family headers with no local GetWorld declaration, 8 through a row-local `class CThing` declaring `protected: CWorld& GetWorld();`. No table line has a uSB row other than 0x00833010 / 0x0083C800 as witness.
- 0x004C7AA0: the twin 0x004C7AB0 PeekWorld's recipe (`GetPCurrentThingManager()->GetWorld()`, CThingManager.h `_GETWORLD`). relabel.tsv: `_global
  GetWorld` -> `CThing GetWorld`. New run test `tests/004c7aa0_test.cpp` prints the registered PassPattern `OK_0x004c7aa0`.
- 0x0083C800 / 0x0083CA90: twin local models that call 0x004C7A00 as the made-up `?GetPlayerManager@CThing@@QAEPAVCPlayerManager@@XZ` (one table line,
  witness 0x0083C800; callsites.py on 0x004C7A00 and a source scan of its 11 callers: these two are the only emitters left). Rebound in place in the
  NF442 form each row already carries for PeekPlayerManager: the bodiless declaration moves to the protected section as `CPlayerManager&
  GetPlayerManager();` (the row's `friend class CThingSwitch` gives access) and the one call reads `.` for `->`. `diff orig/ rows/`: that declaration,
  the call, and a four-line comment; no layout, member, base or virtual change (R522-7). Graded non-strict as HEAD grades them (strict headers would
  ask for a full CThingSwitch.h port, HELD.tsv).

Logs: `logs/vland_s2.log` (strict: 0x00833010, 0x004C7AA0), `logs/vland_ns2.log` (0x0083C800, 0x0083CA90). Checks: relocation symbols
(`logs/relocs.txt`): every symbol a PDB name bound to its target's landed leaf, or HEAD's (operator new, PCurrentThingManager, the landed GetPlayer
pair, LowerBound); `?GetWorld@CThing@@IAEAAVCWorld@@XZ` reads as 0x004C7AA0's self only through this run. pk_all (`PK_post.tsv`): 0 NEQ x4. vtgate2:
GATE2 OK x4. No header change. land_check pre (no-claim copy, `logs/land_check_pre_noclaim.log`): PASS with T3PORT skipping the two T3 lines this run
ports (`T3_PORTED.tsv`: nf296 line 355, nf314 line 1257); the coordinator's land_check holds on them until they are closed or skipped.

Tables (TABLE_CHANGES.tsv): five deletes -- the four made-up 0x00833010 binder lines (`?GetDisplayEngine@CThingAICreature@@...` -> 0x004C7A70,
`?GetPlayerManager@CThingAICreature@@...` -> 0x004C7A00, `?OnNewBrain_008018b0@CTCIdleScheduler@@QAEXXZ` -> 0x008018B0, `?PeekWorld@CThingAICreature@@...`
-> 0x004C7AA0) and `?GetPlayerManager@CThing@@QAEPAVCPlayerManager@@XZ` -> 0x004C7A00 (witness 0x0083C800). The CAIBrain ctor and CCountedPointer Reset
lines stay (still emitted). No derived add: every new pair already has a line (Clear 0x004E1537, GetPlayerManager 0x0083BE90, GetWorld 0x00663C40,
PeekComponent 0x00728000).
EXPECTED_MOVES (trksim2 at HEAD, after relabel and TABLE_CHANGES): 0x004C7A00 and 0x008018B0 split_fixable -> agree_pdb. 0x004C7AA0 stays split_fixable
on the made-up binders of 0x00661ED0 (`?CThingCreatureBase_GetCombatBase@@YIPAXPAVCThingCreatureBase@@@Z`) and 0x00834760
(`?GetCamera@CThingCreatureBase@@QBEPAVCCamera@@XZ`); 0x004C7A70 stays split on 0x00849700 / 0x00849380 (HELD.tsv). Measured the same with uWF + uDD
applied first (cumulative run).
