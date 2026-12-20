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

## B2d (from ~14:35Z)
- B_DEQUEAUX_2 PASS at 4d13a915bc (k32 kept until collected; README_v1.md = _1's README). INFLIGHT unchanged.
- unk_todo.tsv = unk_bind2.tsv minus progress.tsv addresses (351 lines / 239 addrs); pause.a = union of pause files.
- ~14:40Z: B_DEQUEAUX_1 superseded by B_DEQUEAUX_2 (DESCRIPTIVE one-source:caller-binding, agree_descriptive), PASS at 4d13a915bc; k32 kept until collected.
  Rule from main: any std/template spelling not in a PDB name set needs a DESCRIPTIVE line (also for TPLHOME-style kits).
- B_DEQUEAUX_2 committed by main (8f889cbe23, B2c's build); k32 deleted; INFLIGHT DEQUEAUX addrs cleared.
- B_STDFIND_1 PASS at c1ff877167 (k40; 4 selves 0091f680 0091ffe0 00a7d0e0 00b389d0, descriptive + ORACLE_EDITS).
- B_STDTPL_1 PASS at c1ff877167 (k41; +PK_DEBT for the CArray<C3DVector> copy ctor).
- Method: tools/cand.sh SRC SELF (grade + pa vs binders with their Flags). Candidates: unk_shared.tsv (binders on shared headers).
  rb.sh OVERWRITES kNN/edits.patch with the current W diff and the build REVERTS failed rows: keep a copy (kNN/src/full.patch) and
  re-apply before re-running. Failed leafeq usually = a callee renamed: add HAND.tsv `owner old new target` (bind.tsv for target).
- Held: 00990430, 00be0bf0 (R-B2-3, private nested element), 00a038c0 (needs 00a03780 callee self too).
- B_TREEERASE_1 PASS at 0da6dfa284 (k42; 00990430, R-B2-3 header opt-in). 00be0bf0 held (caller copy NEQ). Next tried: 00a7dcc0 CVectorMap::UpperBound MATCH on engine/CVectorMap.h (k42/src/ub.cpp).

## Stop point (B2d, ~15:35Z)
- Handed back: B_STDFIND_1 (k40), B_STDTPL_1 (k41), B_TREEERASE_1 (k42, REVIEW header opt-in), B_VMAPBOUND_1 (k43, PASS at 0da6dfa284).
  Build trees k40-k43 kept until collected. INFLIGHT holds their addresses + 00aedca0 00aedcd0 (PEMITTER).
- Held/deferred this session (progress.tsv): 00be0bf0 (caller 0x00BE06B0 insert_unique copy NEQ 194v180), 00a038c0 (needs callee
  00a03780 self respell too), 00ad1700 / 00ad75f0 (fastcall templates need /Gr: flag route), 009b2230 (binders local models; nested
  CDefClassInfo access), 00a7df60 (binder spells CVectorMap<_K,bool>: ICF fold, one address two names).
- Next: B_PEMITTER_1 once B_PSYSNOACTIVE_2 lands; then more unk_shared.tsv / unk_single.tsv std rows (method: copy the binder's opt-ins,
  explicit instantiation, tools/cand.sh SRC SELF; descriptive one-source:caller-binding; ORACLE_EDITS for stand-in catalog names;
  HAND.tsv callee pairs when leafeq fails; PK_DEBT for an NEQ debt copy identical to the caller's). Rows whose binders are local std
  models (stdvector_* binders with `namespace std`) need binder ports first.

## B2e (from ~15:40Z)
- B_PEMITTER_1 still waiting: B_PSYSNOACTIVE_2 queued (ab00920c77) but landed_as '-' at ad98352e96.
- New tools: tools/mkinst.py BINDER SPELLING OUT (binder's #define/#include lines + one explicit instantiation from llvm-undname),
  tools/scr.sh SELF BINDER SPELLING (grade + pa vs binder); scr/res.tsv = screen of 97 std rows of unk_single (most SRC_FAIL: binder
  has a local std / template model => binder port first).
- B_STDAUX_1 (k50): 0x00A311B0, 0x00A95C00, 0x00ADCC80, 0x00B6C4C0 (4 selves, DESCRIPTIVE, ORACLE_EDITS for 2 stand-in catalog names,
  HAND.tsv map ctor callee pair for 00adcc80). 0x00B2EFB0 dropped (6b strong-definition: header ~CGraphicFrame emits pick-any
  UnInitialise / Release copies whose homes are NODUPLICATES).
- Gotchas: gate 3b greps `Class::member` of renamed old spellings across all sources: a `std::__destroy_aux`-shaped old spelling hits
  hundreds of rows => RESIDUAL_OK.tsv line (kitfin now copies kNN/RESIDUAL_OK.tsv). EXPECTED_MOVES with DESCRIPTIVE lines =
  agree_descriptive, not the build's agree_std prediction (write kNN/MOVES.tsv). Foreground tool calls time out at 120 s here.
- B_STDAUX_1 PASS at ad98352e96 (k50; 4 rows). B_STDAUX_2 PASS at ad98352e96 (k51; 0x00AB2C20, 0x00AD1700). Both handed back.
  INFLIGHT holds their selves (00a311b0 00adcc80 00a95c00 00b6c4c0 00ab2c20 00ad1700) until main collects.
- Method win: a "/Gr flag route" hold can often use the header's existing fastcall opt-ins instead (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL,
  FABLE_STLP_OUTOFLINE_UNINIT_FILL_N / _COPY): no flag change. Fails when the element's inline copy/dtor chain itself differs under /Gr
  (00ad75f0, 00ad54f0).
- scr/run2.sh screens unk_bind2 rows outside unk_single/shared (scr/list2.tsv -> scr/res2.tsv).

## Stop point (B2e, ~16:50Z, context nearly full)
- Handed back (HANDBACK.log): B_STDAUX_1 (k50, 4 rows: 0x00A311B0 0x00A95C00 0x00ADCC80 0x00B6C4C0), B_STDAUX_2 (k51, 2 rows: 0x00AB2C20
  0x00AD1700), both PASS at ad98352e96. Keep k50 / k51 until collected. INFLIGHT holds their 6 selves + the older uncollected sets.
- B_PEMITTER_1 still blocked: B_PSYSNOACTIVE_2 queued (ab00920c77), landed_as '-' at ad98352e96. 0x00AEDCA0 / 0x00AEDCD0 stay in INFLIGHT.
- Built but not handed back: k52 (0x009E6600 + 0x00A7D050, B_STDAUX_3): both prove, but the tracker predicts 0 moves (each address keeps a
  second binder on another spelling). k52/src/full.patch kept. See progress.tsv for the per-row reason.
- Next candidates (progress.tsv defer lines with a concrete next step): 0x00A8DB30 (fastcall opt-in trick + name the CUnprovenPointee binder),
  0x009EFA50 trio (after CX1 releases 0x009EE100), 0x009D4010 (binder 0x009CE5E0 CRuntimeData class key: resolve the resize callee),
  0x00B96920. Everything else left in unk_single / unk_bind2 has binders on local std / class models: binder ports first.

## B2f (from ~16:45Z)
- INFLIGHT cleared of the 7 kits main committed (kept 00aedca0 00aedcd0 for PEMITTER; B_PSYSNOACTIVE_2 still landed_as '-' at ad98352e96).
- B_FILLINSERT_1 PASS at ad98352e96 (k60; REVIEW): self 0x00A97F70 + binder port 0x00A985A0 (local std vector model -> fable_containers.h)
  + self 0x00A95820 (group 1, callee); 6 moves (clears 0x00A95890 0x00A95E10 0x00A97CE0 0x00A95B00 through HAND callee pairs).
- B_NAVSORT_1 (k61) in progress: 10 selves of the CVectorMap<u64,bool / CANavQuadTreeNode*> sort chain (__unguarded_partition,
  __partial_sort, __make_heap, __adjust_heap, __push_heap x2) on fable_containers.h; all MATCH/RELOCATION_MATCH, IDENTICAL to the
  introsort callers 0x00A83AB0 / 0x00A83BC0 (no binder port needed: their local-model copies are identical). HAND pairs from build.
- Lesson: rb.sh build REVERTS failed rows in W; keep kNN/src/full.patch and re-apply with an ABSOLUTE path (git -C $W apply /abs/...).
- Lesson: before respelling a callee-family row, check rows that are agree_std only because the self binds them (e.g. 00a80000
  __make_heap V spelling): respell them in the same kit or the kit breaks them.
- Candidates studied, not done:
  - 0x00BED2A0 / 0x00BEEF90 / 0x00BA9FD0 / 0x00BEF5C0: all bound by 0x00BECBA0 InitialiseCompositeSurfaces (212-line local
    CCompositeSurfaceMap model + same-TU sort/destroy/insert_overflow/reserve/LowerBound stand-ins). Port onto CVectorMap.h +
    CEngineInternalPrimitiveMorphInfo.h unblocks 4 selves, but its callee 0x00B2C460 is itself on a stand-in name
    (CEngineSurfaceCompositionManager_Methods::AddSurface; PDB says the param is vector<CEngineTextureMorph>): big unit.
  - CGraphicInfoFrame cluster (0x00A004D0 0x00A00750 0x00A00840 0x00A00A90 0x00A00B20; binders 0x00A00C80 / 0x00A00F50 / 0x00A00ED0):
    self on headers (STATICBLOCKS_TEXTURE_HELPERS + CIVCOUNTEDPOINTER + UNINIT_COPY_FALSE_FASTCALL_PASS26, rebuild_abi.h first) grades
    RELOCATION_MATCH and is IDENTICAL to 0x00A00C80, but the emitted ??_GCGraphicInfoFrame@@UAEPAXI@Z calls the member dtor out of line
    while retail 0x00A009A0 (vtable 0x0129C878 slot 0; its row spells QAE, rtti_conflict) inlines the CIVCountedPointer release, as
    binder 0x00A00F50's local model does. Needs a header dtor opt-in (CIVCountedPointer inline release) first.
  - 0x00A95D90 __copy<const CCountedPointer<C3DGroup2>*>: its two binders 0x00A90D60 (CCOUNTEDPOINTER_RELEASEDATA) and 0x00A97690
    (default) emit different ?ReleaseData COMDATs (HEAD debt); any self choice differs from one. 0x00AA8FC0 / 0x00AB2A80 (same shape,
    CChunkedFileChunk / C3DAnimFileSequenceChunk): FABLE_RETAIL_CCOUNTEDPOINTER without RELEASEDATA is IDENTICAL to their binders
    (k62/src/v1 form): next kit B_CPTRCOPY_1 after checking other emitters.
- (update ~17:45Z) B_NAVSORT_1 PASS (k61, 10 rows, 12 moves). B_STDHELP_1 PASS at 4294e9d769 (k62: 0x00AA8FC0 0x00AB2A80 __copy
  + 0x00A14AC0 __find; 3 moves; ORACLE_EDITS 3). B_BONEVEC_1 (k64, REVIEW) PASS at 4294e9d769: 0x00A8DDC0 _M_insert_overflow, 0x00A8D580,
  0x00A8D5C0, 0x00A8DB30 as vector<CCountedPointer<C3DBone2> > (type: InitialiseBones 0x00A8B990 binds 0x00A8DB30 as C3DBone2 +
  Ego_d vector<CCountedPointer<C3DBone2> >::size); 3 HAND pairs; db30/d5c0 use existing fastcall opt-ins, no per-row flag.
- HELD: CEngineSceneGrid vector family (0x00B97CB0 0x00B97E90 0x00B95FA0 0x00B96150 0x00B96280 0x00B96760 0x00B96920 0x00B967C0
  0x00B98170): type provable (0x00B98170 resize binds 0x00B97E90 as vector<CCountedPointer<CEngineSceneGrid> >::_M_fill_insert, which
  calls 0x00B97CB0 and the helpers; /OPT:NOICF), but 0x00B97CB0 / 0x00B97E90 bind 0x00B95F60 (Uninit_copy), which is in
  CX1_owned.txt: respelling them would change a CX1-owned row's binding. Take after CX1 releases 0x00B95F60 (or in CX1's kit).
- B_PEMITTER_1 still blocked: SHIPPED.tsv B_PSYSNOACTIVE_2 landed_as '-' (queued ab00920c77) at 4294e9d769.
- B_CPTRHELP_1 (k65, REVIEW: add-only header decl + binder port 0x00B81E20) PASS at 4294e9d769: selves
  0x00AB1070 0x00A96430 0x00B82860 0x00B83580 0x00B82EC0 (CCountedPointer fill_n / __copy / destroy_aux, existing fastcall opt-ins),
  binder 0x00B81E20 Clear -> Simulations.clear(). 5 moves.
- Method that worked (k65): for split_unknown CCountedPointer helpers whose binders carry local models, mkinst fails (no headers);
  generate the self from the spelling with k65/gen.py (CCountedPointer.h + fable_containers.h + opt-ins), grade, then pa.sh against
  each binder's HEAD object (try/B_<addr>): IDENTICAL means no binder port is needed. Then check other spellings bound to the same
  address in bind.tsv (respell_batch predicts no move while one remains).
- Next candidates (same method, not yet tried): 0x00A6B700 / 0x00A6B340 / 0x00A6B0E0 (CIVCountedPointer<CManagedTextureData>),
  0x00A957C0 (CIVCountedPointer<CTriangleList>), 0x00B833F0 (needs binder 0x00B83D30), 0x00AF0D80 (two pointee spellings: unresolved).
- k66 (CIVCountedPointer selves 0x00A6B700 0x00A6B340 0x00A6B0E0 0x00A957C0) started only: header form fails to compile with forward-declared
  pointees (CIVCountedPointer.h release needs CIVCountedPointeeBase::Release/Delete: include the pointee header, e.g.
  engine/CManagedTextureData.h, and find the binders' release opt-in). Not in INFLIGHT. 0x00A6B700 also has a second spelling bound by 0x00A6BFC0.
- B2f stopped here (~18:15Z). W clean at 4294e9d769. INFLIGHT holds the addresses of the 5 passed kits awaiting landing + 00aedca0/00aedcd0 (PEMITTER).

## B2g (from ~18:20Z)
- INFLIGHT cleared of the 5 kits main committed (kept 00aedca0 00aedcd0 for PEMITTER: B_PSYSNOACTIVE_2 still landed_as '-' at 4133d56178).
- B_CIVCPHELP_1 PASS at 4133d56178 (k70; REVIEW binder port 0x00A6BCD0): selves 0x00A6B340 0x00A6B0E0 0x00A957C0 (3 moves) + 0x00A6B700 (renamed only:
  0x00A6BFC0 CPreallocTexturePool class model keeps a V__false_type spelling). Form: copy the landed sibling 0x00A6AFD0 (FABLE_RETAIL_DEF_CLASS_BASE +
  FABLE_RETAIL_CIVCOUNTEDPOINTER, rebuild_abi.h, fable_containers.h, CIVCountedPointeeBase.h, CIVCountedPointer.h) + per-function fastcall opt-ins.
- Copy rows (binder ports with unchanged spelling) go through HAND.tsv `owner<TAB>sp<TAB>sp<TAB>-` (respell_batch reverts a KIT.tsv binder line whose spelling does not change).
- tools/fcdefs.py: per-STLport-helper fastcall opt-in map (copy_backward, fill, copy_backward_ptrs, __uninitialized_fill_n, uninitialized_fill_n,
  __uninitialized_copy, __destroy_aux). tools/sib.sh SELF SIBLING: candidate from a landed sibling row's includes (works only if the sibling uses headers).
- Evidence found (deferred, not built):
  - 0x009E6600 __copy<pair<CCharString,CSymbolInfo>*>: binder 0x009E73F0 (_M_range_insert) spells const pair* but calls 0x009E6270 __uninitialized_copy for
    BOTH its moves of existing elements (pair*) and the inserted range: one address = one instance (/OPT:NOICF) => first/last are pair*; Ego_r + FableWin
    DeallocateUnusedMemory calls insert<_Vector_iterator> (non-const). Fix needs 0x009E73F0 ported (header _M_range_insert uses input_iterator __copy:
    needs a guarded random-access opt-in = header edit) and reserve 0x009E72C0 (also binds the const spelling at 0x009E6270).
  - 0x00A7D050 __find: binder 0x00A76A80 (~CNavNavigableLeafNode) spells value const CANavQuadTreeNode*; `this` in the dtor is CNavNavigableLeafNode* as
    0x00A780B0 binds; port of the dtor onto CNavNavigableLeafNode.h needs CSmallVector dtor + virtual dtor opt-ins (big).
  - group 1 (B1's) rows that grade MATCH + IDENTICAL on headers with k65/gen.py: 0x0098BFF0 (binder 0x0098DC30), 0x00AA8F00 (0x00AA9330), 0x00B82CC0
    (0x00B83970 / 0x00B83B00). Not taken (group 1).

### B2g progress (~19:20Z)
- B_VERTEXVEC_1 PASS at 854ee944f2 (reduced: self 00a95a70 + copy row 00a97040); HANDBACK REVIEW line written.
- B_STDHELP_2 (k73) PASS at 98e7f8020a: 009f64a0, 00a48670, 00afe530. HAND callee pair ??4CElement12_00454886 -> vector<long>::operator= 0x00454886
  (leafeq needs callee pairs when the HEAD stand-in called a local-model callee). Held 00bcd850 / 00bcd950: their objects emit
  ??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z, bound at 0075b8d0 by HEAD's table, pk_all NEQ (debt; needs its own fix / coordinator call).
- B_MESHHELP_1 (k74) PASS at a0c9449aa1: 00a31ec0 00a31f20 00a32fb0 00a6ee30 00a6fe70 00a3fcd0 (HAND callee pair CCharString copy ctor 0x0099EC30 for 00a31f20).
- Lesson: the build predicts agree_std for std:: spellings; MOVES.tsv overrides to agree_descriptive (ruling).
- Waiting: PEMITTER (B_PSYSNOACTIVE_2 landed_as still '-'), CEngineSceneGrid (no ANSWERS line on 0x00B95F60).
- B2g handing back at 19:25Z; INFLIGHT holds the 4 passed kits' addresses + aedca0/aedcd0 (PEMITTER reserve) until main collects.

## B2h (from ~19:35Z)
- INFLIGHT cleared of the 4 kits main committed (CIVCPHELP, VERTEXVEC, STDHELP_2, MESHHELP); kept 00aedca0 00aedcd0 (PEMITTER: B_PSYSNOACTIVE_2 still '-' at b5f19df312).
- R-B2-4 (CGraphicInfoFrame ??_G depends on TU instantiation order) asked and answered (harness form, REVIEW). Measurements k80/src/x*.cpp.
- B_GIFRAME_1 (k80): selves 00a004d0 00a00750 00a00840 00a00a90 00a00b20 + copy rows 00a00c80 (harness), 00a00ed0 (erase onto header),
  009fdb80 (ctor onto header via new FABLE_RETAIL_CGRAPHICINFOFRAME_CTOR_DECL + harness). build 8 proven, 5 moves. Gate running (k80/gate.out).
  k80/scan/res.tsv: rows that emit ??_GCGraphicInfoFrame (009fdb80 00a00c80 00a00f50 00a016f0). 00a016f0 has HEAD debts (2-slot vtable, pick-any ??0): listed for A.
- Tool: tools/gh2.sh (gh.sh with OUTD= output dir + rebuild_abi.h include).
- B_GIFRAME_1 PASS at 6fd5cdd2bb, handed back, then SENT BACK by main (0x00A00C80 kept its local model). B_GIFRAME_2 (same k80): 0x00A00C80
  ported onto the header (explicit instantiation of the protected _M_insert_overflow + harness, RELOCATION_MATCH, all ??_G IDENTICAL),
  DESCRIPTIVE +2 (c80, ed0 leaf spellings), MOVES +1 (c80 agree_std -> agree_descriptive, to confirm at gate step 8). Gate: k80/gate2.out.
- GOTCHA: python `open(p,'w').write(open(p).read()...)` truncates first (lost k80/README.md once; rebuilt from the kit copy).
- Deferred with reasons (progress.tsv): 00b833f0, 00af0d80, 009b61f0. Studied: 009E6600 family needs 009E7C70 CArray port + a header
  opt-in in fable_containers.h _M_range_insert (random-access __copy instead of input_iterator __copy) + 009E72C0 reserve + 009E6270 + 009E77E0.
- B_GIFRAME_2 PASS at 865693f0c3 (6 moves), handed back REVIEW. B_GIFRAME_1 superseded. Keep k80 until collected.
- 009E6600 family probe (k81/src/r_009e73f0.cpp, temp header opt-in FABLE_XRA = random-access __copy in _M_range_insert, reverted):
  needs no position_algorithms.h (C2373 std::distance clash with RANGE_INSERT); grades DIFFER(439v412): the header's distance()
  is an out-of-line call taking iterator addresses, retail computes `last-first` inline. Next step: a guarded random-access
  distance/__copy path for the forward-iterator _M_range_insert (header opt-in, gate 4b), then 009E72C0 reserve, 009E6270, 009E77E0
  (binder 009E7AB0), 009E6600, binder port 009E7C70 (CArray<pair<CCharString,CSymbolMap::CSymbolInfo> >::DeallocateUnusedMemory,
  header decl under FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY; body in the row). Only 009E6270 / 009E6600 are on B_LIST.

## Stop point (B2h, ~20:25Z)
- Handed back: B_GIFRAME_2 (k80, REVIEW, PASS at 865693f0c3; replaces B_GIFRAME_1). INFLIGHT holds its 8 rows + 00a009a0 + 00aedca0/00aedcd0 (PEMITTER).
- W clean at origin/FullDecomp. Next: the 009E6600 family above; PEMITTER once B_PSYSNOACTIVE_2 lands; remaining split_unknown rows
  mostly need binder / class ports (see progress.tsv defer lines).

## B2i (from ~20:15Z)
- INFLIGHT cleared of B_GIFRAME_2 (committed by main); kept 00aedca0 00aedcd0 (PEMITTER: B_PSYSNOACTIVE_2 still landed_as '-' at bc70f251be).
- 0x009E6600 family: HELD until B_SUBDEFRESERVE_1 lands (its FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE opt-in is exactly the
  random-access distance + __copy path 0x009E73F0 needs; an own opt-in would overlap that hunk). Not in SHIPPED.tsv at bc70f251be.
- B_CRCSYMINS_1 PASS at 963fea16ee (k90): 0x009B61F0 cleared by porting binder 0x00A385A0 (AddSymbolDirty) + copy row 0x009B7A50 onto headers.
- B_BONEHEAP_1 PASS at 8a755922e2 (k91): 0x00A45BC0 cleared by respelling stand-in 0x00A46040 onto headers. Follow-up: 0x00A462A0 / 0x00A466F0 (not on B_LIST).
- ANSWERS: A batch-3 ruling (3) lets B2 carry 0x00B95F60 (CEngineSceneGrid family open; INFLIGHT it, README 'carried under A's batch-3 ruling (3)').
- B_OPTFACEVEC_1 (k92): selves 0x00AD54F0 (fill_insert<COptimisedFace>, NO /Gr needed: existing fastcall opt-ins) + 0x00AD1A00, copy row
  0x00ACDB80 (+ FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD only; the THEME/PASS22 set changed other element copies: gate stop). 6 moves.
- Next: CEngineSceneGrid family (k93: sp.tsv spellings, run.sh generates c/cp/cprd variants). Then 0x00A462A0/0x00A466F0 follow-up,
  CUniqueVertex family (0x00AD7E80 / 0x00AD7C70 binders of 0x00AD62E0 0x00AD6360 0x00AD6AE0 0x00AD6B50).
- Deferred: 0x00A02170 / 0x00A02140 (Begin/EndCritical: PDB AAE private; binder 0x00A62E40 likely uses CScopedCritical; needs Allocate decl
  in the DEFRAG header branch = header edit, and an emission form for private inline members). 0x00916D50 (binder 0x00917130 big local model).

### B2i: R-B2-5 option (b) result (k92 HELD, waiting on A)
- Attempt 1 (exploratory c3a/b/c): uninit/fill opt-ins in 0x00ACDB80 left CUniqueVertex NEQs (0x00AD62E0/0x00AD6AE0/0x00AD7E80) unchanged.
  Cause found: in that TU CUniqueVertex's implicit copy copies the 12-byte set slots memberwise; retail 0x00AD62E0 calls the
  out-of-line set<unsigned long> copy 0x00AD3A10 twice.
- Attempt 2 (k92/src/d1.cpp = c2 + FABLE_RETAIL_STLP_SET_COPY): helpers 0x00AD62E0/0x00AD6AE0 go EQ but the leaf 0x00ACDB80 goes
  DIFFER(2475v2674) (stack 0x17c->0x180, register cascade) and 0x00AD7E80 stays NEQ (retail 319 B, obj 345 B). Stopped (two attempts).
- k92 B_OPTFACEVEC_1 HELD waiting on A (R-B2-5 option (a)); INFLIGHT 00ad54f0 00ad1a00 00acdb80 kept.

### B2i: k93 B_SCENEGRIDVEC_1 (CEngineSceneGrid family, carried under A's batch-3 ruling (3))
- 7 selves on CCountedPointer.h (+RELEASEDATA) + fable_containers.h: 00b97cb0 00b97e90 00b95fa0 00b96760 00b96920 00b967c0 00b95f60; rb 0 left.
  00b97e90 needs GROUP_REMAP_PASS29 (protected _M_fill_insert = IAEX, what resize 0x00B98170 binds).
- Gate 1 stopped at census (copy row 00b94540 HAND `sp sp -` + other binders of ResizeLevels): fixed with a RESIDUAL_OK line.
- Gate 2 stopped at step 5: 00b94540's _M_insert_overflow copy (NEQ at HEAD, 318 B) became 294 B under the row's `// Flags: /d2inlT150`
  (try.sh ignores Flags lines: pass them as extra args!). Adding FABLE_STLP_OUTOFLINE_UNINIT_COPY makes it IDENTICAL to the self but the
  leaf goes DIFFER(648v664) (register cascade). Now trying the kit WITHOUT touching 00b94540 (k93b_save = the version with it).
- Gate 3 (without 00b94540) stopped at 6b (new-self definer 00b94540 DIFFERENT). /d2inlT120/200 with OUTOFLINE_UNINIT_COPY: leaf DIFFER.
  k93 HELD, R-B2-6 written (waiting on A). INFLIGHT keeps the SceneGrid addresses.
- R-B2-6 answered (main): k93 HELD waiting on A (second allow-line request, untouched-owner 6b shape); k93b_save kept; 0x00B94540 untouched.
- R-B2-5: CUniqueVertex port did NOT converge after the two attempts above (reported in hand-back; A's per-kit allow line for owner 0x00ACDB80 /
  home 0x00AD7E80, 333->319 v retail 303, comes only after; k92 stays held).

### B2i: k94 B_PEMITTER_1 (0x00AEDCA0 / 0x00AEDCD0 + binders 0x00B0C830 / 0x00B0C8A0)
- Selves on CParticleEmitter.h (StartFrame opt-ins) + CParticleSystem.h; binders on CPSCUpdateNormal.h (new opt-in FABLE_RETAIL_CPSCUPDATENORMAL_GETCOUNTS,
  add-only) + CIntelligentPointer.h. All RM first try. rb needed fresh census cache entries: run `FABLE_ROOT=$W CENSUS_TAG=b2 python3 $S/census/drv.py 0 1 ADDRFILE`
  on a CLEAN W (checkout rebuild, then re-apply kNN/src/full.patch). rb 0 left. Gating at ff0cbbac5e.
- B_PEMITTER_1 PASS at 113115990b (built ff0cbbac5e); HANDBACK line written; INFLIGHT + 00b0c830 00b0c8a0 (added late, after staging: note).

## B2i stop point (~22:25Z, context near limit)
- Passed and handed back this session: B_CRCSYMINS_1, B_BONEHEAP_1, B_PEMITTER_1.
- Held: k92 B_OPTFACEVEC_1 (R-B2-5: CUniqueVertex port did not converge; waits on A's per-kit allow line), k93 B_SCENEGRIDVEC_1 (R-B2-6, waiting on A;
  k93 = variant without 0x00B94540, k93b_save = with it), 0x009E6600 family (needs B_SUBDEFRESERVE_1 landed).
- Next: more split_unknown (unk_todo.tsv); deferred 0x00A462A0/0x00A466F0 (BONEHEAP follow-up), 0x00A02170/0x00A02140, 0x00916D50, 0x00B833F0.
- Lesson: try.sh ignores a row's `// Flags:` line: pass the flags as extra args (k93 lost a gate to this).

## B2j (from ~22:35Z)
- INFLIGHT cleared of B_CRCSYMINS_1 / B_BONEHEAP_1 / B_PEMITTER_1 (committed by main); kept k92 (00ad54f0 00ad1a00 00acdb80) and k93 SceneGrid addrs (held).
- W synced to 8943a6176a. B_SUBDEFRESERVE_1 still not in SHIPPED.tsv (0x009E6600 family stays held).
- B_HEAPPOP_1 PASS at acc71aea68 (k100; 0x00A462A0 + 0x00A466F0, BONEHEAP follow-up), handed back REVIEW.
- B_STDCOPY_1 (k101): 0x00A45990 __copy<const C3DSkeletalBoneMorph*> on headers (RELOCATION_MATCH, DESCRIPTIVE, ORACLE_EDITS). Built at 75e1363d48.
  Dropped while building: 0x00A2BBB0 (NEQ ??4C3DMeshInfo HEAD debt), 0x00BEE7B0 (6b: 0x00BEF580 local model's DIFFERENT copy). Reasons in progress.tsv.
- Screened (progress.tsv defer lines with sources in k101/src): 0x00B31A30 (private nested, C2248), 0x00B6BAB0 (??_G copies v binders), 0x00A5E7F0, 0x00A37A80.
- GOTCHA: never start gate.sh twice (a `&` job whose "Done" line looked like the first had ended): two gates on W clash (index.lock, kit copy deleted).
- GOTCHA: `git -C $W apply rel/path` resolves against W: always absolute paths (lost k101/src/full.patch once; rb.sh's edits.patch saved it).

## B2j stop point (~23:00Z, paused by the user via main)
- Passed and handed back: B_HEAPPOP_1 (k100, PASS at acc71aea68); B_STDCOPY_1 (k101, PASS at 937fbf2cc4, built 75e1363d48).
- Held (unchanged, waiting on A): k92 B_OPTFACEVEC_1 (R-B2-5), k93 / k93b_save B_SCENEGRIDVEC_1 (R-B2-6), 0x009E6600 family (B_SUBDEFRESERVE_1 not landed),
  0x00BCD850 / 0x00BCD950 (CArray debt).
- Resume: 0x00BEE7B0 by porting 0x00BEF580 (vector<pair<pair<long,long>,CEngineTextureDecal> >::_M_clear) onto CEngineTextureDecal.h + fable_containers.h
  with the 00beea00 opt-ins, then the k101/src/td.cpp self + HAND_bee7b0.tsv; then 0x00B6BAB0 (gate it, see 6b); 0x00B31A30 (needs an access opt-in
  modelled on R-B2-3); then the rest of uf2.a (fresh group-2 split_unknown at HEAD not in progress.tsv; ns6/ = naming_status at 8943a6176a).
  Deferred from main's list still open: 0x00A02170 / 0x00A02140, 0x00916D50 (+ 0x00916EF0: port binder 0x00917130's local vector onto
  fable_containers.h; push_back is inline at one site and out of line at the other), 0x00B833F0.
- Kit dirs kept: k92, k93, k93b_save (held), k100 (until B_HEAPPOP_1 collected), k101 (until B_STDCOPY_1 collected; src/ has the screened candidates).
- INFLIGHT: k92 (00ad54f0 00ad1a00 00acdb80), k93 SceneGrid (00b97cb0 00b97e90 00b95fa0 00b96150 00b96280 00b96760 00b96920 00b967c0 00b95f60),
  B_HEAPPOP_1 (00a462a0 00a466f0), B_STDCOPY_1 (00a45990).
- No new rulings asked this session (R-B2-7 unused).
