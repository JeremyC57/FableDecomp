# T1B5 batch b1: 0x00D32630 NScript::CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher (656 B)
Supersedes `pending/2026-12-08_t1b4_b3_held` (T1B4's b3). 1 row, RELOCATION_MATCH + test PASS, strict headers + strict leaf, oracle
`T1B5_b1` (`$S/batch/T1B5_b1_oracle.tsv`). Independent of every run; no header touched; no TABLE_CHANGES line.

## Change from T1B4's b3
Two existing per-TU opt-ins, leaf EQ 656 with and without them (probes/RESULTS.tsv):
- `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` (the owner row 0x007E70E0's own form): the ReleaseData<STB> copy, reached through the EQ
  ??4CCountedPointer<STB> copy (0x008AB1E0), is now EQ 53 at 0x007E70E0 (object-identical to the owner row's, symeq 9f0e4646c426).
  (The other way out, declaring CCountedPointer<STB>::operator= only as 0x00D321C0 does, makes ??4STB 0x008ABD10 NEQ 33 v 80: rejected.)
- `FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY` (NF178b, as the 34 cast-map rows, e.g. 0x00D29DB0): the leaf calls _M_erase 0x00CD344A
  out of line as retail does, bound in reloc_bindings under the same STLport spelling (logs/RELSYM.txt). The object no longer emits
  the NEQ _M_erase / ~pair copies (nor the _Destroy / ??_G pair helpers; logs/COMDAT_DIFF_vs_T1B4.txt).

## Pick-any (EXTRA_RULES 2026-11-24, identical-HEAD-copy exception): all four conditions
Both checkers on the graded object (logs/pk_all_00d32630.tsv: EQ 12, NEQ 2, NOADDR 20; logs/pickany_vs_retail.txt):
1. **Same copy already landed.** The one leaf-called NEQ copy, `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (25 v 66 at 0x006E7B80),
   is object-identical to the HEAD copies of landed 0x00D321C0 (same compiland) and 0x00D62480: symeq 7e8ec4a9cd4b (instructions +
   relocation symbols), COMDAT select-any, 25 B (logs/SYMEQ.txt).
2. **No fix on record.** probes/: D (declared-only ~CCountedPointer<MovieBase> dropped): copy EQ 66, leaf 621 v 656; O
   (FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR): leaf 621; M (NF343's: inline declaration + 53-byte body at row end):
   copy EQ 66 and 0x006E7AB0 EQ 53, leaf 621. Same cause as NF343 group 2 (decl-only CCountedPointer<MovieBase> dtor, 134 landed sources).
3. **Nothing else.** Every other leaf-called copy is EQ under both checkers. The only other NEQ copy, `_Rb_tree<CCharString,STB>::clear`
   (51 v 41 at 0x00CD3699), is not leaf-called, bound at HEAD, and object-identical to 0x00D321C0's (symeq 2ee94e55a56a): debt (11-21 rule).
   Copy-free texts for it move the leaf (TREE_CLEAR_OUTOFLINE 658, TREE_DTOR_DECL_ONLY 616, MAP_DTOR_DECL_ONLY 592 v 656).
4. **Booked.** The row carries a `// Pick-any:` note; T3_PROPOSED.tsv adds 0x00D32630 to the nf340 0x006E7B80 emitters and opens a
   debt line for the clear copy 0x00CD3699 (emitters 0x00D321C0, 0x00D32630; T3_PORT_QUEUE has no pick-any line for it).
Link order: 0x00D32630 sits after the owners 0x006E7B80 (~MovieBase) and 0x00CD3699 (clear) and after 0x00D321C0, whose copies of both
are object-identical, so the copy the linker keeps cannot change. 0x00D62480 (after this row) is only the second identity witness for
~MovieBase on the nf340 line.

## Identity
Leaf in both PDB name sets (Ego_r 0x00D3D6A0, FableWin 0x036F43B0); self bound at 0x00D32630 (witness 0x00D30030). No descriptive line.
