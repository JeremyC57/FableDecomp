# R2 state (paused for the builders, 2026-12-24)
No process runs. All patches were made and every patched row was compiled at FullDecomp-C e6ac49d7db; all patches together also apply at 314169db22 (not compiled there).

## For a builder
KITS.tsv is in landing order. One patch per kit (patches/<kit>.patch, paths from the repo root, headers inside). Buildable at once: R2_PLAIN_1 to _6, then R2_HDR_1.
R2_PAIR_*: double constructors. 0041BE50, 006558CE and 0077BD70 are on the MAY list; for 00740340, 00743BE0, 008D81F0 and 004D6638 ask A.
R2_HELDA_*: ask A. R2_HELDC_*: rows C has claimed for other kits or lanes, the claim text stands in held_by.
R2_CHECK_1: not to be built; the reason stands at each COMPILED line of PLAN.tsv.
OWN_NAMES.tsv: every own name that changes, with its test. Tests were not compiled or edited; one that spells the old name must change in the kit.
VT_ACCEPT.tsv, USED_LEFT.tsv: wrong table slots and unequal copies that stood there before. DOUBLES.tsv: the shape per constructor.

## Next steps for the reader
1. The COMPILED lines: mostly one home or one landed caller whose text has to be written.
2. OPEN lines "looked at": the next form stands in the line. Partial texts: tmp/parked2.
3. OPEN lines "not looked at yet", targets with the most rows first.
4. Twenty random cases by hand; OWNER.tsv; descriptive_names lines for the best-guess names.
Tools (tools/): va.py (compile and judge rows), must2.py (rows that need each other), hneed.py (headers per row), kits.py, join.py. Do not import f14, f16, f17, f18: they write old texts again.
