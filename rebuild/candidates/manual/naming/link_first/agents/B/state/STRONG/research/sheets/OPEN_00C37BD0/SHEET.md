# OPEN_00C37BD0: 00c37c40 constructs the visitor 00c37bd0
- No source names the visitor class (PDBs, strings and sibling sources were searched by SR7). The landed name is a placeholder with an address in it.
- 00c37c40 needs the constructor's body visible and called: it keeps `this` in edx across the call.
- Recipe once a name exists: one shared header with the visitor classes, constructor visible and not expanded; then both rows. Not tried.
- Question: may the class take a descriptive name from its use, entered in rebuild/oracles/descriptive_names.tsv? The owner rule of 2026-11-25 (CLAUDE.md, best-guess names) covers this case, so I recommend yes; the coordinator chooses the name.

STATUS: NEEDS RULING (the question above; recommendation: yes, marked descriptive)
