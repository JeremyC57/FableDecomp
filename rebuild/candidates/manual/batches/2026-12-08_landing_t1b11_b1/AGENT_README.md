# T1B11 b1: 0x00E06440 NScript::CQ_TraderEscortScript::WatchForMissionRules (new row, 4596 B)

Oracle `T1B11_b1` ($S/batch/T1B11_b1_oracle.tsv), prefix T1B11_, run name b1. Independent of every other batch; no header touched; no
TABLE_CHANGES line; EXPECTED_MOVES `- -> agree_pdb` (two-PDB leaf, bound at HEAD by the witness 0x00E00DB0). Not in UNMATCHED_ROWS.tsv.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH, test PASS (`00e06440_TEST PASS`), no WARN (vland.log).
  relsym 0 problems (logs/RELSYM.txt); ppcheck same for source and test against $W and the main checkout (logs/PPCHECK.txt).
- Form: plain C++, no inline device, no flags. Generated-script form; the main loop in the generated FOR form `if (false) {} else for (;;)`.
  Cut-scene blocks: movie + StartMovieSequence + CWideScreenMagicPauseEntities (FORCEINLINE_CTOR opt-in, as same-TU 0x00E07640).
  ~CCountedPointer<MovieBase> declared only (existing FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50): retail's expanded intro movie dtor calls
  0x006E7AB0. probes/RESULTS.tsv lists the shapes measured (sources in $A/src/e06440/, $A/probes/).
- Existing per-TU opt-ins: CCOUNTEDPOINTER_RELEASEDATA, STLP_TREE_MERASE_DECL_ONLY, STLP_MAP_DTOR_DECL_ONLY, STLP_TREE_DTOR_DECL_ONLY
  (5 NEQ copies -> 2; leaf EQ with and without).
- Inferred (DEBT): `IsRegionLoaded("BarrowFields") != false` (retail `test al,al ; setne bl`) and `if (!end_trader.IsAlive() && !EndStarted)`.

## Pick-any, EXTRA_RULES 2026-11-24 (~MovieBase 0x006E7B80, leaf-referenced)
1. Same copy already landed: symeq 7e8ec4a9cd4b = 0x00D32630 / 0x00D6D670 recompiled from $W HEAD (logs/SYMEQ_HEAD.txt) and T1B7's
   emitters (logs/PKPROOF.txt); COMDAT select Any, 25 B in all (logs/COMDATSEL.txt).
2. No fix on record: probes hp1 (copy EQ 66) / hp2 / hp3 (no copy) all move the leaf to 4580 (probes/RESULTS.tsv).
3. Nothing else leaf-called differs: pk_all 16 EQ / 2 NEQ / 40 NOADDR; pickany_vs_retail 14 EQ / 2 NEQ. The other NEQ is
   ??8?$CBasicString@D 0x004115A0 (20 v 88): not leaf-referenced, not reachable, bound at HEAD; identical (symeq dbd51c5863f0) to the copy of the
   landed same-TU row 0x00E07640: the 2026-11-21 debt case.
4. Booked: `// Pick-any:` note in the row; T3_PROPOSED.tsv (both copies).
