# Agent BEH38 (2026-12-07): behaviour lane after BEH37 (worktree wt_BEH38)

Tools: BEH37's tools/ copied and repointed (agentBEH38 / wt_BEH38 / claim tag BEH38); new tools/gates.sh (pkrun + vtgate2 + trksim2 + no-claim land_check pre for a run).
git: none run (naming_status under the `nogit` shim; lcnc.sh drops the shim for land_check's read-only `git show`). Every grade / land_check waited on
$S/LANDING_IN_PROGRESS (DEF31's landing held the queue at start; read-only steps used tools/envnl.sh meanwhile). No header edited (no overlay; the run grades against
$A/emptyovl). One stray file this session wrote outside $A (a spelling-compare temp in the session scratchpad) was removed.

## Landing order
1. **runs/uWT** (ACCEPT x1, READY) -- scope 1: 0x00857D10 GetWeaponTrailUsedInStrikeAction port + respell (landing beh37 ruling 4). TABLE_CHANGES 1 delete + 1 add (both witnessed by
   0x00857D10). Moves 0x00857D10 rtti_identified -> agree_pdb. One ruling question (RULINGS_NEEDED line 1: the row-local std::_List_val / _List_const_iterator spelling model; default accept).
No other run. No HAND_TABLE_CHANGES. No derived `??_E` slot line. DESCRIPTIVE_NAMES: none (the row-local typedef CStrikeEventConstIterator is a descriptive alias with no
mangling effect; every mangled name is a PDB spelling, the for_each / functor members one PDB = FableWin, noted in the run).

## Gates (uWT)
strict headers + strict leaf RELOCATION_MATCH PASS (first attempt); relocation-symbol check logs/relocs.txt (GetPItem / LowerBound existing lines, for_each by the run's add);
pk_all EQ=4 NEQ=0 NOADDR=17; vtgate2 GATE2 OK (vacuous: no vftable in the object); land_check pre (no-claim) PASS (re-run after the final TABLE_CHANGES note edit);
trksim2: exactly the one move; hdrcheck2 / includer proof n/a (no header); ppcheck n/a (not an Alloc).

## Recipe notes
- clang `-fsyntax-only` rejects a declared-only function template instantiated with an anonymous-namespace type ("used but not defined ... cannot be defined in any
  other translation unit"); VC7.1 accepts it and emits the `?A0x<hash>` reference. Precheck such a row on a copy whose `namespace {` is renamed (plus a using-directive).
- The full-PDB CCombatActionBase.h branch (FABLE_RETAIL_KRAKEN_ROAR + FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE, the 0x00858130 prelude trimmed) is a clean strict base for
  strike-event rows: StrikeEvents is the shared STLport list (public `_M_node` through begin() / end()), CStrikeEvent has the Ego_r members.
- The strike-event functor needs its IMPLICIT copy ctor (the 0x00856F80 note: a user copy ctor builds the by-value argument in place, 5 bytes shorter).
- 0x0085A960 vs 0x0085A9C0: callsites.py separates the const_iterator instance (all const callers) from the iterator one (non-const GetPActiveStrikeEvent 0x00856E50):
  a second source for which FableWin for_each spelling a binding gets.
- uSK (BEH37) is still current against this worktree HEAD (orig/ equal, overlay add-only): the next agent can reuse it unchanged for the OnDie unit.

## Not done / held (HELD.tsv)
SetKiller + OnDie unit, 0x0097DA40 unit, 0x00859A20 binders, 0x009212C0 / 0x0093D180 ports, 0x008FD010, the pool: reasons and needs per line.
Workspace kept small: lvw_*, shadow*, lc/*/headwd, work/pc and the tracker dumps (trk/rec.json, work/trk_*; tools/headrec.sh regenerates them) deleted after the gates; work/uWT/head keeps the HEAD oracle (bytes; outside the run dir).
