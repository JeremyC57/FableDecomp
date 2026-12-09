# agent NFB17 (2026-12-09): PRIORITY nfb17, the NFB16 follow-ups

## Runs (landing order)
| # | run | rows | state | headers | tables |
|---|---|---|---|---|---|
| 1 | longfind2 (D-NFB16-4 part 1) | 6 binders | LANDED by the coordinator (HEAD 8979848176) | none (existing find opt-ins) | 4 delete + 4 add |
| 2 | setdtor (F-NFB16-1) | 1: 0x004AC8A0 -> ~set<long> (FableWin, one PDB set) | ready | none | none; relabel 1 |
| 3 | sndsys (F-NFB16-8, R-NFB17-1 accepted) | 13: 0x00C13470 + 3 funclets UAE -> QAE; 0x00C09810 -> genuine ??_G; 0x00C11D00 + 6 funclets (model only); 0x00C09380 binder port | LANDED by the coordinator (pk FAIL on the renamed __ehhandler$ stub accepted as R524-1) | libpk/CSoundEventManager.h: FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR (add-only, ppid 45 same) | 1 delete + 1 add; SELF_SYMBOLS 3; relabel 1 |
| 4 | less (F-NFB16-3) | 1: 0x00AD9120 binder port | LANDED by the coordinator: the delete only (the `add` pair was already in reloc_bindings, witness 0x00514230, so the lander refused the duplicate) | none (existing FABLE_RETAIL_STLP_SET) | 1 delete + 1 add |

sndsys and less are landed. setdtor is the only run still to land (see the stack test below).

## Count
- Landed: longfind2 6, sndsys 13, less 1 (20 rows). Ready: setdtor 1.
- Held: 0x00519F50 (HELD.tsv).
- Not done: DEBT D-NFB17-1 (the remaining 15 longfind lines) and D-NFB17-2 (F-NFB16-5, CCrimeSet).

## Expected tracker moves (runs/EXPECTED_MOVES_ALL.tsv)
- longfind2: 00566f50 split_unknown -> agree_std.
- setdtor: 004ac8a0 standin -> agree_pdb; 00519f50 standin -> agree_unverified.
- sndsys: 00c09810 agree_unverified -> agree_std.
- less: none.

## Every reloc_bindings line deleted or respelt
- longfind2 (landed): the 4 non-template `?find@?$_Rb_tree@...` lines at 008014f0 / 00566f50 / 00701fc0 / 007f9830.
- sndsys:
  - delete `??1CSoundEventManager@@UAE@XZ 00c13470 00c09380`;
  - add `??1CSoundEventManager@@QAE@XZ 00c13470 00c09380`.
- less:
  - delete `?insert_unique@?$_Rb_tree@JJU?$_Identity@J@std@@V?$less@J@2@V?$allocator@J@2@@std@@QAE?AV?$pair@U?$_Rb_tree_iterator@J@std@@_N@2@ABJ@Z 00512da0 00ad9120`;
  - (the proposed add of the U?$less / U?$pair spelling at 00512da0 was dropped at landing: that (symbol, target) pair already existed, witness 0x00514230).
- setdtor: none.

## Rulings
- R-NFB17-1 was accepted and built as sndsys.
- No new ruling is needed.
- FLAGS F-NFB17-1 (0x00C10B30 is CSoundEventManager's vtable slot 0, so its self `?Add@CEditControlCentre_00c10b30@@QAEXPAX@Z` is wrong) is queued as PRIORITY nfb20.

## Process note
lcrest needs `OWNCLAIM="PRIORITY nfb17"`, otherwise every row is held on this agent's own claim. land_check pre stops at the claim stage until the coordinator closes claim NFB17.

Lesson (coordinator, 2026-12-09): before hand-back, grep each TABLE_CHANGES `add` (symbol, target) against rebuild/oracles/reloc_bindings.tsv and drop any pair that is already there. setdtor has no add lines.

## Stack test (runs/setdtor/evidence/STACK_less.txt)
The landed less object (0x00AD9120) emits a pick-any ~set<long>. With setdtor applied, it is EQ at 0x004AC8A0 and there is no NEQ, so setdtor lands cleanly on top of less.
