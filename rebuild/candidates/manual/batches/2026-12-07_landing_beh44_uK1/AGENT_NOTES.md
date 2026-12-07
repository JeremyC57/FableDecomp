# Agent BEH44 (2026-12-07): behaviour lane after BEH43 (worktree wt_BEH44)

Tools: BEH43's tools/ copied and repointed (agentBEH44 / wt_BEH44 / claim tag BEH44); new: tools/gen_oc.py (CCombatSequence OnCreate rows on the
uBA route from a spec), tools/inlctor.py (add an opt-in block at the end of a `_VIRTUAL_MODEL` class and pin the asserts after it), tools/runall.sh
(grade + wsweep + finish + hdrall). git: none run (naming_status under the `nogit` shim; lcnc.sh drops it for land_check). Every grade / compile /
land_check waited on $S/LANDING_IN_PROGRESS (present from 07:47 for a while; the waiting jobs resumed after it cleared). No background job left;
every lvw* dir deleted.
Headers (each run's HEADERS/ is authoritative; none in BRIEF_DEF36.md's set, and none named in any BRIEF_DEF*.md): CCreatureAction_LeapBack.h,
_CombatBoast.h (uK1), _InterruptableMidAttack.h, _TrollSwipe.h (uK2), _StrafeBackward.h, _StrafeForward.h, _DiagonalStrafeBR.h, _DiagonalStrafeBL.h,
_VillagerAttackKnockdown.h + uK2's InterruptableMidAttack.h copy (uK3), CCombatSequenceBase.h and CCreatureActionBase.h (uSB). All add-only, every
moved static assert pinned at its old line.

## Landing order (disjoint rows; each run grades on HEAD alone)
1. **runs/uK1** (ACCEPT x5, READY; land_check pre PASS) -- single-action K043 OnCreate rows 0x009068A0 (RELEASEDATA opt-in) / 0x009069E0 / 0x00906940
   / 0x0090A0B0 / 0x0090A150 on the uBA route. No self change, no table change, no move.
2. **runs/uK2** (ACCEPT x4, READY; PASS) -- two-action rows 0x009066C0 / 0x00909CB0 (InterruptableMidAttack) and 0x00907750 / 0x00907840 (TrollSwipe).
   No self change, no move.
3. **runs/uK3** (ACCEPT x4, READY after uK2: byte-identical InterruptableMidAttack.h; PASS) -- 0x009064B0 / 0x00909BA0 / 0x00908A20 respelt QAE -> UAE
   (PDB), 0x00908B50; declaration-only `_CTOR` on five action headers. Three moves rtti_identified -> agree_pdb.
4. **runs/uSB** (ACCEPT x3, READY; PASS) -- 0x008B0750 / 0x008B0780 respelt off the made-up `CCombatSequenceBase_Retail`, and their callee 0x00692450
   ReinitialiseActionID ported to the PDB member; TABLE_CHANGES 2 replaces. Moves: 0x00692450 split_unknown -> agree_pdb, 0x008B0750 / 0x008B0780
   split_fixable -> agree_pdb, 0x013BA8B4 split_unknown -> split_fixable.
No HAND_TABLE_CHANGES, no derived `??_E` slot line, no DESCRIPTIVE_NAMES (every new name is a PDB spelling; StaticCurrentActionID is Ego_d only, one
PDB, used as proven), no R522-7 in-place rename (all ports), no T3 line names a run row (no T3_PULL), no pool batch.

## Gates (16 rows: 15 of the 20 row-local-CCombatAction rows plus the callee 0x00692450; 5 of the 20 held)
Strict headers + strict leaf 16/16 first attempt (MATCH 1, RELOCATION_MATCH 15, test PASS; HEAD's registered tests unchanged); relocation-symbol check
(logs/relocs.txt); pk_all NEQ=0 on all 16; vtgate2 GATE2 OK 16/16 (13 OnCreate objects each emit an 81-slot action vtable, every slot OK incl. slot 0
??_G bytes); hdrcheck2 default and every macro `=same` (12 header changes); includer proofs 10/10, 16/16, 34/34, 1838/1838 SAME; wsweep nothing
missing; trksim2 moves as listed; land_check pre (no-claim) PASS x4; ppcheck n/a (no Alloc row).

## Recipe notes
- **K043 OnCreate on headers:** `CCombatAction action; action.CreatureAction.Reset(new X(GetCreature(), GetTarget(), ...)); PushAction(action); ...;
  CCombatSequenceBase::OnCreate();` with the 0x00907010 prelude (CCOMBATACTIONBASE_MELEE family + MAZE_DEFENSIVE_MELEE_PASS27) and RELEASEDATA. Where
  retail inlines the action ctor (vptr store in the caller), the action header needs an inline ctor (`_INLINE_CTOR`, or CombatIdle's existing `_MAZE`
  branch); where it calls it, a declaration-only `_CTOR`. Every one graded first attempt; the inlined vtables read 81/81 OK under the MELEE branch even
  though the generated headers' "Needs" line says KRAKEN_ROAR.
- The vslot-16 call in 0x008B0750 is `IsPartOfComboChain` in the header's CCreatureActionBase slot order (IsStrikeAction is slot 15); HEAD's comment
  called it IsStrikeAction.
- vland WARN RELOC_NAME on every OnCreate row: 0x008B0650 is catalogued `_global::SetMemberConst_008b0650` but bound `?OnCreate@CCombatSequenceBase@@UAEXXZ`
  (catalog relabel lead, NAME_FIXES).
- The OnCreate objects emit pick-any copies of the inline ctors (55 bytes) and the actions' ??_G: the LeapBack / TrollSwipe / VillagerAttackKnockdown
  out-of-line copies and four ??_G sit on made-up selves (NAME_FIXES leads; pk NOADDR, not NEQ).

## Not done / held (HELD.tsv)
The 5 CCombatSequenceBase lifecycle rows of the 20 (0x008B0A60 / 0x008B0AB0 / 0x008B0B10 / 0x008B3430 / 0x008B0B60: they need the retail inline
vector code through the header); scope 2-4 (0x008CCD70 + DropInFromSky ctor, the 0x00C26240 lead, 0x009624D0 / 0x0096FCD0 / 0x0096FF10, the public
FinishAction callers, SetKiller + OnDie, the pool of 57). All for context.
