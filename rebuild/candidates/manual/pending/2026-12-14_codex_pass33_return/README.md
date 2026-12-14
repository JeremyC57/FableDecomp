# Codex pass 33 return (filed 2026-12-14, account A)

Codex's hand-back for pass 33 (`pending/2026-12-12_codex_pass33/`, 128 rows), as the owner delivered it ("codex took a handoff from the last
claude session. here is the finished zip of work"). Archive: 89,801,124 bytes, 66,892 entries; every entry but the list itself verifies
against its `SHA256SUMS`. Codex compared against packet base 618e3b48b7 and checkout 18d41e3e6f (= HEAD when filed; `rebuild/include` and
`rebuild/oracles` are identical between the two).

This folder is a **screened text subset** (`verify/tools/file_subset.py`, 6,875 files, 27 MB): the top-level tables (STATUS, SELECTION,
SCRIPT_SELECTION, REMAINING, WORK_LEDGER, LABELS, NEW_NAMES, DESCRIPTIVE, NAME_CONFLICTS, CONFLICT_REVIEW, REGISTRY_REMOVE / REPLACE, ...),
README_CLAUDE.md and PROGRESS.md, `hdr/` (PATCHES.json and its tables), every source / driver / test / guide the two SELECTION tables name,
the .md / .tsv notes directly in each `rows/<addr>/`, the README / DECISION / REPLACEMENTS-type notes under `owner-checks/` and its top-level
ledgers, and the respell units (sources, tests, BINDINGS.tsv, README.md) under `respell/` and `rows/<addr>/respell/`. Left out: objects,
executables, logs, link maps, the `compatibility/` / `prior/` / `checks/` experiments, `stage_pass33.py`, and 20 tables over the size cap
(`FILED_SKIPPED.tsv`). The full extract stays in the coordinator's scratch.

Codex's own count (README_CLAUDE.md, PROGRESS.md): 128 of 128 primaries RELOCATION_MATCH with a passing fixture on its tools; 123 clear its
eight local checks; 5 are held for Claude by the owner's request as proposed Option S groups (0x00752B00 headunit63, 0x007BB1F0 deedunit63,
0x00A64EF0 allocatorunit63, 0x00C20720 / 0x00C213C0 eventunit63). 40 rows depend on catalog edits Codex applied locally (companion edits,
respells). That count orders the work; it is not a landing count. The coordinator regrades every row with repo tools before anything lands,
and nothing from the package is run.
