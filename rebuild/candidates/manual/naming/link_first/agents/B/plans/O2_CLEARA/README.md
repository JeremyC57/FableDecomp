# O2_CLEARA: 20 pairs of STLport clear() exchange their names (handed to account A, 2026-12-23)

Rule: VC7.1 writes a called function before its caller, so the lower address is `_Rb_tree::clear`, the higher one `map::clear` or `set::clear`. Table, trials and units: CLEAR_ORDER.md.

- 42 rows: 20 pairs and their two callers 0x006096E0 and 0x00756D00. Finished texts in src/<address>.cpp, changes in O2_CLEARA_lines.tsv, descriptive lines in O2_CLEAR_descriptive.tsv (two of them belong to the pair below).
- Checked by B on 2026-12-23 at the HEAD of that day: 42 rows match, 42 landed tests pass unchanged, class tables right, no name that is right today becomes split. Not built and not gated.
- The two rows of a pair exchange their whole text apart from the address line, so both must land in one commit.
- 0x00756D00 also stands in B_CALLERNAMES_4 (not landed yet). Leave it and its pair 0x007560C0 / 0x007563E0 out, or put the one call on top after that landing.
- NOT in the plan: 0x009AACE0 / 0x009EF320 (map<CCharString, CCharString>). By the rule they would swap too, but every script that calls the function would then write out a 5-byte copy of map::clear that differs from its home. They keep the names of HEAD.
- Nothing of this has landed yet.
