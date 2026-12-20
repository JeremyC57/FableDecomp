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

## B3c (from ~17:50Z)
- INFLIGHT reset to held TRACKROUGH (0093cc60 0093cdb0) + current kits.
- B_UNCONSCIOUS_1 (k12) PASS at 4294e9d769: binders 00937b10 / 00937c20 ported onto shared headers (template rows' define set + GFFilter_Bind4/3);
  2 moves 00937420 00937690 split_fixable->agree_pdb. No Option S needed (template body visible as pick-any matched). INFLIGHT holds the 4.
- tools/odis.sh OBJ SYM: disassemble one function of our object.
- In progress: k13 = binder 00934920 (KidGroupTag IsRunnable) port for 00935040 + 0090e090 (+ 00934e50 binding).
- k13 B_KIDTAGRUN_1 READY BUT HELD (R-B3-2): binder 00934920 port matches (RELOCATION_MATCH at /d2inlT107, NEQ 0, copies identical); needs
  B_WAITMSG_2's ORIGINATED_CTOR_DECL on the tip. See k13/NOTE_REBUILD.txt, full.patch, final_00934920.cpp. INFLIGHT holds 00934920 00935040 0090e090 00934e50.
- R-B3-2 answered (a): hold k13 until B_WAITMSG_2 has landed_as in SHIPPED.tsv; README cites same-compiland (both PDBs), 0x00934E50 // Flags line,
  pk_all NEQ 1->0; REVIEW. Recorded in k13/NOTE_REBUILD.txt.
- k14 B_ACQSELLER_1: binder 0091a9b0 AcquireSeller ported (RELOCATION_MATCH, NEQ 2->0, pa 39/0 vs 0091a750). Headers: CThingCreatureBase.h
  INTERACTION_JOIN (NewCreatureInteraction / AddToCreatureInteraction decls), GFRandom.h RESULT_ARMS (two-arm result). Moves 00662550 0091a750.
  PASS: KIT_B_ACQSELLER_1_GATES_PASS gated at 4133d56178 (stale 0), handed back REVIEW. INFLIGHT adds 0091a750 0091a9b0 00662550.
  FINDING 5: the arm shape of an inlined helper's named result (if/else vs init+if) changes the caller's register for the result.
- At 4133d56178: B_WAITMSG_2 not in SHIPPED.tsv (k13 still held); TRACKROUGH headers not on the tip (k10 + 0x00978250 still held).
- Scope 3 scouting (not started): 009d1bb0 (binder 009d3a20 = fake-namespace STLport vector<pair<ulong,CSoundPair>>::_M_fill_insert with noinline
  helper stand-ins; retail STLport spellings for _M_fill_insert / helpers are in no PDB set (PDBs are Dinkumware): needs a real STLport vector port +
  descriptive names). 0098ccc0 (binder 0098b420 AllocateLights: local CLight/CLightVector/C4DVectorVector models with strong same-TU ctor + __copy
  0x0098C2F0 stand-ins; needs CShaderRenderManager header port + real vector<CLightInfo>, callees 0098CF70 / 0098D360 too). Both are multi-row units.
- B3c stopping (context). W clean at 4133d56178 (gate reset).

## B3d (from ~18:20Z)
- Held checks at 130061d2f2 / 45f5555801: B_WAITMSG_2 not in SHIPPED.tsv; TRACKROUGH headers not on the tip (k13, k10, 0x00978250 still held).
- 0x0098CCC0 family (binder 0x0098B420 AllocateLights) BLOCKED: 0x0098C2F0 is in CX1_owned.txt (pause); porting the binder changes that
  row's binding. Take when CX1 releases it.
- k15 B_BANKFILLINSERT_1 PASS (gated 45f5555801, stale 0), handed back REVIEW. NOTE: 0x009D3A20 is NOT vector<pair<ulong,CSoundPair>>: its
  only caller is the proven vector<CBankFile::CRuntimeData>::resize 0x009D4010, so the whole family is CRuntimeData (fill 0x009D1BB0 respelt
  off the FableWin CSoundPair name). 4 rows, 6 moves. INFLIGHT holds 009d3a20 009d1bb0 009d1d40 009d2450 009d23f0.
- k16 B_SUBDEFSORT_1 PASS (gated 98e7f8020a, stale 0), handed back REVIEW; 4 moves: 0x009B6AD0 __partial_sort binder port (was calling a made-up __sort_heap -> clears 0x009B5AF0 split_fixable),
  0x009B3C00 __make_heap respelt to the STLport <Iter,Compare,T,Distance> order (all other landed __make_heap rows), 0x009B7DD0
  __introsort_loop ported off FableSort_009b7dd0 (binds 0x009B3800 / 0x009B6AD0). All RELOCATION_MATCH, shared COMDATs identical.
  0x009B7DD0 stays split (its caller sort 0x009B84C0 has 5 binders with stand-ins: next family step if wanted).
- 0x009B4D80 reserve (split_fixable): binder 0x009B79B0 CArray<pair<ulong,CSubDefInfo>>::DeallocateUnusedMemory spells V?$pair (local
  class pair); full port needed (CArray.h + fable_containers; self respell V->U, PDB-proven U spelling Ego_r 0x00B0D700); its caller
  0x009AE5F0 binds CArray<SSubDefEntry> (local CDefinitionManager model) -> 0x009B79B0 stays split unless 0x009AE5F0 ported too.
- k17 (scouting only, NOT in INFLIGHT, no kit): 0x009B79B0 CArray<pair<ulong,CSubDefInfo>>::DeallocateUnusedMemory port for 0x009B4D80.
  k17/e8.cpp = rebuild_abi.h + STLP_VECTOR, UNINIT_COPY_FALSE_FASTCALL_PASS26, VECTOR_C, VECTOR_SWAP, VECTOR_RESERVE (+ALLOCATE_AND_COPY,
  ALLOCATE_COPY_DECL, RESERVE_CONST_SOURCE_PASS33), VECTOR_RANGE_INSERT, CArray ORIGINAL_COMPLETE_DECLARATIONS/INDEX_BASE_PASS22, a row-local
  out-of-class noinline _M_allocate_and_copy body (needs a header opt-in: guarded out-of-line body after ALLOCATE_COPY_DECL), row-local
  noinline DeallocateMemory + DeallocateUnusedMemory bodies: RELOCATION_MATCH, reserve / _M_allocate_and_copy copies equal retail
  (0x009B4D80 / 0x009B2780), ONLY NEQ = the _M_range_insert pick-any copy vs 0x009B5310: header body leaves distance/advance out of line
  and calls cdecl __copy_backward_ptrs / __copy, retail inlines distance and calls fastcall 0x009B18E0 / 0x009B1620 (both descriptive
  stand-ins, split_unknown). Also the self 0x009B5310 spells PBU (const iterators) while the port instantiates PAU. Needs: copy/copy_backward
  fastcall noinline opt-ins in the range insert, the iterator constness decided, and 0x009B5310 / 0x009B18E0 / 0x009B1620 / 0x009B2550 / 0x009B5F30
  respelt in the same kit; 0x009B79B0 then still split (caller 0x009AE5F0 = local CDefinitionManager model binding CArray<SSubDefEntry>).
- 0x00BEEB80 (split_fixable): binder 0x00BECBA0 InitialiseCompositeSurfaces is a 211-line local model (CVectorMap<long,CCompositeSurfaceInfo>,
  CCountedPointer, same-TU strong reserve body): full binder port needed. Not started.
- B3d stopping (context). W clean. INFLIGHT (cleaned: committed k12/k14 addrs removed) holds held k10 + k13 addrs + k15 (009d3a20 009d1bb0 009d1d40 009d2450 009d23f0)
  + k16 (009b6ad0 009b3c00 009b5af0 009b3800 009b7dd0).

## B3e (from ~19:15Z)
- Held checks at a0c9449aa1: B_WAITMSG_2 not in SHIPPED.tsv; TRACKROUGH headers not on the tip (k13, k10, 0x00978250 still held).
- k18 B_SUBDEFRESERVE_1 (0x009B4D80 family): binder 0x009B79B0 ported (k18/e1.cpp shape) + selves 0x009B5310 (PBU->PAU), 0x009B1620 / 0x009B18E0
  (SElement12 -> std::__copy / __copy_backward<pair<ulong,CSubDefInfo>*,..,int>), 0x009B5F30 (-> PDB CArray<pair<..>>::DeallocateMemory), 0x009B79B0 self
  V->U (PDB). New fable_containers.h opt-ins: STLP_VECTOR_RANGE_INSERT_POINTER_RANGE (nested in RANGE_INSERT), STLP_VECTOR_ALLOCATE_COPY_OUTOFLINE_BODY.
  All RELOCATION_MATCH/MATCH, pk_all NEQ 0, pa 0 differ. Moves 5 (4d80 fixable->pdb, 5310 unk->descriptive, 5f30 unk->pdb, 2550 unk->std,
  79b0 unk->fixable). 1620/18e0 stay split (binders 0x009B0170 CSubDefPair, 0x009B4650 SValue8 stand-ins). INFLIGHT adds 009b4d80 009b79b0 009b5310
  009b5f30 009b1620 009b18e0 009b2550. Gate started 19:37Z.
- 0x00BEEB80 scouting: binder 0x00BECBA0 self should be PDB ?InitialiseCompositeSurfaces@CEngineInternalPrimitiveMorphInfo@@QAEXABV?$vector@VCEngineTextureMorph@@...
  (Ego_r 0x00AA4D20, FableWin 0x02EE4220); body = new CVectorMap<long,CCompositeSurfaceInfo> reserve(size) / per morph Find in CompositeSurfaces,
  copy info or ResourceBank->InitialiseCompositeSurface(&info) / info.GetCurrentMorph()=morph / Insert(key,info) / Update() / swap. Headers exist:
  CEngineInternalPrimitiveMorphInfo.h (PASS22_STATIC_MESH_RENDER variant has CVectorMap<long,CCompositeSurfaceInfo>), CCompositeSurfaceInfo.h
  (MORPH_PASS26 GetCurrentMorph), sibling row 0x00BECDE0 InitialiseTextureDecals define set. Callee rows are ALL local models with stand-in
  spellings (LowerBound 0x00BED2A0 spelled CSkeletalMorph!, _M_insert_overflow 0x00BEEF90, sort 0x00BEF5C0, _Destroy_range 0x00BA9FD0, reserve 0x00BEEB80)
  -> a port makes the binder emit pick-any copies of all of them: expect a multi-row unit (like k18).
- k18 B_SUBDEFRESERVE_1 PASS (built a0c9449aa1, gated 0f2a441ecb, stale 0), handed back REVIEW. 4b: 25125 includers, 2 differ (kit rows only); 6b 8 identical
  copies; LNK2005 gained 0. INFLIGHT keeps its 7 addrs until main collects.
- Held checks at 0f2a441ecb: B_WAITMSG_2 not in SHIPPED.tsv; TRACKROUGH headers absent (k13, k10, 0x00978250 still held). ANSWERS.md: nothing new.
- 0x00BEEB80 more scouting (NOT started, nothing in INFLIGHT): the binder's callee 0x00B2C460 is via g_pEngineSurfaceCompositionManager (0x01436EAC,
  CEngineSurfaceCompositionManager*), PDB ?AddSurface@CEngineSurfaceCompositionManager@@QAEXAAVCCompositeSurfaceInfo@@@Z, but that self is spelled with a
  stand-in class `CEngineSurfaceCompositionManager_Methods` (split_unknown) -> the unit must respell 0x00B2C460 (+ its HEAD-spelling binders) too, and
  the binder's pick-any copies (reserve 0x00BEEB80 /Gr, _M_insert_overflow 0x00BEEF90, sort 0x00BEF5C0, LowerBound 0x00BED2A0 [spelled CSkeletalMorph],
  __uninitialized_copy 0x00BEDB60, _Destroy_range/__destroy_aux 0x00BA9FD0) must equal retail or those rows get respelt/ported in the same kit.
  Retail 0x00BECBA0 body: reserve on a stack CVectorMap, per element Find (out-of-line LowerBound + inline end/key test), CCompositeSurfaceInfo copy
  (vtable 0x012A8154, count inc), AddSurface on miss, morph assignment into Cache+0x20 (vector operator= 0x006CADE0), push_back/_M_insert_overflow(1,true),
  Dirty=1; after the loop Update() (fastcall sort ecx/edx + comparator byte), then swap + temp dtor folded. Needs a header decl opt-in for
  InitialiseCompositeSurfaces in CEngineInternalPrimitiveMorphInfo.h (PASS22 branch) and AddSurface in CEngineSurfaceCompositionManager.h.
