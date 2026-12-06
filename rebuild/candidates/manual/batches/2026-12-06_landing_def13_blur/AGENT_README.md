# runs/blur (agent DEF13, 2026-12-06): the CBlurredAttitudesDef owner TU port (PRIORITY def14, def12_pdcbG ruling 1)

land_scripted run dir, 3 rows, worktree wt_DEF13 3e0ee609b4. No header change (existing opt-ins only). Settles the ??1CParentDefClassBase debt row 0x0067C4D0.

- **0x0067C520 ??_GCBlurredAttitudesDef@@UAEPAXI@Z (owner, R522-7 PORT):** ruling 1's "attempt B" (no FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY: the
  two-argument resize is defined here, so no unbound undefined reference) plus the PDBs' implicit assignment chain, which settles attempt B's two NEQ:
  FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN + FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN (Ego_r + FableWin: operator= compiler-generated), FABLE_RETAIL_CVECTORMAP_ASSIGN
  and FABLE_RETAIL_STLP_VECTOR_ASSIGN (STLport vector operator= out of line: retail calls 0x00431F90 / 0x00471E44), the 0x00631720 CUIDef::operator= define set.
  This TU's COMDATs then read EQ at 0x0067C490 (??4CBlurredAttitudesDef 63 B; was 43 / 77), 0x0067C7E0 (__copy 194 B; was 116 / 103 / 150), 0x0067CAD0, 0x00430300,
  0x00430370, 0x004303F0, 0x00431ED0, 0x00431F60, 0x006313A0, and byte compare 0 diffs at 0x0067C4D0, 0x0067C520, 0x0067CDD0 (100 B), 0x0067D610 (151 B).
  Steps tried (evidence in NOTES): + IMPLICIT_ASSIGN alone 3 NEQ; + CVECTORMAP/STLP_VECTOR_ASSIGN 1 NEQ (__copy); + CDEFCLASSBASE_IMPLICIT_ASSIGN 1 NEQ (below);
  + CRESOURCE_ASSIGN 3 NEQ (rejected).
- **The one NEQ pick-any copy (NF532-4):** ??4CDefClassBase@@QAEAAV0@ABV0@@Z 102 B (the implicit CResource copy inlined) v retail 0x00431F10's 77 B (another TU's
  copy, which calls 0x00431F60). Not leaf-referenced, not reachable; symeq-identical (9a72e75e50a5) to the copy the landed std::__copy row 0x0067C7E0 already emits
  (evidence/SYMEQ.txt): no new variant. Retail's own __copy inlines the CResource copy, so one TU cannot give both 0x0067C7E0's and 0x00431F10's forms.
- **0x0067C4D0 ??0CBlurredAttitudesDef@@QAE@XZ:** Option S thin row of the owner (was a second definition of the same ctor). R1: both PDBs mark the default ctor
  compiler-generated, but engine/CBlurredAttitudesDef.h (PASS29) declares it for every includer (removing it is not add-only), so the owner keeps the definition;
  the bytes are the implicit ctor's. RULINGS_NEEDED 3.
- **0x0067D610 respell + thin row:** ?resize@?$vector@VCBlurredAttitudesDef@@V?$allocator@VCBlurredAttitudesDef@@@std@@@std@@QAEXI@Z (Ego_r.pdb; one PDB set:
  proven) replaces the made-up ?resize@CBlurredAttitudesDefVector@@QAEXI@Z; the owner's explicit instantiation emits it. TABLE_CHANGES deletes the made-up
  ?resize@CBlurredAttitudesDefVector@@QAEXIABVCBlurredAttitudesDef@@@Z at 0x0067CDD0 (this row was its only witness; DEF12 NAME_FIXES 1: 0x0067CDD0's own row
  leaf is the STLport spelling this TU now defines). A second made-up name stays at 0x0067D610 (?resize@?$vector@VCBlurredAttitudesDef@@@@QAEXJ@Z, witness
  0x0067D6B0 TransferVectorOfSubComponents): NAME_FIXES 1; hence the tracker move split_unknown -> split_fixable, not agree_pdb.
- **Census (NF532-4, evidence/CENSUS.tsv):** the 10 HEAD sources naming CBlurredAttitudesDef and resize: the one-argument resize (1fd703176931, HEAD owner) and the
  two-argument resize (3f253a27868a, row 0x0067CDD0) are the only landed copies and equal this TU's. The owner text puts the ctor before the resize
  instantiation (retail address order; s_unit_check OK for the unit in a sandbox with every run row). HEAD test 0x0067C520 embeds its own (older) define set
  and is left as is.
- **Checks:** graded with FABLE_ROOT = a symlink sandbox holding rows/0067c520.cpp. HEAD strict: 0067c520 RM PASS, the two others HEADER_POLICY; new strict
  RELOCATION_MATCH PASS x3, no WARN; HEAD tests unchanged (self-contained) PASS; pk HEAD 0 / new 1 NEQ each (the ??4CDefClassBase line above); relsym 0 (every
  undefined symbol bound or a PDB spelling); vtgate 4 vftables 0 unbound; ??1 / ??_G CParentDefClassBase = f476d3e250ae / 954b80ceb747 in all three objects;
  ppcheck same; tracker (with the TABLE_CHANGES delete applied to a reloc_bindings copy) = EXPECTED_MOVES (2: 0x0067CDD0
  split_unknown -> agree_std, 0x0067D610 split_unknown -> split_fixable); land_check pre to the claim, lcrest PASS.
- **Landing:** TABLE_CHANGES delete, then 0067c520 first (the thin rows include it), then 0067c4d0, 0067d610. The T3 nf387 line (0x00625340 debt) names
  CBlurredAttitudesDef::operator= among pick-any copies to make EQ: this TU's ??4CBlurredAttitudesDef is EQ (it is not that line's port).
