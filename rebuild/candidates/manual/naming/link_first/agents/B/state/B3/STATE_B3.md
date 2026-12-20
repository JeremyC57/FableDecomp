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

## B3b (from ~17:00Z)
- B_WAITMSG_2 (k8) PASS at ad98352e96: 0091a670 (agree_pdb) + 0091a5b0 (agree_pdb, table line) + binders 00968460 00968510 00947e20.
  INFLIGHT holds 0091a670 00968460 00968510 00947e20.
- FINDING 2 (extends B3a's finding 1): a template member defined after the class WITHOUT `inline` is visible to the TU but /O2 (/Ob1)
  does not inline it. That reproduces retail TUs where the callee body was in a header but called out of line: the caller keeps the
  retail registers (same-TU body) AND the emitted copies are retail's. Use FINDRECENT_OUTOFLINE-style opt-ins before inline+noinline.
- Gate 6b: a binder newly emitting a pick-any copy of a function whose home is strong (NODUPLICATES) stops (S2_SUBDEF-4) even when
  identical; declare it only in that binder (ORIGINATED_CTOR_DECL).
- tools/rdis.sh ADDR LEN: retail disassembly.
- B_HASVERTEX_1 (k9) PASS at 4294e9d769: 00ac7990 (agree_pdb) Option S owner + thin 00ac7a90. INFLIGHT holds both.
- FINDING 3: VC7.1 uses a same-TU callee's register use only for a NON-inline (strong) body; pick-any inline+noinline bodies are not
  trusted (B_TREEAREA's match was luck of the allocation). Where the caller relies on it and both PDBs put caller+callee in one object,
  use an Option S unit (owner = lowest address, newly authored; thin row = #include "../src/compiled/...").
- B_TRACKROUGH_1 (k10) HELD on R-B3-1: binder 0x0093CC60 port MATCHES (src: k10/src/full.patch incl. 2 new headers, k10/newheaders/);
  needs main to commit the two brand-new headers first (respell_batch refuses untracked files). INFLIGHT holds 0093cc60 0093cdb0.
- tools/rb.sh now stages untracked files into edits.patch (git add -A / diff --cached / reset).

### B3b update (2026-12-20 17:43Z)
- R-B3-1 answered: handed back header-only kit B_HDR_TRACKROUGH_1 (REVIEW:), $FABLE_KITS_OUT/B_HDR_TRACKROUGH_1. NonVillageGuardPatrol header now guarded by
  opt-in FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL (default compile was failing via CThingTrackNode.h). k10/newheaders updated; k10/NOTE_REBUILD.txt:
  row 0x0093CC60 must add that define when B_TRACKROUGH_1 is rebuilt after A commits the headers.
- Next: 0x00939AF0 / binder 0x009395F0 (CIsNearCampfireWithSpace BESTLEAF stand-in).
- k11 B_CAMPFIRELEAF_1 PASS at 4294e9d769, handed back (REVIEW Option S). 2 moves.
  FINDING 4: caller arg-copy scheduling needed same-TU bodies of the search template + filter op() + comparator op() (pick-any OK).
- B3b stopping (context). Next for a successor: 0091a750 (binder 0091a9b0 AcquireSeller: 209-line local std::list model, full port needed);
  00978250 (binder 00977c40 uses local CThingFilter_HasTrackName -> wait for B_HDR_TRACKROUGH_1 headers on A's tip);
  00937420/00937690 (binders 00937b10/00937c20); 00935040 + 0090e090 (binder 00934920; 0090e090 also bound by 0090cc40).
  Method that worked twice: port the binder onto shared headers; if the caller DIFFERs only in scheduling, put the callee chain bodies in the TU
  (FINDING 2/3/4) and, when both PDBs list them in one object, make an Option S unit owned by the lowest address.
  W is clean at 4294e9d769 (gate reset). INFLIGHT B3.txt holds my addresses incl. 009395f0 00939a50 00939af0.