- B3e stopping (context). W clean at 0f2a441ecb (gate reset).
- Next for a successor: 0x00BEEB80 unit above; then 0x009B79B0's caller 0x009AE5F0 (CDefinitionManager::RemoveUnusedMemory, local CArray<SSubDefEntry>)
  to clear 0x009B79B0; 0x009B0170 RemoveSubDef (local CSubDefPair __copy) to clear 0x009B1620; 0x009B4650 __linear_insert (pair<ulong,SValue8> = the
  CSubDefInfo pair; also 0x009B2CB0 __unguarded_insertion_sort_aux) to clear 0x009B18E0; then the alias families listed under "Deferred".

## B3f (from ~20:00Z)
- k19 B_COMPSURF_1 (0x00BEEB80 unit): binder 0x00BECBA0 ported + PDB self; 0x00B2C460 -> PDB AddSurface; 0x00BED2A0 -> CVectorMap<long,CCSI>::LowerBound
  (DESCRIPTIVE one-source:caller-binding; off the ICF'd CSkeletalMorph name); 0x00BED440 Option S thin row of 0x00BECBA0 (header-inline ctor amendment).
  5 header opt-ins (CVectorMap SWAP, CEIPMI COMPOSITE_SURFACES, CESCM ADDSURFACE, CCSCache/CCSInfo SETCURRENTMORPH) + 2 asserts pinned (pin_asserts.py).
  HAND: 01436eac global (g_pResourceBank -> NEngineInternal::GPSurfaceCompositionManager), 00bed440 local ??0CCountedPointer map line.
  Built at 8a755922e2: 4 rows proven, --headers 3 differ (kit rows), OPTION_S 1, moves 5. Gate started ~20:50Z.
  INFLIGHT: 00becba0 00b2c460 00bed2a0 00bed440 00beeb80 00beef90 00bef5c0 00ba9fd0.
- c08aa7a7c9 on the tip: new headers CThingFilter_HasTrackName.h + CAIStateGroup_NonVillageGuardPatrol.h (= B_HDR_TRACKROUGH_1?) -> recheck k10 / 0x00978250.
- Coordinator: A's batch-3 ruling (3) lets B carry 0x0098C2F0 -> 0x0098CCC0 / AllocateLights family open after k19 (INFLIGHT first; README cites
  "carried under A's batch-3 ruling (3)").
