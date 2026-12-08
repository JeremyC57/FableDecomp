# runs/ra (DEF53): 0x0056AD40 CTCBoastUI::Activate (T3 nf383 n6, Q52-4) -- CONDITIONAL on RULINGS_NEEDED Q53-1
- Q52-4 says the row lands with FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY or waits. Attempt 1 (that macro, + the SLONG opt-in):
  DIFFER 4313 v 4284 -- the inline `{ ReleaseData(); }` dtor is expanded at the 12 scope ends (direct ReleaseData calls), where retail
  calls the ??1 COMDATs 0x00429B72 / 0x00429C53 / 0x00429D8E (../../held/ra_try1/).
- Attempt 2 (this run): FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY (existing opt-in: ~CCountedPointer declared only) + the SLONG opt-in.
  RELOCATION_MATCH PASS ns + strict. The TU no longer emits its three 53-byte ??1 copies (CAction / CComponent / CList, NEQ at
  0x00429B72 / 0x00429C53 / 0x00429D8E at HEAD): pk 33 EQ / 12 NEQ -> 33 EQ / 9 NEQ, 0 new NEQ (main-repo bindings identical). The
  SLONG ??_G copy becomes the /O2 inline body 47f4026e5097 (RETAIL_DISCARDED under run bl).
- If Q53-1 rules yes: retire nf383's 0x0056AD40 line (T3_PULL.tsv, exact text). If no, ra waits and bl waits with it.
- relsym: the same 2 problems as HEAD (two STLport _Rb_tree::_M_insert spellings in no PDB set). vtgate2 / vtmi BAD at HEAD and new (the
  /O2 SLONG copy v retail's /Os slot body, as DEF52's /O2 objects).

- T3: runs/ra/T3_PULL.tsv holds the exact nf383 queue line for 0x0056AD40: retire it only if Q53-1 rules yes.
