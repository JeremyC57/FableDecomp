# Agent BEH40 (2026-12-07): behaviour lane after BEH39 (worktree wt_BEH40)

Tools: BEH39's tools/ copied and repointed (agentBEH40 / wt_BEH40 / claim tag BEH40); new tools/cl1.sh (clang -fsyntax-only with the vc71 system
headers; it drops clang's "cannot be defined in any other translation unit" error, which every anonymous-namespace for_each caller raises and cl
accepts, as the landed 0x00857D10 already did) and tools/calleestat.py (each undefined symbol of an object -> binding target -> tracker status).
git: none run (naming_status under the `nogit` shim; lcnc.sh drops it for land_check's read-only `git show`). Every grade / land_check waited on
$S/LANDING_IN_PROGRESS (never present). No background job left. Headers edited outside the BEH set: engine/CCombatActionBase.h (add-only) and two
NEW headers (engine/CCombatActionBase_STLHelpers.h, engine/CCreatureAction_SummonerSummonInto.h); none is in BRIEF_DEF33.md's set (NUISystem,
CCountedPointer.h, CTCHeroExperience.h, CTCInGameMenu.h, *Def*.h). CAIStateGroup_SummonerSummon.h is BEH's.

## Landing order (disjoint rows and headers; each run stands on HEAD alone; any order works; each runs/<run>/HEADERS/ is authoritative)
1. **runs/uFE** (ACCEPT x8, READY; land_check pre no-claim PASS) -- scope 1: the strike-event for_each family on the new shared header
   engine/CCombatActionBase_STLHelpers.h (landing beh39 ruling 3): 0x0085A960 self port + respell to the FableWin 0x0282EE40 spelling; its six
   binders 0x00856F80 / 0x00856F00 / 0x00856FE0 / 0x00857070 / 0x008570D0 / 0x00857150 ported off the made-up iterator forms; 0x00857D10's uWT
   row-local models moved onto the header. Add-only CCombatActionBase.h `FABLE_RETAIL_COMBAT_STRIKE_EVENT_ISACTIVE`. TABLE_CHANGES: 2 deletes.
   EXPECTED_MOVES: 0x0085A960 split_unknown -> agree_pdb.
2. **runs/uSS** (ACCEPT x2, READY; land_check pre no-claim PASS with T3PORT for the three T3 lines naming 0x0096E610's body port) -- scope 2:
   ctor 0x008CBCF0 port + respell to the PDB references (new engine/CCreatureAction_SummonerSummonInto.h), 0x0096E610 Update port + respell off
   the made-up `_Methods` wrapper (add-only CAIStateGroup_SummonerSummon.h `_UPDATE`). TABLE_CHANGES: 1 replace, 1 delete (one of the six made-up
   0x0097DA40 forms). EXPECTED_MOVES: 0x008CBCF0 agree_unverified -> agree_pdb, 0x0096E610 rtti_identified -> agree_pdb.
No HAND_TABLE_CHANGES (every TABLE_CHANGES line is witnessed by a row of its own run). No derived `??_E` slot line. No DESCRIPTIVE_NAMES (every
emitted name a PDB spelling; one-PDB: the for_each `_List_const_iterator` spelling is FableWin only, Ego_r has the `_For_each` form). No R522-7
in-place rename. No new pool row (no batches/pN this session).
Base check (read-only cmp with /home/user/FableDecomp at hand-back): every orig/ file, CCombatActionBase.h, CAIStateGroup_SummonerSummon.h and
reloc_bindings.tsv equal main; the two new headers are absent in main.

## Gates (both runs)
Strict headers + strict leaf, all 10 rows PASS first attempt; relocation-symbol check (logs/relocs.txt); pk_all NEQ=0 on all 10; vtgate2 GATE2 OK
10/10 (uSS's ctor emits the full 81-slot ??_7, every slot bound as retail); hdrcheck2 default and every pre-existing macro `=same` (32 macros
CCombatActionBase.h, 4 CAIStateGroup_SummonerSummon.h), new headers NEW; includer proofs 1075 / 1075 and 5 / 5 SAME; trksim2 moves as listed;
land_check pre (no-claim) PASS; ppcheck n/a (no Alloc row). Witness sweep (tools/wsweep.py, both runs regraded at hand-back): every table line witnessed by a run row is still emitted (hash-merged) or changed by TABLE_CHANGES. uSS ctor gained ??_G checked by hand against retail 0x008CC410 (identical) and by vtgate2 (slot 0 ??_G bytes EQ, 81 slots OK).

## Recipe notes
- The `?A0x` token of an anonymous namespace changes with the build path: the same 0x0085A960 source graded in two lvw dirs gave d796c416 and
  9337e10e. A binding line spelt with a grade's token is arbitrary; uFE adds none and relies on the hash-merged PDB line (RULINGS_NEEDED 2).
  Final-grade tokens, in case the coordinator wants uWT's one-add-per-emitter form: 0x00856F80 802a486d, 0x00856F00 c0d69945, 0x00856FE0
  033b4a27, 0x00857070 7ecb4cdc, 0x008570D0 8d67c360, 0x00857150 25f8b34b (the landing build will give others).
- The Dinkumware `_List_iterator<_List_val<..> >` spelling (FableWin, the non-const twin 0x0085A9C0) collides with STLport's two-parameter
  std::_List_iterator in stlport/fable_containers.h (HEADER_REQUESTS 1). `_List_const_iterator` / `_List_val` do not collide.
- STLport semantics give the right argument passing: const_iterator has no user copy ctor (callers `push reg`), iterator does (callers build it
  in the slot, 0x00856E50). The const GetPActiveStrikeEvent inline in a header reproduces every const caller's prologue exactly.
- For a creature-action ctor whose class has no header, the NymphSummonOutOf prelude (MELEE branch + landed override opt-ins) plus the class's own
  overrides reproduces the whole vftable: compare the retail table with 0x01282354 first (uSS: only slots 0 / 4 / 11 differ).
- Scope-2 triage (work/da40_callers.tsv): 16 callers of 0x0097DA40, 7 emit made-up forms; 0x0096E610 was the only one whose callees were all
  PDB-bound. The others wait on callee ctor ports (HELD.tsv).

## Not done / held (HELD.tsv)
0x0085A9C0 + 0x00856E50 (STLport name clash), 0x00856E10 (no manifest row), five 0x0097DA40 made-up forms (callee ctor ports first), the
0x00859A20 binders, SetKiller + OnDie, the pool.