- k19 B_COMPSURF_1 PASS (built + gated 8a755922e2, stale 0), handed back REVIEW. First gate stopped on the thin row's no-home ??_GCCompositeSurfaceInfo
  (vtable slot 0) -> NOHOME_BOOK addr:00beda30 (landed agree_pdb row). INFLIGHT adds 006cade0 01436eac (targets).
- k10 B_TRACKROUGH_1 PASS (built + gated 8a755922e2, stale 0), handed back REVIEW. Rebuilt on the landed headers: row 0x0093CC60 + guard define; new HAND line for
  vftable 0x0125A894 (local ??_7CIntelligentPointerTrackNode -> CIntelligentPointer<const CThingTrackNode>) -> 2nd move; dropped an identity HAND line for
  0x0093CDB0 (census step 3b read it as RESIDUAL). INFLIGHT adds 0125a894.
- GOTCHA (mine): gate.sh resets W; running rb.sh after a gate without re-applying the patch overwrites kNN/edits.patch with an empty one
  (recover from $FABLE_KITS_OUT/<KIT>/logs/edits.patch).
- 0x00978250 scouted: binder 0x00977C40 Guildmaster::OnActivate's local filter "CThingFilter_HasTrackName" is really CThingFilter_HasScriptName
  (retail self + engine/CThingFilter_HasScriptName.h exist); the template row 0x00978250 is itself an aliased local model (twin of 0x0096BCB0). Port
  of 0x00977C40 needs the template body in-TU noinline (precedent: CThingSearchTools.h ROUGHAREA_TYPEDLOCAL, row 0x00969E70). Not started.
