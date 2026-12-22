# TARGETSORT
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 008098b0 `CThingCompare_BestForTargeting2::operator()(const CTargetPoint&, const CTargetPoint&) const`: already its self, unchanged.

## Rows to edit after the header kit
- 0080ad90, 0080bab0, 0080bd30: sr/SR12/recipes/<addr>.cpp. The three files are one unit text; it defines 008098b0 and 007f9e70 in the row (strong). That text must change: take both bodies from the header, then each row stays its own file.
- 0080a140: its self is `__median` over CThing*, but it calls 008098b0, the CTargetPoint comparison (read). So it is `__median<CTargetPoint, ..>` (inferred; full spelling in rows.tsv). Port it with the unit; no recipe yet.

## Needed in the second header kit
- engine/CThingCompare_BestForTargeting2.h: a guarded pick-any body for GetThingCompareMultiplier (007f9e70; private, const, `const CThing*`). Ego_r tc_targeting_spirit.obj and FableWin tc_targeting_player.obj both have it, so it is a header inline. SR12's body in the recipes grades.

## Settled
- 007f9e70's binders 007f9f00 007f9ff0 007fa0e0 007fa160 (public, non-const) and 007fa450 007faa20 (public const) use wrong spellings; 007fa320 and 008098b0 are right. They must be respelt in the kit that renames 007f9e70.
- The rows 007f9f00 007f9ff0 007fa0e0 007fa160 007fa450 007faa20 define `operator()(CThing*, CThing*)`. That is home 007f9f00, NOT 008098b0; the symbol index only ties them to this home through 0080a140's wrong spelling.
- Screen: the three recipes add a differing, called copy of 007f9660 (GetCompareValueForPoint). Landed 008098b0 emits it already. It needs its own fix before a gate: compare with the home and see which opt-in 007f9660's row uses.
- Follow-ups: 0080a480 -> `std::__push_heap<..>`, 0080b9f0 -> `std::sort_heap<..>` with the real CTargetPoint (rows.tsv).

STATUS: WAITS (second header kit: body of 007f9e70; then the differing copy of 007f9660 and the port of 0080a140 are still open)
