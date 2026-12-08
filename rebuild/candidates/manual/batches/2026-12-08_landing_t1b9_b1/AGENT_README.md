# T1B9 b1: 0x00DD03D0 NScript::CQ_OrchardFarmRaidScript::ProcessGameRulesEvil (new row, 2777 B)

Oracle `T1B9_b1` ($S/batch/T1B9_b1_oracle.tsv), prefix T1B9_, run name b1. Independent of every other batch; no header touched; no
TABLE_CHANGES line; EXPECTED_MOVES `- -> agree_pdb` (two-PDB leaf, bound at HEAD by the witness Main 0x00DCC770). Not in UNMATCHED_ROWS.tsv.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH, test PASS (`00dd03d0_TEST PASS`), no WARN (vland.log).
  relsym 0 problems (logs/RELSYM.txt); ppcheck same for source and test (logs/PPCHECK.txt).
- Form: plain C++, no inline device, no flags. The endless loop is the generated FOR form `if (false) {} else for (;; Game->NewScriptFrame())`
  (GOTCHAS T1B8 line; landed 0x00D20A40 / 0x00CFF110); with a plain `for` VC7.1 expands ~CScriptGameResourceObjectMovieBase at the whisper
  cut-scene's normal exit (2793 v 2777). The `for (;; NewScriptFrame()) { if (terminating) return; ... }` shape itself is what puts the outro's
  ctor / dtor expansions where retail has them (2729 with the checks written before the loop and at its foot). probes/RESULTS.tsv lists the
  24 shapes measured (sources in $A/src/dd03d0/ and $A/probes/).
- Cut-scene blocks as the landed same-class sibling DoCutsceneIfRequired 0x00DCFA60: cast map (ctor declared only, ~map through
  FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY; retail calls 0x00CDBF70 / 0x00CDBFB0), movie, CWideScreenMagicPauseEntities (FORCEINLINE_CTOR opt-in;
  the terminate exits inside the whisper cut-scene run its inline dtor: retail pads 0x00DD0B11 / 0x00DD0B1F).
- Existing per-TU opt-ins (no header change): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (as 0x00D32630 /
  0x00DC0FF0), FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY + FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (fable_map.h NF178b's cast-map users). They take the
  object from 5 NEQ copies to 1; the leaf is EQ 2777 with and without all four (probes v14, v17, p7).

## Pick-any, EXTRA_RULES 2026-11-24 (~MovieBase 0x006E7B80, leaf-referenced: the whisper cut-scene's exits call it)
1. **Same copy already landed.** logs/PKPROOF.txt on the graded lvw object: `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (25 v 66) symeq
   7e8ec4a9cd4b = T1B7's emitter objects of 0x00D321C0, 0x00D32630, 0x00D62480, 0x00D6D670, 0x00D8BCD0, and (logs/SYMEQ_HEAD.txt) =
   0x00D6D670 and 0x00D32630 recompiled now from this worktree's HEAD with an empty overlay ($A/emit). COMDAT select Any, 25 B in all
   (logs/COMDATSEL.txt). First use of the rule (0x00ED8680) is the same copy.
2. **No fix on record.** probes/RESULTS.tsv p2 / p3 / p8: MOVIEBASE_OUTOFLINE_DTOR 2761, the declared-only ~CCountedPointer<MovieBase>
   dropped 2761, NF343's M 2761 (v 2777; M makes the copy EQ but moves the leaf). Same cause as NF343 group 2 / T1B5 b1 / T1B7 b3.
3. **Nothing else.** pk_all (logs/pk_00dd03d0.tsv): 13 EQ / 1 NEQ / 11 NOADDR; pickany_vs_retail (logs/pvr_00dd03d0.txt): 11 EQ, 1 NEQ
   (this copy). No other copy differs.
4. **Booked.** The row carries a `// Pick-any:` note; T3_PROPOSED.tsv adds 0x00DD03D0 to the nf340 0x006E7B80 line.
Link order: 0x00DD03D0 sits after every listed emitter, whose copies are identical, so the copy the linker keeps cannot change.

reloc_bindings: 0 lines added / deleted / respelt.
