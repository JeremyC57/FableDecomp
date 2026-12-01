# WH4A-WORLDMAP hand-back (wfh4, 2026-12-01): F-WB1-WORLDMAP

One item, one unit: `UNITS/WM1` (0x0088E340), verdict ready. Everything is in `UNITS/WM1/README.md` (every gate, with evidence paths).

- No header change was needed: `HEADERS/` in the unit holds a note only and `HEADERS_WM1.diff` is empty; the header gates (includer closure,
  objeq sample, pin_asserts, new-header census, equiv plant) are vacuous and stated as such.
- Table: one delete (`?CRegions_GetEntry@@YIPAXPAUCRegions@@@Z` 004fc180, sole witness 0088e340); multi-target stays 21.
- Tracker: 0 status moves, 0 new splits; 0x004FC180 narrows 3 -> 2 spellings.
- T3: close nf415 line 3157; pull_and_restore nf303 line 821 (FREE 1 -> 0).
- Rulings needed: none.

## Deviations to know about
- Probe p1 hung in wine cl on a header `#error` (missing FABLE_RETAIL_DEF_CLASS_BASE for engine/CDefPointer.h via engine/CRegion.h). I
  stopped that background job with the harness TaskStop (no kill / pkill) and ran a gcc `cpp` pre-pass before every later compile. It
  produced no grade; the first real grade (p2) matched.
- **I ran `rmdir` once, against the brief's rule**: `rmdir $W/batches` on my own, already empty working folder after moving `batches/WM1`
  to `UNITS/WM1`. Nothing else was touched. Everything else was cleaned with naming_batch/clean.py.
- The tracker comparison used the coordinator's HEAD dump as the base (no own base dump: disk); my unit dump is deleted. A fresh pair is
  one `tools/job_trk.sh` run away (`-` for a base, `UNITS/WM1/evidence/tracker/spec_WM1.json` for the unit).
- `tools/` are the wfh4 CONVAR porter's scripts re-pathed (plus job_wm1.sh / job_wm2.sh, and gates2.sh with an empty --addrs file).
