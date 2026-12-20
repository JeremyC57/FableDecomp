# STATE_B2 (producer B2, account B link-first: group 2 + group 3 of B_LIST.tsv)
Progress ledger per address: $S/p9_b2/progress.tsv (done / kit / prep / held / defer + reason). Survey: g2_survey.tsv.

## Done (gated, handed back; see HANDBACK.log)
- B_ANONNS_1 (group 3) landed 57863e8cdb. B_WATERBUF_1 (group 3) committed cb921fb88a. B_FRAMEDATA_1 committed a773166e21.
- B_PICKHOME_1 (8 rows, 7 clears) committed d42413bf57 (queued). B_FRAMEDATA_2 (009fdbe0) PASS 74ca15ec99. B_LANDTREE_1 (3 clears) PASS 12a01c1522.
- Group 3: complete (0098eff0 dropped: not group 3 at HEAD).

## In flight (see HANDBACK.log for the passed ones)
- B_LOOKAT_1 (k8) PASS 9e84bc4e2c (4 rows).
- B_SURFLOCK_1 (k9) PASS 2e20e26804 (009f3520 + GetDimensions home 009f2f90).
- 009c6d60 /d2inlT114 follow-up (main's request): source ready in k13/src; blocked (R-B2-2: respell_batch has no flag-change route).

## Method
Self respell onto shared header with PDB spelling; pick-any copies elsewhere => rule-3 home form (a) inline+helper / (b) header inline +
helper; strong home + pick-any copy = LNK2005 (gate 6b catches it). A binder's same-TU stand-in body (IPA) can be replaced by a header
noinline-inline body (the CSurface Lock pattern) when such a body exists.

## Held / deferred (reasons in progress.tsv)
- 009e3800 (R-B2-1 addend; ADDEND_HOLDS.tsv). 00a9b030/00a9b0c0, 00a059e0, 0095d4c0, 00ac0e50/00ac0ee0: same-TU IPA stand-ins in the
  binder (declaration-only DIFFERs); need noinline-inline real bodies on headers + pick-any homes.
- 009fc5c0, 00aa8490, 00929e60: virtual-dtor respells on raw local models; need class ports (vtable/??_G copies).
- ICF-folded template members (00a44930/00a44a70/00a44a80/00a44c20 vector<T*>, fill<T>...): one address, many names; skipped.

## Next
Resume: remaining split_fixable (~85, mostly template/IPA/class-port shapes), then split_unknown (~240).

## Stop point (2026-12-20 ~11:52Z, context nearly full)
INFLIGHT ($INFLIGHT) holds the uncollected kits' addresses (B_FRAMEDATA_2, B_LANDTREE_1, B_LOOKAT_1, B_SURFLOCK_1); clear each once main collects it.
Worktree $W clean at origin/FullDecomp. Parked: 009c6d60 (B_DESTROYAUX_1 hand kit after A lands B_PICKHOME_1; src k13/src).

## Successor B2b (from 2026-12-20 ~12:00Z; updated ~13:20Z)
- Committed / queued by main/A: B_PERSISTCTX_1, B_PARTPRIM_1, B_PSYSNOACTIVE_2 (replaces B1's _1; k19 deleted). B_C4DVEC_1 PASS (k14 kept until collected).
- In gate chain gate5.sh (W busy while it runs): B_PICKHOME_2 (k20; replaces B_PICKHOME_1; 009c6d60 hand row + CATALOG_EDITS
  CompilerFlags /d2inlT114 + HDR_AS_HEAD; leaf line mangled), B_PIXDEPTH_1 (k22; 0x009E3800 hand row, DATA_ADDEND.tsv), B_PROTACCESS_1 (k18;
  3 AllocStringData binders only), B_SORTDIST_1 (k21; 0x00B84290 form (b) header inline, HAND data map g_sortDistanceNumerator -> __real@4e800000).
- Next after the chain: B_PEMITTER_1 ONLY after B_PSYSNOACTIVE_2 lands (port 0x00AEDCA0/0x00AEDCD0 local CParticleEmitter /
  CCountedPointer / vector models onto engine/CParticleEmitter.h etc.; leaves LEAFEQ). Then new rows (split_fixable rest, then split_unknown).
- Dropped from PROTACCESS: _M_insert_overflow 0x00A82380/0x00A82480/0x00AD4D10 (6b: landed pick-any copies comdat_cmp DIFFERENT).
- Deferred earlier (progress.tsv): 009107b0 + CThingSearchTools template family (same-TU stand-in bodies), 00a37360, 00b5a1d0, 00a2cfe0,
  thunk rows 00a555c0/00b38d10/00b866a0.
- Tools: tools/syms.py, tools/dif.py, rb.sh, kitfin.py (runs kNN/fix.py for hand rows), gate.sh. x = symlink tree into $W.
- Lessons: grep rebuild/src for other definers before a self respell; respell_batch rb.sh leaves the kit edits in W -- reset W before the
  next kit; hand rows need a mangled `// Leaf:` line (strict leaf) and HDR_AS_HEAD when a local model is unchanged from HEAD.

## Update ~13:40Z
- Committed by main: B_PIXDEPTH_1 (e11c41bdf2; k22 deleted). Gated PASS and handed back: B_PICKHOME_2 (k20), B_SORTDIST_1 (k21; resent
  with the /Oa catalog flag dropped, CATALOG_EDITS line; REVIEW line in HANDBACK).
- B_PROTACCESS_1 superseded by B_PROTACCESS_2 (k23: 0x0099B940 / 0x0099B770 on fable_string.h). 0x0099B9A0 kept out (header Append inline
  does not compile: stlport char_traits<unsigned short>::assign), 0x0099BE70 not tried (needs AllocStringData header body). k18 obsolete.
- 00a23f30 deferred (header IsLoading inline emits int return).
- Waiting: B_PEMITTER_1 after B_PSYSNOACTIVE_2 lands.

## Stop point (B2b, ~13:45Z, context nearly full)
- Handed back this session (HANDBACK.log): B_C4DVEC_1, B_PERSISTCTX_1, B_PARTPRIM_1, B_PSYSNOACTIVE_2, B_PICKHOME_2, B_PIXDEPTH_1,
  B_SORTDIST_1 (regated without /Oa), B_PROTACCESS_2. Build trees kept until collected: k14 (C4DVEC), k20 (PICKHOME_2), k21 (SORTDIST), k23 (PROTACCESS_2).
- Next: B_PEMITTER_1 once B_PSYSNOACTIVE_2 lands; then the ~70 unexamined split_fixable group-2 rows (awk over B_LIST minus progress.tsv),
  then split_unknown (~240). Many split_fixable rows are W_nonrow_copy_* binders with same-TU stand-in bodies (need header body ports).

## Handover B2b -> B2c (main, 2026-12-20 ~14:00Z)
B2b stopped (context full) with every kit collected: B_C4DVEC_1, B_PERSISTCTX_1, B_PARTPRIM_1, B_PSYSNOACTIVE_2, B_PICKHOME_2,
B_PIXDEPTH_1, B_SORTDIST_1, B_PROTACCESS_2 (B_PSYSNOACTIVE_1, B_PICKHOME_1 and B_PROTACCESS_1 superseded). Build trees and the sparse
tree `x` were deleted. $INFLIGHT now holds only 0x00AEDCA0 / 0x00AEDCD0, reserved for B_PEMITTER_1 (after A lands B_PSYSNOACTIVE_2).
