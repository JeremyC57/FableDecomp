# Coordinator session kit (saved 2026-12-01 from the coordinator's scratchpad)

Helpers the naming coordinator used around `land_all.sh`. Paths inside them may name the old scratchpad (`$S/...`); pass your own `$S`.
- `precheck.py <L> <runs...>`: pre-landing checks on staged batches (incl. relabel.tsv format: 8-hex, 3 columns, no `::`, no header).
- `pullrow.py <L> RUN:addr <dropaddrs>`: pull one row from a staged batch (run once per address; duplicate run keys collapse).
- `resume_template.sh`: replays land_check post stages (tracker / pk / witness) by hand when land_all stops mid-way.
- `inc.sh`: includer before/after object sample for a header landing (pair with `objeq.sh`; require SYMS_EQUAL / SECTIONS_EQUAL).
- `mk_nf568.py`, `mk_hp35.py`: brief + POOL generators for a naming agent and a header agent (templates).
- `records.py`: template for appending a hand-back's rulings / HOLDS / HEADER_QUEUE lines.

## Added 2026-12-08 (the BEH / DEF two-lane coordinator, w23)

Run everything from the repo root (or set W=<repo>) after `source $S/wine/env.sh`. A landing lives in `$L` (scratch), one subdirectory per staged run.
- `run_template.sh`: land_check for respell / port runs: pre (stops on FAIL or held), relabels, land, one tracker post against
  `$L/EXPECTED_ALL.tsv` (columns `address old new run`; a table line binding a vftable adds a None → agree_pdb move), then pk + witness
  per run. `S=.. L=.. R="u1 u2" CLAIM=BEH66 TAG=beh66 DATE=2026-12-08 bash run_template.sh 2>&1 | tee $L/run.log`.
  Hooks go before the `wc -l < $L/EXPECTED_ALL.tsv` line: `t3_restore.py`, `desc_remove.py`, `desc_add.py`.
- `batch_template.sh`: the R56-2 new-row recipe (manifest line, fixmove / keypayload, `vland --land` strict, self_symbols, table lines,
  objcheck9, bindings_multi_check). Build each run's oracle first: copy `rows.tsv` into `$L/ob/<P><run>/` and run
  `chunk_pool/oracle_from_exe.py rows.tsv` there (writes `$S/batch/<P><run>_oracle.tsv`). `S=.. L=.. P=x RUNS="n1 n2" bash batch_template.sh`.
- `mk_recheck_addrs.py <out> a1,a2,..`: a `vland --recheck-landed` payload + oracle for landed rows. The object-level gate for a new binding:
  compile every landed definer of the spelling, pk_all them with the landed bindings, and allow only RETAIL_DISCARDED NEQs.
- `slotscreen.py SLOT_TABLE_CHANGES.tsv OUT_ok.tsv`: keeps a derived slot line only if its spelling has no other landed self / binding.
- `ppid.py OVERLAY_DIR Header.h..`: preprocess identity of every landed includer (direct + one header level) with and without a header
  overlay: the Q53-3 includer proof for an add-only header opt-in.
- `vtmi.py` / `vtnortti.py`: vtgate2 variants (MI vftable from its reloc_bindings line; no-RTTI fallback). vtgate2 stays the gate;
  for a class with no RTTI (where vtgate2 reports BAD only for that reason) R56-1 accepts a clean vtnortti read instead (BEH66 nDC).
- `t3_restore.py <L>`: puts back T3_PORT_QUEUE lines set aside in `<L>/aside.json` for a land (R47-2 / R58-2), byte-identical.
- Known traps: land_check does not update catalog CompilerFlags (edit `rebuild/build_candidates.ps1` by hand, BOM kept); a full
  `build_data_vas.py` regen rewrites ~600 lines (apply only the landing's own); see `docs/pipeline/GOTCHAS.md`.
