# Agent BEH42 (2026-12-07): behaviour lane after BEH41 (worktree wt_BEH42)

Tools: BEH41's tools/ copied and repointed (agentBEH42 / wt_BEH42 / claim tag BEH42); no new tool. git: none run (naming_status under the `nogit`
shim; lcnc.sh drops it for land_check's read-only `git show`). Every grade / compile / land_check waited on $S/LANDING_IN_PROGRESS (present at start
for the DEF34 landing; first cl run after it cleared). No background job left; lvw* dirs deleted by finish.sh; scratch/ holds only small objects.
Headers (overlay copies in each run's HEADERS/; all add-only or NEW; checked against BRIEF_DEF35.md's set: DEF34's set + CTCInventoryExperience.h,
NInventory_CTCInventoryBase.h, CTCInGameMenu.h -- none of mine is there): NEW engine/CCombatAction.h (uBA; identical copy in uBL), engine/
CCreatureAction_BanditKingGetHit.h `_FINISHACTION` (uBA), NEW engine/NCreatureMode_CModeSummonerSummon.h (uMS, BEH set NCreatureMode*), engine/
CCreatureAction_BalverineLungeAttack.h `_CTOR` + one assert pinned (uBL). Header bases equal main (cmp at hand-back); main's stlport/fable_containers.h
differs only by DEF34's inert add-only `FABLE_RETAIL_STLP_LIST_RESIZE_DECL` block.

## Landing order (disjoint rows; each run grades on HEAD alone; each runs/<run>/HEADERS/ is authoritative; land uBA before uBL)
1. **runs/uBA** (ACCEPT x5, READY; land_check pre no-claim PASS) -- scope 1: the BanditKingAttack family. OnCreate 0x00906C60 / 0x00906E40 and
   GetHit::FinishAction 0x008C92C0 ported onto the shared headers (call the ctor by its PDB spelling), ??_G 0x008C9670 port + respell, and
   0x008B3350 (vector<CCombatAction>::_M_insert_overflow) moved onto the new engine/CCombatAction.h (the one landed row the new header would flip
   under strict; its Leaf line now the full self). TABLE_CHANGES
   2 deletes (the made-up JJ ctor form; the IsHitFromBehind second spelling of 0x008C7E50). EXPECTED_MOVES: 0x008C9410 split_fixable -> agree_pdb,
   0x008C9670 rtti_identified -> agree_pdb, 0x008C7E50 split_unknown -> agree_unverified.
2. **runs/uMS** (ACCEPT x4, READY; land_check pre PASS) -- scope 2: CModeSummonerSummon ctor 0x008CC0B0 to the PDB reference form on the NEW mode
   header, its caller 0x008CB060's binding (one replace), slot selves OnActivate 0x008D68E0 / OnDeactivate 0x008D6900 (so the ctor's ??_7 binds every
   slot). TABLE_CHANGES 1 replace + 2 deletes. EXPECTED_MOVES: 0x008CC0B0 / 0x008D68E0 / 0x008D6900 agree_unverified -> agree_pdb. vtgate2 BAD on the
   two foreign CAnimFilter vtables only, as the landed 0x008AC3F0 (RULINGS_NEEDED).
3. **runs/uBL** (ACCEPT x3, READY; land_check pre PASS) -- scope 3 lead: BalverineLungeAttack ctor 0x008CCC70 respelt to the PDB references on its
   header, ??_G 0x008CD2A0 respelt, the OnCreate caller 0x00907010 onto the headers. TABLE_CHANGES 1 delete. EXPECTED_MOVES: 0x008CCC70 split_unknown ->
   split_fixable (the pointer-form binder of the two held AI-state callers stays), 0x008CD2A0 rtti_identified -> agree_pdb.
uBA and uBL both carry engine/CCombatAction.h (byte-identical, so uBL grades on HEAD alone); land uBA first and drop uBL's copy. No HAND_TABLE_CHANGES (every table line is witnessed by a row of its own
run). No derived `??_E` slot line. No DESCRIPTIVE_NAMES (every emitted name is a PDB spelling or an existing landed self). No R522-7 in-place rename (all
changes are ports). No T3 line retired (none names a run row; no T3_PULL). No new pool row (no batches/pN).

