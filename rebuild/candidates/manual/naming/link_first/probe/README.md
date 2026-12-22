# Link probe data (2026-12-18 to 2026-12-22)

Outputs of the full-link probes that the link-first queue (`../LINK_BREAKING_OPEN.part*.tsv`) was built from. Write-up: `docs/journal/2026-12/2026-12-18_full_link_probe.md`.

- `link_probe/`: first probe (2026-12-18). It has `REPORT.md`, unresolved externals before and after the alias table, duplicates (LNK4006), wrong bindings, the v2 alias response file, and summaries.
- `link_probe2/`: the current probe (2026-12-22, snapshot 60702875d4, all 55,599 objects compiled again, 0 failures, census stale 0). It holds the coff-only analysis: unresolved, wrong bindings, duplicates, the alias table and dropped aliases, the vftable alias table, the summary. `for_account_B.tsv` is the part of the findings whose rows account B has claimed, plus the 106 anonymous-namespace names with several candidates. Earlier numbers (2026-12-19, c5f33c0efc) are in the git history of these files. The queue refresh `d74c788952` was cut from the 2026-12-19 probe.

The real linker run of the current probe ended 2026-12-22 13:31 (rc 0, 11,760 s, 3,271 duplicate names reported). It leaves exactly the names the coff-only count predicts, less 7 GUIDs from `uuid.lib`; all but 3 of 10,313 aliases sit at their target's address in the map; the first object in the response file always supplies the kept copy (47,347 names).

Anonymous-namespace names (`?A0x...`): `analyze.py` now picks the definition by the retail address the referencing row binds (proposed by account B, 2026-12-22). 349 of 474 get an alias (205 before); 125 stay open, 121 of them have no definition anywhere, mostly data. The real link of 2026-12-22 still used the earlier table.

| | 2026-12-19 | 2026-12-22 |
|---|---|---|
| unique unresolved names (before the alias table) | 16,957 | 16,008 |
| of them spelled differently at caller and definition | 8,529 | 7,771 |
| functions with no code | 5 | 0 |
| data with no definition (.data / .rdata) | 1,348 / 270 | 1,337 / 268 |
| one strong name, several addresses | 384 | 198 |
| one strong name, several objects, one address | 2,940 | 2,907 |
| wrong bindings, unique pairs (without copies that differ) | 2,516 | 1,864 |
| alias table lines | 8,659 | 8,065 (7,921 before the change below) |
| unresolved after the old alias tables and six libraries, real linker | 5,707 | 5,318 |

- `link_chunk/`: the earlier link-chunk classification (CLASSIFY, PROVE_D2, DUPCHECK, D2/D3 copies, decision plans and per-producer handoff lists). See its `REPORT.md`.

Large files are split into `NAME.partN.ext` (kept under 400 KB); join them with `cat NAME.part*.ext`.
Not committed, because they are regenerable or too big: compiled objects (`obj/`, 340 MB), `coff.tsv` (148 MB), `rows.tsv`/`self.tsv` (rewritten by the tools), and the census JSON caches.

Regenerate: tools in `tools/decomp_pipeline/linux_lane/lane_tools/link_first/probe/`. `run.sh` runs build_objs.py (compile every row with its catalog toolset), coffscan.py, mk_coffonly.py, analyze.py, then vft_alias.py. It needs `LP` (output dir), `FABLE_ROOT` (a clean worktree), the Wine VC7.1 env from `docs/BUILDING.md`, and `CENSUS` (census cache). The `link_chunk/` tools are in that folder's `link_chunk/` subdir.
