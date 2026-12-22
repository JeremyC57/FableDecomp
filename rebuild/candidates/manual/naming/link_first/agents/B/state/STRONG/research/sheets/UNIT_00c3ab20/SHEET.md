# UNIT_00c3ab20 (libpk driver index list; Option S unit)

## Names (all DESCRIPTIVE: libpk is in no PDB name set)
- 00c3ab20 SDriverIndexNode::GetKey() const: node index at +4; the comparators 00c3af40..00c3afb0 are its only direct callers and landed 00c3afb0 already calls it GetKey (read).
- 00c3af40 / 00c3af70 / 00c3af90 / 00c3afb0 CDriverIndexList::IsEqual / IsLess / IsKeyEqual / IsKeyLess: vtable order after the list of SDriverIndexNode; libpk/CBankProcessor.h declares them (read). They replace the class name CDriverIndexComparator, for which no class is known: the functions sit in the list's own vtable (inferred from the vtable order).

## Rows to edit
- 00c3ab20 = OWNER: recipes/00c3ab20.cpp. New self, stays strong.
- 00c3af40, 00c3af70, 00c3af90, 00c3afb0 = THIN: thin/<addr>.cpp, new selves. recipes/ holds the graded unit text for each.

## Settled, do not decide again
- Owner = lowest address. It has no strong copy of any other landed row (read from its object): Parents first is met.
- 00c3afb0 is outside B's list and has no open claim: claim it. If it is left out, it keeps binding the getter under a third name and the unit is not worth landing.
- The bytes stay the same; only names change. No other landed row binds any of the five.
- descriptive_names.tsv: five lines (three replace existing ones, two are new). See tables.tsv.
- Opt-in CDRIVERINDEXLIST is at HEAD; no header edit.

## Follow-up
- The twin group for the sample index list (00c3b0b0, 00c3b4d0 00c3b500 00c3b520 00c3b540) has the same shape and still uses CSampleIndexComparator. For one naming style it should follow with CSampleIndexMap or its list class; it is among SR17's homes.
- First Option S kits get a look by A before queueing.

STATUS: READY
