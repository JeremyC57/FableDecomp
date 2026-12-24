# R1 state: paused 2026-12-24 (two readers, two builders). No process runs.
- tree/ = private git copy of 56cd0826ed (tag base), NE4's six kits and B_LIBPK_1 on top; tag BASE3 = that text without my steps (BASE2 plus files taken over later); HEAD = my text, all committed.
- One source for all lists: `python3 handw.py; python3 work/stale.py; python3 plan.py; python3 work/basis.py; python3 work/block.py; python3 work/off.py` (about 4 minutes, no compile). Answers by hand go to hand_src.py.
- PLAN.tsv, PLAN_2.tsv, ... = all 1,853 lines. KITS.tsv = order. patches/ against 56cd0826ed plus the kits in must_land_first. blocks/ = lines for descriptive_names.tsv. OWNER.tsv = questions.
- drafts/ = texts of the unfinished rows (009e3820 and 007e7e40 were equal once; the others were not) and nl11.py, the edit script that made them.

## Next steps
1. The 16 OPEN and 4 HAND lines: hand.tsv has the question or the next shape for each.
2. Compile again what is stale (work/stale.json, 1,019 rows of the kits): `python3 batch.py <rows>`, at most 3 compiles at a time, each cl with a time limit.
3. Includers of the changed headers against tree/: `python3 incl.py <commit>`; not run since the commits after LIBUSE_4 (5ec842d6). Unwind rows 01215180, 012151a0, 01215820, 01215910, 01215960, 01215972-012159e9.
4. Used copies against r2/R5/USED_COPIES/USED_UNEQUAL_01..04.tsv, result in chk_copies.json; class tables slot by slot in chk_tables.json; tests in chk_tests.json (row -> "ok" or text). plan.py turns COMPILED into READY when all three say ok.
5. Move tree/ once to the present FullDecomp-C (work/fdc_changed2.txt: 34 engine headers, 3 row files changed in both).
6. SDK family: RC2/SDK_NAME_FIXES.tsv (190) + SDK_NAMES.tsv (108, 79 of them in RC2) + the CXD_C8 sound decisions that have not landed; keep "ambiguous" and "link_breaking_group"; basis "GameCODA SDK 2.10, bytes equal". Still by class name in the library: CEAXManager rows (00c4e350 e380 e3c0 e730 ea30 eed0 f600 51a00 52980) to CCodaEAX, 00c5e050 to CSalKsPin, 00c3d970 to ??0CCoda3DSource@@QAE@XZ.
7. Small library points not on a line of the list: PKCThread_00c14560/_00c14630 to PKCThread; _Xlen() const at 00c14080, 00c14270; argument order at 00c0b420; local class at 00c45070.
