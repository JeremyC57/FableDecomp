# Agent BEH37 (2026-12-07): behaviour lane after BEH36 (worktree wt_BEH37)

Tools: BEH36's tools/ copied and repointed (agentBEH37 / wt_BEH37 / claim tag BEH37); new tools/pc.sh (clang precheck of a run's rows + tests, overlay = run HEADERS).
git: none run (naming_status under the `nogit` shim; lcnc.sh drops the shim for land_check's read-only `git show`). Every grade / land_check waited on
$S/LANDING_IN_PROGRESS (one landing held the queue mid-session; nothing ran meanwhile). Base check (read-only cmp with /home/user/FableDecomp after the grades): every
orig/ source of the four runs, the four headers touched or read (CThingDeadCreature.h, CAIStateGroup_VersusEnemyBase.h, CTCDParticleEmitter.h, CCombatActionBase.h),
the reloc_bindings lines the runs touch and the T3_PORT_QUEUE lines of the run rows are unchanged in main.

## Landing order (disjoint rows, disjoint headers; each run stands on HEAD alone; any order works; each runs/<run>/HEADERS/ is authoritative, $A/HEADERS does not exist)
1. **runs/uVE** (ACCEPT x1, READY) -- scope 2: 0x00962A90 port; TABLE_CHANGES 1 delete. Moves 0x006EDC50 split_fixable -> agree_pdb.
2. **runs/uDT** (ACCEPT x6, READY; needs `T3PORT="006e0be0:nf308"`, a BEH32-ruling-1 skip: RULINGS_NEEDED) -- scope 1: the Detach / ClearAttachments access unit
   (0x006E0DE0 port + respell + relabel; 0x006E0AF0 self access; binders 0x006E0BE0 / 0x006E0DB0 / 0x006E13E0 access; 0x008B8F30 Detach rename). TABLE_CHANGES 1 replace.
   Moves 0x006E0AF0 agree_unverified -> agree_pdb, 0x006E0DE0 split_fixable -> agree_pdb.
3. **runs/uWC** (ACCEPT x1, READY PENDING RULING: vtgate2 slot 43 = uOB ruling 1 debt) -- scope 1: 0x008C5E90 Clone port + respell. No TABLE_CHANGES. Moves 0x008C5E90
   rtti_identified -> agree_pdb.
Not for landing: **runs/uSK** (HELD x2: graded, handed back for the record) -- SetKiller 0x00669230 port + respell (RELOCATION_MATCH PASS strict) with binder 0x00663F50
   (in-place parameter-type change: more than R522-7, BEH32 ruling 2). Would move 0x00669230 split_unknown -> agree_pdb. Land both rows or neither, and only on a ruling.
No HAND_TABLE_CHANGES (every witness is a run row). No derived `??_E` slot line. DESCRIPTIVE_NAMES: none (every name is a two-PDB-set spelling).

## Gates per run
strict headers + strict leaf for every ported / respelt row (0x006E0DE0, 0x008C5E90, 0x00669230, 0x00962A90); the in-place rows (uDT's five, uSK's binder) strict leaf with
non-strict headers = HEAD (as BEH32 uUA). Relocation-symbol check (logs/relocs.txt): every `??` is an existing reloc_bindings line, a landed self, or bound by the run's own
TABLE_CHANGES. pk_all: no gained NEQ (uDT's two NEQ rows have the identical NEQ set in HEAD's objects: logs/PK_head_inplace.tsv); no NEQ pick-any copy to symeq. vtgate2
GATE2 OK uDT 6/6, uSK 2/2, uVE 1/1; uWC 0/1 (slot 43, ruling). land_check pre (no-claim) PASS x4. hdrcheck2 `=same` for default and every pre-existing macro; includer proofs
uSK 32/32, uVE 8/8 SAME (uDT / uWC: no header). ppcheck: not applicable (no Alloc row). EXPECTED_MOVES: trksim2 after TABLE_CHANGES and relabel.tsv.

## Recipe notes
- A run whose in-place rows include a T3 target (0x006E0BE0 nf308) trips land_check holds even when only a callee relocation changes: name the T3PORT skip and ask the
  BEH32-ruling-1 question.
- Landing beh36 uOB replaced `?ClearAttachments_006e0de0@...` by Detach although 0x008B8F30 also emitted it: a replace leaves every other emitter of the old spelling
  unbound. Census all emitters (callsites.py on the target + grep of the row-local name) before a replace.
- vtgate2 compares against HEAD's self_symbols, so a run that respells its own slot self shows that slot BAD until landing (uWC slot 11).
- callsites.py takes the exe path first: `python3 tools/callsites.py "$FABLE_EXE" $W <addr>` (FABLE_EXE has a space: quote it).
- The 0x009547D0 preamble (CAIStateGroupBase GETCREATURE + CAIBrain GETCREATURE + CWORLD_COMBATMANAGER + CCOMBATMANAGER) is a clean strict base for AI state-group rows
  that reach the combat manager; add ThingAlive.h + CINTELLIGENTPOINTER_COMPARE_NULL_INT for IS_THING_ALIVE.

## Not done / held (HELD.tsv)
0x00857D10 (not attempted: the for_each callee spelling, RULINGS_NEEDED), 0x0097DA40 unit, 0x00859A20 binders, 0x009212C0 / 0x0093D180 full ports, 0x008FD010 (CAIBrain +0x05 unnamed), the pool.
Workspace kept small: lvw_* and trk/rec.json deleted (tools/headrec.sh regenerates the HEAD tracker dump); work/<run>/head keeps each run's HEAD oracle (bytes; outside the run dirs).
