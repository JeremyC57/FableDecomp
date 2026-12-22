# B_LINK_ROWBUGS_2: three rows of the MinionSleep unit compile the whole unit they come from, and 0x00C174A0 allocates its table as an array

Account B link-first kit (B7), from `naming/link_first/LINK_ROWBUGS.tsv`; the rest of the sheet is B_LINK_ROWBUGS_1 and B_TIMESETEVENT_1. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_LINK_ROWBUGS_2.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at c9a45bb7dd. Gated at 4e6541ddde.

**Problem.** These rows match retail, but their objects carry wrong copies of a neighbour that a link may take.

**Retail targets, read from Fable.exe, not from the sheet.**

| Object changed | Place in retail | Retail | HEAD's copy | Now |
|---|---|---|---|---|
| 0x0092E7E0, 0x0092E810: copy of `??_GCCreatureAction_GetInBed` 0x0092E3E0 | 0x0092E3E9, 0x0092E3F4 `call 0x0099EAE0` and on | 65 bytes, the members' destructors expanded | 30 bytes, one call of ~CCreatureAction_GetInBed | IDENTICAL to 0x0092E3E0 |
| 0x00C174A0: its copy of 0x00C16F00 | 0x00C1718C `call 0x00BFEB22` | MSVCR71 `operator new[]` | operator new | operator new[] |
| 0x00C174A0: the same copy | 0x00C171BA, 0x00C17222 `call 0x00BFEB1C` | MSVCR71 `operator delete[]` | operator delete | operator delete[] |

0x0092E3E0 and 0x00C16F00 are right at HEAD and are not edited.

**0x0092E7E0 and 0x0092E810** compiled a cut-down branch at the head of 0x0092DA20's file. The compiler expands the destructor inside the deleting destructor only when the unit also uses the class by value, as the real unit does. So the branch goes,
and both rows compile the full unit, as 0x0092E3E0 and 0x0092E300 do at HEAD (`OPTION_S.tsv`).
- **Same unit.** Ego_r.pdb (release\ai_state_group_minion_sleep.obj, functions 18, 20, 23, 26, 27) and FableWin.pdb (debug\ai_state_group_minion_sleep.obj, 19, 20, 23, 24, 25) list Update 0x0092DA20, the constructor 0x0092E300, the deleting destructor
  0x0092E3E0, the copy constructor 0x0092E810 and Clone 0x0092E7E0 in one object. None of the five has an EH frame in retail, so there is no unwind funclet to compare.
- 0x0092DA20 also takes FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 (existing opt-in): its `??_GCAnimFilterBase` is now the home's (0x0041CCE4, 29 bytes). Without it the two rows would add two more differing copies.

**Their two tests change, and check a little less.** At HEAD both tests linked the row's object. The row's object is now the whole unit, and it cannot be linked in a test: it calls a large part of the engine (AI state groups, beds, sleep, world,
weapons), which the tests do not define. The tests now compile `engine/CCreatureAction_GetInBed_copy.inl` themselves; no assertion, count or loop changes. They check the source text of the two bodies, no longer the row's object; that object is
proven by its byte match with retail.
- The rows take both bodies from that same file: 0x0092DA20's source, which both rows include, ends with `#include "engine/CCreatureAction_GetInBed_copy.inl"`, and the .inl is the only definition of the copy constructor and of Clone.
- Precedent: the landed test of 0x0092E3E0 (`tests/creature_action_GetInBed_scalar_lifetime.h`) ends with the same include. No other landed test uses `creature_action_GetInBed_lifetime.h`, which stays as it is.

**0x00C174A0** declares the two array operators, as 0x00C16F00's file does. Its function and all its other copies keep their bytes and relocations.

**Copies.** `logs/ALLCOPIES.txt`: 61 copies of landed homes change against HEAD, 58 are IDENTICAL to the home (bytes, relocation names, selection). In all four objects of the unit `??_GCCreatureAction_GetInBed` is IDENTICAL to 0x0092E3E0. The other three are
CThing::GetTC<CTCCreatureModeManager> 0x005CC447 in 0x0092E7E0, 0x0092E810 and 0x0092C520: not referenced there, IDENTICAL to the copy the landed 0x008DEC80 emits (`PK_DEBT.tsv`). 0x0092DA20 emits it at HEAD.

**`LEAFEQ.tsv` lists the three thin rows.** Their objects grow from a cut-down file to the whole unit, so the whole-object comparison of step 7c does not apply; step 7d compares the graded function with HEAD's (0x0092E7E0 34 bytes, 0x0092E810 127, 0x0092C520 64: equal, same relocations).

**0x0092C520 IsInSleepTime becomes a thin row of the same unit.** The unit defines it, and 0x0092C520 had its own file with the same body, so a link had two strong definitions of one function. Both PDBs list it in the object of Update 0x0092DA20:
Ego_r.pdb release\ai_state_group_minion_sleep.obj function 5, FableWin.pdb debug\ai_state_group_minion_sleep.obj function 33. The function stays equal to HEAD's and to retail. Its test is a model that does not call the row; it is unchanged and passes.

No header edit, no home changes its selection.

**EXPECTED_MOVES (0).**

Nothing gets worse.

## Landing

- Queue subject: land: B_LINK_ROWBUGS_2, the GetInBed Clone, copy constructor and IsInSleepTime compile their whole unit, LoadBankFile frees its table with delete[], 5 rows
- Body: 5 rows, no header edit. 0x0092C520 becomes a thin row of 0x0092DA20, which ends its second strong definition. Two tests (0x0092E7E0, 0x0092E810) compile engine/CCreatureAction_GetInBed_copy.inl themselves and no longer link the row object, as the landed test of 0x0092E3E0 does: they check the source text, the object is proven by its byte match.
