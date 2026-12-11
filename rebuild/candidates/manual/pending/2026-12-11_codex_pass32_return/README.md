# Codex pass 32 return (filed 2026-12-11, account A)

Codex's hand-back for pass 32 (`pending/2026-12-10_codex_pass32/`, 216 rows), as the owner delivered it ("here is the hand back from codex.
it did as much as it could"). Its packet identity matches ours (SHA-256 986dc9c6...), and so does the row set.

This folder is a **screened text subset** of the archive: the top-level tables (STATUS, ROW_INDEX, NEW_NAMES, LABELS, DESCRIPTIVE,
NAME_CONFLICTS, REGISTRY_REMOVE, HANDOFF), `hdr/PATCHES.json`, every source / test / fixture ROW_INDEX names, the .md / .tsv notes of each
row's evidence folders, and the `respell/` units. Left out: objects, executables, zips, maps, asm listings, relocation dumps, logs and
diffs (the full archive stays in the coordinator's scratch). Three text files with hex runs were left out too (`FILED_SKIPPED.tsv`).

Codex's own count (START_HERE.md) is 210 primary matches (122 fully verified, 88 with checks open) and 6 differing. That count orders the work;
it is not a landing count. The coordinator regrades every row with repo tools before anything lands.
