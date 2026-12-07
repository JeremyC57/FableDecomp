# Agent BEH41 (2026-12-07): behaviour lane after BEH40 (worktree wt_BEH41)

Tools: BEH40's tools/ copied and repointed (agentBEH41 / wt_BEH41 / claim tag BEH41); new tools/mkresults.py (RESULTS.tsv from rows.txt: old =
self_symbols line, else the orig/ Leaf) and tools/evid.sh (retail evidence, address + mnemonic only). git: none run (naming_status under the
`nogit` shim; lcnc.sh drops it for land_check's read-only `git show`). Every grade / land_check waited on $S/LANDING_IN_PROGRESS (never present).
No background job left; no lvw* dir left; tracker scratch deleted.
Headers edited (overlay copies in each run's HEADERS/; all add-only; none in BRIEF_DEF34.md's set: NUISystem, CCountedPointer.h,
CTCHeroExperience.h, CTCInGameMenu.h, *Def*.h, stlport/fable_containers.h): engine/CCreatureAction_BanditKingAttack.h (uBK), engine/
CAIStateGroup_BanditKingCharge.h (uBK; BEH set), engine/CCreatureAction_SummonerLightningOrbInto.h (uFA). Header bases equal main (cmp at hand-back).

## Landing order (disjoint rows and headers; each run stands on HEAD alone; any order works; each runs/<run>/HEADERS/ is authoritative)
1. **runs/uSI** (ACCEPT x3, READY; land_check pre no-claim PASS) -- scope 1: the SummonerSummonInto family onto engine/CCreatureAction_SummonerSummonInto.h
   (no header edit): Clone 0x008CC540 (port), ??_G 0x008CC410 (port + respell off the made-up free stand-in), FinishAction 0x008CB060 (port).
   TABLE_CHANGES 1 replace (the CModeSummonerSummon ctor's global-namespace stand-in -> its landed NCreatureMode self spelling).
   EXPECTED_MOVES: 0x008CC0B0 split_unknown -> agree_unverified, 0x008CC410 rtti_identified -> agree_pdb.
2. **runs/uBK** (ACCEPT x4, READY; land_check pre PASS with T3PORT="008c94b0:nf319 008c94b0:nf322 008c94b0:nF325") -- scope 1 lead + scope 2:
   BanditKingAttack ctor 0x008C9410 (port + respell to the PDB references), its slot selves Clone 0x008C97E0 / IsToFaceTarget 0x008C94B0 (so the
   emitted ??_7 binds every slot), CAIStateGroup_BanditKingCharge::Update 0x00961790 (port + respell; a 0x0097DA40 binder). TABLE_CHANGES 1 replace,
   1 delete (one of the five made-up 0x0097DA40 forms). EXPECTED_MOVES: 0x008C9410 split_unknown -> split_fixable; 0x00961790 / 0x008C97E0 /
   0x008C94B0 rtti_identified -> agree_pdb.
3. **runs/uFA** (ACCEPT x5, READY; land_check pre PASS with T3PORT="008b69d0:nf319 008b69d0:nf321 008b93b0:nf324 008cabe0:nf296") -- scope 2b: five
   emitters of made-up 0x00859A20 forms ported: 0x008B69D0 / 0x008B93B0 / 0x008CABE0 (HasPerformedAction / PerformAction / base FinishAction) and
   0x00865E20 / 0x008C3F00 (base FinishAction + Kill; both carried the wrong Leaf `?FinishAction@CCreatureAction_Die@@UAEXXZ`). TABLE_CHANGES 7
   deletes (4 made-up 0x00859A20 forms, 3 made-up 0x006925A0 forms). EXPECTED_MOVES: five rows -> agree_pdb (three from rtti_identified, two from
   rtti_conflict). 0x008B93B0 carries a new standalone test (HEAD's linked the free stand-in), same pass line.
No HAND_TABLE_CHANGES (every table line is witnessed by a row of its own run). No derived `??_E` slot line. No DESCRIPTIVE_NAMES (every emitted name
is a PDB spelling or an existing landed self). No R522-7 in-place rename (all changes are ports). No new pool row (no batches/pN this session).

## Gates (all three runs, 12 rows)
Strict headers + strict leaf: 12/12 RELOCATION_MATCH / MATCH with the test PASS (11 first attempt; 0x008C97E0 second, see below); relocation-symbol
check (logs/relocs.txt: every target an existing line or a TABLE_CHANGES line); pk_all NEQ=0 on all 12; vtgate2 GATE2 OK on every ??_7 (uBK's two
??_7 emitters read OK with the run's SELF_SYMBOLS as VTG_EXTRA, logs/vtgate2_extra.txt; against HEAD's stand-in slot selves they read BAD at
slots 11 / 73, which the run respells); hdrcheck2 default and every pre-existing macro `=same`; includer proofs 8 / 8 (uBK) and 1 / 1 (uFA) SAME;
trksim2 moves as listed; land_check pre (no-claim) PASS x3; wsweep: nothing missing; ppcheck n/a (no Alloc row).

## Recipe notes
- The landed SummonerSummonInto ctor prelude (the Nymph MELEE branch + landed override opt-ins) is a reusable base for any CCombatActionBase-derived
  class: diff the class's retail vftable against Nymph's 0x01282354 first; the differing slots are exactly the class's own overrides (BanditKingAttack:
  0 / 4 / 11 / 19 / 29 / 46 / 73, where slot 4 differs only because Nymph overrides FinishAction).
- A flat-model header's explicit tail `_pad_*` member is copied by the implicit copy ctor (Clone DIFFER 85 v 71); retail's copy shows the tail is
  alignment padding. The add-only `_NATURAL_TAIL` opt-in (pack 4, no pad member) keeps sizeof and every offset.
- A ctor respell is blocked whenever any caller emits the ctor's current self spelling (no binding line to replace); count every emitter of the
  self spelling, not only the binder lines (0x008CCC70: 0x00907010 is such a caller).
- Two landed rows (0x00865E20, 0x008C3F00) carried a Leaf naming another class; the vftable slot owner (rtti-vtables.tsv) settled both.
- T3 lines can name a run row in column 3 as a caller left to respell (nf296 / 0x008CABE0); land_check holds on them like column-2 lines.

## Not done / held (HELD.tsv)
0x008CC0B0 (CModeSummonerSummon ctor + new mode header), the three ...JJ callers of 0x008C9410 and the Balverine unit (both wait on a CCombatSequence
OnCreate header route), 0x009624D0, 0x0096FCD0 / 0x0096FF10, the public `QAEXXZ` 0x00859A20 form (0x008CF610 + at least nine other emitters), the BanditKingAttack ??_G 0x008C9670 lead, SetKiller + OnDie, the pool (57).
