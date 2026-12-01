# Coordinator session kit (saved 2026-12-01 from the coordinator's scratchpad)

Helpers the naming coordinator used around `land_all.sh`. Paths inside them may name the old scratchpad (`$S/...`); pass your own `$S`.
- `precheck.py <L> <runs...>`: pre-landing checks on staged batches (incl. relabel.tsv format: 8-hex, 3 columns, no `::`, no header).
- `pullrow.py <L> RUN:addr <dropaddrs>`: pull one row from a staged batch (run once per address; duplicate run keys collapse).
- `resume_template.sh`: replays land_check post stages (tracker / pk / witness) by hand when land_all stops mid-way.
- `inc.sh`: includer before/after object sample for a header landing (pair with `objeq.sh`; require SYMS_EQUAL / SECTIONS_EQUAL).
- `mk_nf568.py`, `mk_hp35.py`: brief + POOL generators for a naming agent and a header agent (templates).
- `records.py`: template for appending a hand-back's rulings / HOLDS / HEADER_QUEUE lines.
