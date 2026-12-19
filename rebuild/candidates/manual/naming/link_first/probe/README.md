# Link probe data (2026-12-18/19)

Outputs of the full-link probes that the link-first queue (`../LINK_BREAKING_OPEN.part*.tsv`) was built from. Write-up: `docs/journal/2026-12/2026-12-18_full_link_probe.md`.

- `link_probe/`: first probe (2026-12-18). It has `REPORT.md`, unresolved externals before and after the alias table, duplicates (LNK4006), wrong bindings, the v2 alias response file, and summaries.
- `link_probe2/`: the probe caught up at c5f33c0efc (1,593 rows recompiled, 0 failures). It holds the coff-only analysis: unresolved, wrong bindings, duplicates, the alias table and dropped aliases, the vftable alias table, and the run logs. The queue refresh `d74c788952` was cut from it.
- `link_chunk/`: the earlier link-chunk classification (CLASSIFY, PROVE_D2, DUPCHECK, D2/D3 copies, decision plans and per-producer handoff lists). See its `REPORT.md`.

Large files are split into `NAME.partN.ext` (kept under 400 KB); join them with `cat NAME.part*.ext`.
Not committed, because they are regenerable or too big: compiled objects (`obj/`, 340 MB), `coff.tsv` (148 MB), `rows.tsv`/`self.tsv` (rewritten by the tools), and the census JSON caches.

Regenerate: tools in `tools/decomp_pipeline/linux_lane/lane_tools/link_first/probe/`. `run.sh` runs build_objs.py (compile every row with its catalog toolset), coffscan.py, mk_coffonly.py, analyze.py, then vft_alias.py. It needs `LP` (output dir), `FABLE_ROOT` (a clean worktree), the Wine VC7.1 env from `docs/BUILDING.md`, and `CENSUS` (census cache). The `link_chunk/` tools are in that folder's `link_chunk/` subdir.
