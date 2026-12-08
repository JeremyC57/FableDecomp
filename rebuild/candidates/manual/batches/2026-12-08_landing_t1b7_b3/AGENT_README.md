# T1B7 b3: 0x00DC0FF0 NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges (new row, 1915 B). Supersedes pending/2026-12-08_t1b6_held/b3.

Oracle `T1B7_b3` ($S/batch/T1B7_b3_oracle.tsv), prefix T1B7_, run name b3. Independent of every other batch; no header touched; no
TABLE_CHANGES line; EXPECTED_MOVES none -> agree_pdb (two-PDB leaf). Not in UNMATCHED_ROWS.tsv.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH, test PASS (`00dc0ff0_TEST PASS`), EQ 1915 / 1915, no WARN (vland.log).
- Change from T1B6's text: two existing per-TU opt-ins, as landed 0x00D32630: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (ReleaseData<STB>
  copy now EQ 53 at 0x007E70E0; it was NEQ, identical to 0x00D6D670 / 0x00D8BCD0's HEAD copies, symeq 0cdfd1dc51da) and
  FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (leaf calls _M_erase 0x00CD344A out of line as retail; the NEQ _M_erase / ~pair copies are gone).
  Leaf EQ 1915 with and without both (probes/RESULTS.tsv: base v graded).

## Pick-any, EXTRA_RULES 2026-11-24: all four conditions hold
(The two remaining NEQ copies are not leaf-referenced and bound at HEAD, so the 2026-11-21 "debt, queued" case already covers them; the
11-24 proof is given in full anyway.)
1. **Same copy already landed.** logs/SYMEQ.txt on the graded lvw object: `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (25 v 66 at
   0x006E7B80) symeq 7e8ec4a9cd4b = HEAD copies of 0x00D321C0, 0x00D32630, 0x00D62480, 0x00D6D670, 0x00D8BCD0 (0x00D647F0 emits none);
   `?clear@?$_Rb_tree<CCharString,pair<const CCharString,STB>,...>` (51 v 41 at 0x00CD3699) symeq 2ee94e55a56a = 0x00D321C0, 0x00D32630,
   0x00D647F0, 0x00D6D670, 0x00D8BCD0. COMDAT selection Any, same section sizes (25 / 51) in every object. Emitters compiled from the
   worktree HEAD sources with an empty overlay.
2. **No fix on record.** probes/RESULTS.tsv: every copy-EQ / copy-free text moves this leaf (v 1915): declared-only
   ~CCountedPointer<MovieBase> dropped 1973; MOVIEBASE_OUTOFLINE_DTOR 1895; NF343's M (inline body at row end) 1973; TREE_CLEAR_OUTOFLINE 1877;
   TREE_DTOR_DECL_ONLY 1861; MAP_DTOR_DECL_ONLY 1861. Same causes as T1B5 b1 (NF343 group 2; the map-dtor expansion).
3. **Nothing else.** pk_all (logs/pk_all_00dc0ff0.tsv): 15 EQ / 2 NEQ / 22 NOADDR; pickany_vs_retail (logs/pickany_vs_retail.txt): 12 EQ,
   2 NEQ (the two above, both "not referenced by the leaf"). The leaf's own relocations name neither copy.
4. **Booked.** The row carries a `// Pick-any:` note; T3_PROPOSED.tsv adds 0x00DC0FF0 to the nf340 0x006E7B80 emitters and to the
   t1b5_b1 0x00CD3699 line.
Link order: 0x00DC0FF0 sits after both owners and after 0x00D321C0 / 0x00D32630 / 0x00D6D670 / 0x00D8BCD0, whose copies are identical, so
the copy the linker keeps cannot change.
- ppcheck (worktree v main repo include): same for the source and the test.
