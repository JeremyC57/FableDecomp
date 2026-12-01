# wfm2 (2026-12-01): make matched parked rows ready to land as NEW rows

Owner order (2026-12-01): rows that match retail but are not landed get fixed. A batch grade found 57 parked rows whose saved draft
grades RELOCATION_MATCH; 19 of them also pass the stock strict grade and show no blocking pick-any copy. Your pool holds some of the 19.
Your job is to decide, per row, whether it can land as it stands, fix what is small, and hand back a landable folder. The coordinator
lands; you never do.

## Read first
- `CLAUDE.md` (byte purity, names, shared headers), `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` (new-row
  rules), `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (gates, operations), `docs/pipeline/ASM_RULES.md` if `volatile` shows.
- Ruling R-LINKORDER-1 at the top of `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md` (it covers 0x009F3DA0's `??_GCSurface`).
- Inventory: `rebuild/candidates/manual/pending/2026-12-01_wfm1_matches/` (README, MATCHES.tsv, SELF_CHECK.tsv,
  REGRADE_HEAD_41c94ca75c.tsv, PK_STRICT_CLEAN_21.tsv, `rows/<addr>/<addr>.cpp` + `<addr>_test.cpp`).
- Your pool: `POOL_<n>.tsv` in this folder (address, leaf, PDB sets, test kind, the 2026-11-28 audit blocker and what clears it,
  pk counts). The audit blocker is a lead from an older HEAD: check it, do not assume it still holds or that it is gone.
  The draft's original folder (path in MATCHES.tsv column 2) often has NOTES / ESCALATE / LOG files that explain the hold: read them.

## Shell and limits
- Every shell: `export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh;
  cd /home/user/FableDecomp; export PYTHONDONTWRITEBYTECODE=1`. env.sh changes directory: write with absolute paths.
- Write only inside `$S/w22/wfm2/P<n>/`. Never write in the repo. Never run git in any form or read `.git/`. Never rm, sleep, pkill or
  kill. No `__asm` / `naked` / `_emit`. Every grade under `timeout 900`, one compile job at a time (4 CPUs are shared).
- If `$S/LANDING_IN_PROGRESS` exists, do reading work and re-check before each grade; grades taken during a landing do not count.
- Run Python on anything outside the repo with `-I`. No retail bytes, hex dumps or oracle.tsv content in any file you hand back.

## Per row
1. **Copy** the draft and test into `P<n>/rows/<addr>.cpp` and `P<n>/tests/<addr>_test.cpp`. Edit only your copies.
2. **Grade** with the stock grader, non-strict and strict (`LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1
   LANDVERIFY_STRICT_RELOCS=1`): `timeout 900 python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py <payload> <oracle>` with
   `LANDVERIFY_WORK` set inside your folder (no `--land`). Build the payload and oracle the way
   `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/mk_recheck_payload.py` does (the oracle stays in your `work/`, never in the
   hand-back). Both grades must be RELOCATION_MATCH or MATCH with the test PASS, after every edit.
3. **Names.** `// Leaf:` must be the row's full self and a symbol the object defines. Check the self, every callee and every global the
   object references against the three PDB name sets (`ghidra_out/egor_pdb_names.tsv`, `fablewin_pdb_names.tsv`,
   `egod_carved_names.tsv`), `rebuild/oracles/reloc_bindings.tsv` and `self_symbols.tsv`. A name in one PDB set counts as proven. A self in
   no PDB set needs a line for `rebuild/oracles/descriptive_names.tsv` (address, symbol, basis, note) in your DESCRIPTIVE.tsv. Run
   `tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py` on the row and report its result. No `Unproven` / `VirtualNN_<addr>` names.
4. **Source form.** Model `this` and other classes with `engine/<Class>.h` where a header exists; a row-local model of a class that has a
   header needs a checkable reason. No row-local model built to dodge a missing declaration: write the declaration needed in
   FOLLOWUPS.tsv instead and hold the row. `volatile` only with a `// Retail-volatile:` line.
5. **Test.** The test must exercise the function's behaviour, not just print PASS. A placeholder or a test that only models everything
   locally and never calls the row is a finding: write a real one if it is small, else hold with the reason.
6. **Pick-any copies.** `python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py <obj> <addr> --leaf=<self>
   --row-length=<n> --tsv` on the strict object. Leaf-referenced NEQ: hold. A gained `reach y` copy must read EQ (use `--addrs`).
   NEQ at a table address with `leafref n / reach n`: hold (NF559-1), unless R-LINKORDER-1's four conditions are all shown, or a landed
   row's HEAD object already carries the identical NEQ copy (then it is debt: name that row).
7. **Definer link.** Does the object define, as a strong (non-COMDAT) symbol, anything a landed row also defines? Check with
   `llvm-nm` / `llvm-readobj` on your object against `rebuild/oracles/self_symbols.tsv` and landed `// Leaf:` lines. A strong duplicate
   is a hold.
8. **Verdict** per row in VERDICTS.tsv: `ready` (all of the above shown), or `held` with the single blocking reason and the route that
   clears it (header opt-in, owner unit, naming port, ruling needed).

## Hand back (in `P<n>/`)
- `rows/`, `tests/`, VERDICTS.tsv (address, verdict, self, reason, route), GATES.md (per row: the grades, name_gate, pk summary,
  definer result, what you changed and why), DESCRIPTIVE.tsv, DEBT.tsv (address, debt, note), FOLLOWUPS.tsv, RULINGS_NEEDED.tsv,
  CATALOG.tsv (address, module, name: the catalog label the row should carry, class and method in PDB spelling).
- Return a short summary as your final text: rows ready, rows held with reasons, rulings needed.
