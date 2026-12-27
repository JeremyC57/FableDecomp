# STATE_D2 (2026-12-27), newest section
- C_BANKFILE_1: LANDED (4f868dd7c4 has it).
- C_ANIMPHYS_1: 31 rows (26 + 00aa4990 00a86b10 00a86b30 00a86f60 00a870f0, landed thin rows of changed parents, text unchanged and NOT in in/.../src), 3 headers. Inputs in/C_ANIMPHYS_1, work ap/, README readme_animphys1.md. First build stopped at 00aa4990. NO new build before C's yes to the five. Then: ap/line.sh (BASEREF), calltgt.sh on the built objects, stagecheck.sh, tools/finkit.sh.
- C_INPUTCON_1: 17 rows, 5 headers, all trials clean on 60dfb38219. Inputs in/C_INPUTCON_1 (made by ic/fill.sh), work ic/, README readme_inputcon1.md. List sent; NO build before C's yes. Then BASEREF=... ic/line.sh.
- C_LEVELWAD_1: 3 rows (00414e30 is new: strong to pick-any, needs a claim and a MAY line). Inputs in/C_LEVELWAD_1 and all checks clean on 4f868dd7c4; README readme_levelwad1.md, work lw/. Build after the answer: BASEREF=4f868dd7c4 lw/line.sh.
- Next: C_GRAPHBANK_1 (after C_BANKFILE_1), C_FILEFONT_1, C_NAVSOUND_1. Plan and measurements: research/.
- Before each build: tools/thinof.sh COMMIT rows.txt (landed rows that include a source of the kit). They belong in the kit when their object changes; the builder does not say so for all of them.
- sd6b.py reads only rows with a text in in/KIT/src: put unchanged thin rows there for the check, take them out again before the build.
- Survey of used copies: research/USED_COPIES.tsv, all 33 read one by one (copies.py prints both sides, copies.out). 10 real, 9 that a link would miss a name for, 14 harmless; 28 still open at 4f868dd7c4.
- x5/t = trial tree: include of wt_gen plus the changed headers of C_INPUTCON_1; ap/t, ic/t link or copy.

# (older) C_BANKFILE_1 is built and pre-checked (2026-12-27); no full gate yet

- Kit: `codex_review/kits/C_BANKFILE_1` (work folder `lanes/CD2/b/C_BANKFILE_1`), 50 rows, 11 headers, 13 tables. Stage sha 34b95336ef, 108 files. Base e340949079. README: GATEDSHA is still open.
- Results: build 50 of 50; pre-check PASS; step 4 53/53; 4c 244 references, 0 BAD; 4d 0 differ; step 6 47 OK, 3 BETTER; 6b 0 clashes; 7b OK; tests 50, 0 not PASS; calltgt on the built objects NEW 0.
- The first pre-check stopped at the tracker: the build predicted agree_std for 0057988c, the kit's DESCRIPTIVE line makes it agree_descriptive. The line of EXPECTED_MOVES.tsv was corrected by hand in both folders. A NEW BUILD writes the old line again: correct it again.
- in/C_BANKFILE_1/src holds no 009d47a0 and no 009d81a0 on purpose (text unchanged). fill_b.py brings them back: remove them.
- Repeat: `bk/line.sh` (build, chain, pre-check, under build.lock), `bk/pre.sh` (pre-check alone), then `tools/finkit.sh C_BANKFILE_1 readme_bankfile1.md`. bk/t (trial tree) is removed; make it again before a trial.
- Copies (C reader of 5,006 bytes): stagecheck READ ALL 48 (the stage has 48 row sources), all 50 built objects READ ALL 50; one used copy differs, 00502170, as at HEAD.
- Open: 00502170 calls its own stand-in for 00501d30 (at HEAD too).
- Next, only when asked: second family. Tables 0129c8cc 0129c888 0129c878 0129ce94 0129ce7c 0129dc50 0129dc24 0129d3a4 0129dc5c, the rest of 0129c82c in 00a2d650 and 009febc0; slot homes 00a01800 009ff8b0 009fd990 00a009a0 00a437b0 00a42a80 00a42fb0.

---- older ----
# D2: C_BANKFILE_1 (2026-12-27), newest section
- State: 49 rows drafted, single trials equal; step 4 sent to main; NO build before C's answer.
- Folder bk/: src/ (drafts; most written by mkhomes.py), hdr/engine (written by mkhdr.py from HEAD's text and cb1/), names.tsv (names.py), out/try.tsv (results), out/MEASURE.txt (all tables of RESTART_ENGINE at HEAD).
- Tools in bk/: try.sh ROW.. (trial), cal.py (callers with the bound name), sl.py / cmpv.py (slots of Fable.exe against both PDBs), od.py (functions of an object), selc.py (selection before and after), meas.py + summ.py (measure rows), off.sh (header comparison, switches off), cc.sh (one compile).
- A thin row whose include path does not exist makes cl hang: check the path first.
- Next: off.log, whole trial, clash check, tests, then hand back. Second kit: graphic and mesh banks.

# D2: resume page (2026-12-25, end of the work on this machine)

- C_CTCTAB_2: landed.
- C_CTCTAB_6: BUILT and pre-check PASS at 537337f1fd, 77 rows, stage sha 09f423b6e3b1e16314eaeae66efc453fdb2ace02; waits for the full gate. README token open: GATEDSHA. Rebuild: d6/line.sh, then tools/finkit.sh C_CTCTAB_6 readme_ctab6b.md.
- Everything else: closing/ (drafts, RELEASE.tsv, OPEN.md).


## C_CTCTAB_2: BUILT at 1e7dee9a42, pre-check PASS at be1a336baa, 59 rows, stage sha 99e99a860072dd36c52a8c961b12675d5d5dc0e7; no full gate, waits for the coordinator
- Kit: $S/codex_review/kits/C_CTCTAB_2. Pre-check PASS, all short checks done (numbers in reports 5 and 6). README token open: GATEDSHA.
- Left out: 007783d0 (d2/LEFT.tsv, d2/gone): thin row of 007744a0 would bring a new strong copy of GetDef<CThingBaseDef>; slot 0 of 0x0126A94C open.
- Known debt: 007f98e0 used stand-in body of GetSubDef, as at HEAD.
- A rebuild is d2/line.sh (it repeats expect.py and OPEN_CALLERS.tsv), then finkit.sh; d2/retired.sh looks for landed users of retired names.

## Drafts kept for other kits (d2/src, d2/hdr)
- C_CTCPHYS_1: 006b0730 006b14d0 006b14f0 006b0150 006b1450 006afbf0 006af790; open there: slot 91 (00880800, 008803e0 and its callers 00880510 00880730), caller 00723450.
- C_CTCLIST_1: 004ddaed 004e0122 004ded6f 004e1261, CTCThingOwner.h, CTCParticleAttachmentTracker.h.

C_CTCTAB_6 corrected (destructor of CTCCameraPointShapeActivationBase protected), built at 537337f1fd, sha 09f423b6e3b1e16314eaeae66efc453fdb2ace02; the earlier kit (cfe748b4e3) is keep_C_CTCTAB_6_cfe748b4e3. No full gate run on the new one.
