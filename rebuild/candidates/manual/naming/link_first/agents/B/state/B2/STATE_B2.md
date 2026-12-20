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

## Successor B2c (from 2026-12-20 ~13:50Z)
- Handed back (HANDBACK.log): B_TPLHOME_1 (k30; 4 STL template selves, pick-any homes, no helper), B_TPLHOME_2 (k31; 3 selves, ORACLE_EDITS
  for catalog stand-in names, REVIEW helpers), B_DEQUEAUX_1 (k32; split_unknown 00913d60 + 2 copy rows given the fastcall _Construct opt-in).
- Pattern that works: self row on the shared header (stlport/fable_containers.h / fable_deque.h, engine/*) as an explicit instantiation
  (template => pick-any, no helper) or a form (a)/(b) helper; copy the caller's opt-ins; check with tools/pa.sh SELF.obj CALLER.obj
  (every shared pick-any COMDAT comdat_cmp IDENTICAL). tools/look.sh ADDR lists binders and how each defines the spelling.
- Gotchas: a row whose catalog name (rebuild/oracles/auto-re-candidates.tsv) matches CAT_STANDIN (_<8hex>, Unproven, ...) moves to
  catalog_standin unless the kit carries ORACLE_EDITS.tsv (address field old new; gate step 1c) -- respell_batch does not write it; kNN/fix.py
  copies it. A self whose new object still defines the old spelling (X) cannot go through respell_batch (009b4a20).
- Waiting: B_PEMITTER_1 after B_PSYSNOACTIVE_2 lands (not landed at 14:20Z; SHIPPED landed_as '-').
- Next: remaining split_fixable rows are mostly binder-side spellings on local models (binder ports) or ICF folds; split_unknown (243) has
  the same W_nonrow_copy_pickany shape as TPLHOME (std spellings => agree_std); start from unk.addrs / unk_bind2.tsv.

## Stop point (B2c, ~14:35Z, context nearly full)
- B_TPLHOME_1 / _2 committed by main (INFLIGHT cleared, k30 deleted; k31/src + k31/final kept: sources for deferred 009b4a20, 00af6690 (c2.cpp)).
- B_DEQUEAUX_1 PASS at 9e75244aea (k32 kept until collected; INFLIGHT holds 00913d60 00912840 00912ba0). Also still in INFLIGHT: 00aedca0 00aedcd0 (PEMITTER/PSYSNOACTIVE).
- A rule 2657 (carry every binder of the self's exact HEAD spelling) checked for all three kits: old self spellings had no binders.
- Next: B_PEMITTER_1 once B_PSYSNOACTIVE_2 lands (still '-' at 14:20Z); then split_unknown rows of the TPLHOME / DEQUEAUX shape (unk_bind2.tsv),
  preferring rows whose callers include a shared-header binder that already matches retail.

## Handover B2c -> B2d (main, 2026-12-20 ~14:55Z)
B2c stopped (context full). Collected and committed by main: B_TPLHOME_1, B_TPLHOME_2. NOT committed: B_DEQUEAUX_1 -- main sent it
back for a descriptive line (ANSWERS.md, last section): resend as B_DEQUEAUX_2 from k32 (kept). k31 kept (sources for 009b4a20,
00af6690). `gate` and `x` deleted. INFLIGHT: 00aedca0 00aedcd0 (PEMITTER), 00913d60 00912840 00912ba0 (DEQUEAUX).