## Gates (12 rows)
Strict headers + strict leaf: 12/12 RELOCATION_MATCH PASS (11 first attempt; 0x008B3350 second: the HEAD Leaf prefix graded LEAF_MISMATCH),
plus the two held uMS rows, also PASS; relocation-symbol check
(logs/relocs.txt); pk_all NEQ=0 on all 12 (uBA's first grade had NEQ=1 x2, fixed, below); vtgate2 GATE2 OK on uBA (5/5) and uBL (3/3); uMS: the class
??_7 12/12 OK with VTG_EXTRA, foreign CAnimFilter vtables BAD as precedent; hdrcheck2 default and every pre-existing macro `=same`; includer proofs 2/2
(uBA), 5/5 (uBL) SAME, uMS header NEW (no includer); wsweep nothing missing (3 runs); trksim2 moves as listed; land_check pre (no-claim) PASS x3;
ppcheck n/a (no Alloc row).
New-header flip check (strict recheck of landed rows that define the class locally, with and without the overlay): CCombatAction -- 21 rows, only
0x008B3350 flips (moved in uBA), the other 20 already fail strict at HEAD on other row-local classes; CModeSummonerSummon -- 0x008CC160 / 0x008CC170 /
0x008CC310 / 0x008CC330 / 0x008DF9C0 grade the same either way. T3: no line names a run row; uMS narrows nf303 (two stand-in binders deleted), open.

## Recipe notes
- **CCombatSequence OnCreate route** (what BEH41 held the JJ callers and 0x00907010 on): engine/CCombatSequenceBase.h `FABLE_RETAIL_CCOMBATSEQUENCEBASE` +
  `_ACCESSORS` (protected GetCreature / GetTarget references, PushAction), the sequence's `_VIRTUAL_MODEL` header, the NEW engine/CCombatAction.h, and
  `CCombatAction action; action.CreatureAction.Reset(new X(GetCreature(), GetTarget(), ...)); PushAction(action); CCombatSequenceBase::OnCreate();`
  (the landed 0x009068A0 K043 form). The conditional CCharString temporary of a literal argument falls out of the new-expression unchanged. Every
  other CCombatSequence_*::OnCreate row (35 in src) can move onto it.
- **Pick-any ReleaseData**: a TU that destroys a CCountedPointer<CCombatActionBase> emits ?ReleaseData@...@@QAEXXZ; the header default zeroes Info before
  Data, the owner row 0x0085A640 (RELEASEDATA body) Data before Info. `#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` makes the copy symeq with no leaf
  change. The landed 0x009068A0 emits the swapped copy today (lead).
- **Mode ctor on a header**: the ScreamerSuperAttack 0x008AC3F0 macro set (`CMODEBASE_VIRTUALS` + `CMODESTANDBASE` + `_PASS22_VTABLE` + inline
  CAnimFilterOfGroup ctor) gives the full 12-slot CModeBase vtable; the slot selves that are made-up (here 5 / 6) must be respelt in the same run. A
  vftable-slot function with a foreign made-up name (0x008D6900 `CModeChargeForcePush_OnActivate`) is not a fold when the slot is its only data reference
  (scan .rdata for the address).
- **??_G recipe limit**: the anonymous-namespace implicit-copy helper is clean only when every base's copy ctor is declared out of line (CCombatActionBase
  `_MELEE_COPYCTOR`); for CModeStandBase-derived classes it drags base vtables and copy ctors into the object (uMS held).
- Retail length of 0x008CC0B0 is 173 (`ret 8` at 0x008CC15A..C); the HEAD comment said 172.
- Landed 0x008C92C0 called 0x008C7E50 by a second made-up spelling (IsHitFromBehind) while the self and three other callers say CompareActorRotations;
  neither is in a PDB set nor in descriptive_names.tsv (RULINGS_NEEDED).

## Not done / held (HELD.tsv)
0x008CC310 / 0x008CC330 (uMS, recipe ruling), 0x0094F640 / 0x0094F730 (Balverine AI-state callers + two more pointer-form ctors), 0x009624D0,
0x0096FCD0 / 0x0096FF10, the public `QAEXXZ` 0x00859A20 form (0x008CF610 + nine), SetKiller + OnDie, the pool (57).
