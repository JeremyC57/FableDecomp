# R2 state (paused on 2026-12-24, waiting for the scan of R5)
No process runs. No compile was started after the pause. Tree of the patches: the head the read-only tree had at the start (56cd0826ed); not yet tested against the present head of FullDecomp-C.

## Done
PLAN.tsv is joined from plan.d/*.json by tools/join.py. States: READY, COMPILED, NOEDIT, HAND, OPEN. An OPEN line means only "not finished", never "looked at and impossible".
Families closed: double constructors, sort and heap functions, CVectorMap members, rebalance_for_erase, name tables, STLport container members (first 40).

## Next steps, in this order
1. COMPILED lines (see their evidence column): cure or drop the ??_G copies that differ. Use the list of the scan of R5 for the used copies of every row; compare it with my own check for all READY lines (41 READY rows had no object any more and are not covered by my last ??_G check).
2. 0x006558CE and 0x0077BD70 to the pick-any form (rows 0077c4d0 0077bec0 007a6760), DOUBLES.tsv already shows the wanted form, the two patches still have the one-unit form.
3. Group h_0066a4f0 (tools e3.py): 0x0066A4F0 is ??1CCombatAction_GenericStrikeResponseBase, 0x0066A510 is ??1CCombatAction_GenericStrikeResponse. The seven ??_G rows give equal code from the shared headers; the class tables they emit still need the opt-ins (tools fixtab.py). One compile with 47 opt-ins at a time ran into the time limit; use small steps. Nothing of this group is saved. Overlay headers hold unused opt-ins of that try: remove those that no saved row defines before the next save.
4. Not solved by tools donor.py (explicit instantiation with the opt-ins of a landed row): 00442350 00465852 00465e44 00477169 00493503 0085e9c0 004618c9 004ebe1a 006197d0 009f9b30 00a4a2a0 00cd27b4 00453572 005bad36 0045bcf2 0046b30c.
5. Then the callers by hand, largest targets first (tools open.py 4), copy and copy_backward forwarders, list insert and push_back rows, other ??_G rows (tools emit.py), own-name rows, class tables (fixtab.py), CScriptThing rows, script Main rows with ??1CBaseObject.
6. Rows whose text changes through my header edits: 004df6f4 004d665a 00bbac20 compiled and equal; 00bbbba0, 0064c869 and eight rows of the strafing data still to settle. The header comparison must run again for the headers edited since.
7. KITS.tsv, OWNER.tsv, REPORT.md, twenty random cases by hand, all patches against the present head.

## Open questions
- Does a READY line need every class table it emits to be free of wrong slots, or only no worse than the landed text? I take: no worse, and new tables must be right.
- Tests are not compiled by me. Own tests that use an old name are not yet listed in must_change_together.
