# STATE_B3 (producer B3, account B link-first: group 2 split_fixable rows in rem_fix.tsv)
Work dir $S/p9_b3 (tools/ = B2d's tools retargeted; x = symlink mirror of $W; bind.tsv = bind index from census cache).
Re-check at HEAD 0da6dfa284: 85 rows -> 4 agree_pdb (done earlier), 29 already in B2 progress.tsv (kits/defers), 52 untouched (todo.tsv).

## Done (gated, handed back)
- B_MTHREADVEC_1 sent back by main (4 names ARE in PDB sets: always grep -F full spellings in all three sets); deleted.
- B_MTHREADVEC_2 (k1) PASS at ad98352e96: 00a44930 00a44a70 00a44a80 00a44c20 (agree_pdb) + 00a44b40 (descriptive).
- B_PDBSELF_1 (k2) PASS at ad98352e96: 00baa1d0 00ae7880 00ad0100 00982450 00942230 (+binder 00941fc0); moves 4 (incl 006a75d0).

- B_CPTRRESET_1 (k5) PASS at ad98352e96: 00aa4460 (agree_pdb) + binder 00aa4210.
- B_TREEAREA_1 (k7) PASS at ad98352e96: 00a64c10 (agree_pdb, respelt to GetTreeArea... on header opt-in TREEAREA_BODY) + binder 00a659c0.

## In progress
- none (B_WAITMSG_1 / k6 dropped, see 0091a670 below). Session ended after k7.

## Deferred (reason)
- 00939af0: binder 009395f0 same-TU stand-in explicit specialization on layout-alias local models (binder port).
- 00ac7990: binder 00ac7a90 same-TU auto_inline(off) HasVertex body (IPA); needs header noinline-inline + home form.
- 00ac7ff0: self is a fake-namespace local std::map model; needs real STLport map port.
- 00aeb2d0, 00af40b0: big particle local models (CParticleEmitterList / CParticleSystem ports), PEMITTER pending in B2.
- 00b1b4d0: binder 00b1b710 local models; self record ctor grade trick.
- 00ad6740: map::operator[] explicit instantiation DIFFER 150v137 under binder opt-ins (also with /Gr, PASS22_LIP_SYNC_SAMPLE_READ).
- 0091a670 (k6 B_WAITMSG_1, gate STOP 6b): row body + explicit instantiation is RELOCATION_MATCH (src k6/src/91a670.cpp), but binders
  0x00968460 / 0x00968510 define their own noinline AIAction_WaitForMessageCallback<CFilter_Bind3<...>> body with the INLINE
  FindMostRecentMessage (FINDRECENT), so their referenced pick-any copy is DIFFERENT (118v120). Switching them to FINDRECENT_DECL makes
  the copy IDENTICAL but the binder leaf DIFFER(172v172) (pure register swap edi<->ebx); removing the body (declare only) gives the same
  DIFFER. The binder leaf's register allocation depends on the same-TU callee body (VC7.1 same-TU register-use knowledge), so the
  retail leaf matches only with the wrong (inline-find) callee body. Needs a different binder model; also binder 00947e20 (other stand-in).
- 0090e090 00935040 00937420 00937690 0093cdb0 00978250 0091a750: CThingSearchTools binders with same-TU stand-ins (ports).
- 009b4d80 009b5af0 009d1bb0 00a95b00 0098ccc0 00beeb80: binders with row-local models (header ports needed first).
- alias families (big): 0099a2f0 0099a300 0099a380 0099eae0 0099ebf0 0099ec30 00a01b50 009d49b0 0099f2e0 00ab3b10 00ad3a10 00a2b970
  0090dee0 00956590 00af5090 00af5430 00ae9450 00ae94a0 00aeb060.