- k20 B_ALLOCLIGHTS_1 (0x0098CCC0 family, 0x0098C2F0 carried under A's batch-3 ruling (3)): binder 0x0098B420 ported (k20/c1.cpp: STLP_COPY,
  COPY_NOINLINE, VECTOR_SIZECTOR_VISIBLE_NOINLINE, ERASE_RANGE_OUTOFLINE [NOINLINE emits a differing erase copy], CARRAY, POOL FREEALL + new opt-ins
  CSHADERGENERICLIGHT_CTOR / CSHADERRENDERMANAGER_CLIGHTINFO_CTOR; resize target = LightAttenuations +0x1A0): RELOCATION_MATCH, NEQ 0, copies EQ at
  0x0098CCC0 / 0x0098C2F0 / 0x0098DA90. Self 0x0098C2F0 -> std::__copy<CLightInfo*,CLightInfo*,int> (k20/d1.cpp, MATCH, DESCRIPTIVE). First build:
  160 includers differ (CShaderGenericLight.h size assert moved) -> pinned; rebuilding. INFLIGHT holds 0098b420 0098ccc0 0098c2f0 0098cf70 0098d360.
- k20 B_ALLOCLIGHTS_1 PASS (built 962cc911d8, gated f9e63c1f91, stale 0), handed back REVIEW. 2 moves (0098c2f0 -> agree_descriptive, 0098ccc0 -> agree_pdb).
  Next in family: 0x0098CF70 / 0x0098D360 stay split via binder 0x0098B2C0 (CLightGlobalArray stand-ins) -> port 0x0098B2C0.
- main: B_COMPSURF_1 (1e71cd3f1a) and B_TRACKROUGH_1 (7ae4a00677) committed -> their addresses removed from INFLIGHT.
- A notes (ANSWERS.md): funclet rows grade on the parent's $L block since ff0cbbac5e (re-sync before gating funclets); a debt copy that changes but
  stays NEQ counts as gained in step 5.
- Still held at f9e63c1f91: k13 B_KIDTAGRUN_1 (no ORIGINATED_CTOR_DECL on tip); scope 2 (0x009AE5F0, 0x009B0170, 0x009B4650/0x009B2CB0) wait for
  B_SUBDEFRESERVE_1's opt-ins (RANGE_INSERT_POINTER_RANGE absent on tip).
- B3f stopping (context). W clean (gate reset). INFLIGHT: held k13 (0090e090 00934920 00934e50 00935040) + k20 (0098b420 0098c2f0 0098ccc0 0098cf70 0098d360).
