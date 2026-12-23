# KITS3: kits for PART3.tsv (SR30)

Marks: 1 = nothing defines the bound name, or several rows define it strongly; 2 = the bound name also stands for another
address; 3 = one definition, only a worse spelling. Names and rows per kit: PLAN3.tsv. Drafts: <plans>/src3/<DIR>/.
What a check means here:
- grade: single compile, one at a time. K3_1 in an overlay tree with all kit sources and headers in place (thin rows read the new
  owner text); the other kits in the coordinator tree with the header overlay.
- targets: every call and data reference of the graded function against the retail address (SR30/oo/k/tgt.py). WRONG = the name is
  known only at another address. NEW = the name is known nowhere yet; each NEW name was looked at by hand.
- copies: names a row gains against its cached HEAD object, bytes against retail (delta.py, gain.py). Rows without a cached HEAD
  object count every copy as gained.

## K3_1 ATEXIT (class S, no caller of the thunks, mark 4; the initialisers and data names are what it closes): READY, 39 rows
Drafts: src3/ATEXIT/src and include/engine. Lines (selves, calls, sources, thin rows, tests, moves): K3_1_lines.tsv.
- ATEXIT_3: 01219eb0 0121f3f0 0121f410 0121f490 01224310, thin 012288d0 01229e40 01229e60 01229ef0 0122aa80; 007fdeb0 007fdf60
- ATEXIT_2: 0121e3e0 0121e3f0 0121e410, thin 012294f0 01229510 01229530; 006e4b90 006e3ec0 006e31e0
- ATEXIT_4: 0121a8b5 0121ec80 0121ee20 01223ef0 012243c0 01224420, thin 01228f14 01229990 01229ab0 0122a660 0122aab0 0122aaf0;
  00716b30 00716de0
- Added by the check, only their data or parameter names change: 006e2b70 006e3440 006e37d0 (NSpeechGainManager), 00406df0
  (CUserProfileManager::Release). They can be left out; then 0x013BAB8C, 013BAB94, 013BABA0, 013BABA4 and 013B7D4C keep a second name.
- Form: the initialiser defines the real static; the exit thunk is a thin row of it with self `_$E2` (landed model 01228bf0).
- Headers: engine/NSpeechGainManager.h (four externs renamed, no macro: LastUpdateFrame LayerCount ActiveDialogue LayerResponseTimes; the
  only landed sources that use the old header names are 006e31e0 and 006e3ec0, both in the kit). Add-only, off by default:
  CTCShapeManager.h, CPhysicsMesh.h, CIPhysicsFacesSegmentBase.h, CUserProfileManager.h (FABLE_RETAIL_CUSERPROFILEMANAGER_PCLASS_MEMBER;
  a macro of its own because 00401b80 uses _RELEASE: it was compiled with the edit and still matches).
- 0121ec80 (reworked) uses engine/NTCScriptedControl_CActionTalkBase.h, with one add-only, off-by-default opt-in in it:
  FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS. 38 rows and 38 tests reach that header; none sets the macro. The rows 00716b30 and 00716de0
  keep the local view that they have at HEAD.
- lmpre: 0 new models, OK. Step 3b: no table line of another row; three text hits, reasons in K3_1_residual_ok.tsv (for RESIDUAL_OK.tsv).
- closes.py count: 14 addresses of OPEN.tsv have one name after the kit (the 14 thunks).
- Grade: 39 of 39 RELOCATION_MATCH. Targets: none wrong. NEW names are only the statics of the kit and the two respelt parameter lists.
- Tests: 39 of 39 PASS. 006e31e0 needs the respelt test src3t/006e31e0_test.cpp (the landed one uses the old header names).
- Copies: none gained that differs. Six landed homes get further equal copies: 0040f170 004b8940 004b96f0 00cd2d0b 0040dca0 0040f1b0, all
  explicit instantiations. 006e3440 keeps the unused differing copy of 00a01b50 that its HEAD object has.
- Stays split afterwards (rows outside the kit, see stays_open in the lines): 004b8050 006e4b90 007fdeb0 013b8b40 013bad18 013bad80 013baef8
  013baefc 013d2d48.
- Not tested: the gate itself, and how it counts the statics that an initialiser and its thin row both define (as in the landed model).
- Order: ATEXIT_3, ATEXIT_2 with its header and the three followers, ATEXIT_4.

## K3_2 SOUND AND ENGINE DESTRUCTORS (class S, mark 1): GIVEN TO B7 (B_SOUNDDTORS_1)
- SALRENDER_DTOR: 00c554c0 00c554f0 00c55520 00c55550 00c55580 00c555b0 (homes 00c554e0 00c55510 00c55540 00c55570 00c555a0
  00c555d0 stay as they are)
- CODA2DSOURCE_DTOR, CODA3DSOURCE_DTOR: 00c3d8b0 00c3d910 (homes 00c3d0d0 00c3d0e0)
- LIBPK_AUDIOFORMAT: 00c2d9a0 (home) 00c1e500 (caller)
- CMULTI_ENGINE: 00a55400 00b38cc0 00b86510 (homes 00a555c0 00b38d10 00b866a0)
- 00c449a0: OPTIONAL and unclaimed. Only its callee name is cured by SR30/oo/w/src/00c449a0.cpp (RELOCATION_MATCH); its own name
  stays the made-up CLandscapeBackgroundPatch one, so it still needs a name decision before it may land.
- Sources: <lane>/. Flags: 00c3d8b0 00c3d910 00c1e500 need their catalog flag /EHsc.
- DONE by SR30 (07:55): all 13 rows compiled again at HEAD, all RELOCATION_MATCH.
- DONE: descriptive lines of 00c554e0 00c55510 00c3d0d0 00c3d0e0 are in descriptive_names.tsv (lines 3084, 3085, 3090, 3091); the other
  four SALRENDER homes were not looked up.
- DONE: census of the object cache. No landed row outside the kit defines or refers to an old self of the kit. Landed rows that also
  define a NEW self or a home:
  - ??_EC3DAnimation2 adjustor (00a55400): 00a4eec0; ??_G home 00a555c0: 00a4ee10 00a4eec0
  - 00b38cc0: 00b33520 00b33b50 00b38d10; home 00b38d10: 00b33520 00b33b50
  - 00b86510: 00b84390 00b84470; home 00b866a0: the same two
  - 00c3d8b0 00c3d910: 00c3dfd0. Homes 00c3d0d0 00c3d0e0: no other definer
  - six SALRENDER selves and homes: 00c55070 00c55090 00c550b0 00c550d0 00c550f0 00c55110 00c55270 01216180 0121618b 01216196 012161a1
    012161ac 012161b7 012161c2 012161cd
- NOT DONE: the bytes of those copies against the new selves (FACTS says equal for the homes only), the tests, the lines table.
- LOOK AT: 00b38cc0 (thin row of 00b33b50) emits differing pick-any copies of 00b33520 (~CEnginePrimitiveRenderer) and 00b38bb0
  (_M_insert_overflow); 00b86510 (thin row of 00b84470) one of 00b84390 (~CEngineSubPrimitiveRenderer). The stand-in texts at HEAD have
  none of them, so the two rows GAIN them. They come from the owners' landed text, which the kit does not edit (00b38d10 is landed as
  the same kind of thin row of 00b33b50). Whether the gate counts them as the owner's debt I have not tested.

## K3_4 CALLERS (class S, mark 1): READY, 25 rows
Drafts: src3/CALLERS/src and include/engine. Lines (selves, calls, sources, tests, moves): K3_4_lines.tsv.
- 00a5d4d0 (home, private in both PDBs) with 0098acf0 0098b860; engine/CShaderResource.h moves one line, no macro
- 00a629a0: 009c3250 009c32c0 009c5650 009d5440 009d54a0 009d5530 009d5580 009d55d0 009d5670 009d5b60
- 00a206f0 (home) with 00a21c30; 00a49f20 and 00a4a3d0: 00a49240; 00a61fb0: 00a5d620
- 00b833f0 (home) with 00b81e60 00b84030 00b83d30. 00b83d30 was missing in the plan: it calls the spelling the home has today
- 00bef5c0: 00bef810 (own name too, CVectorMap<long, CCompositeSurfaceInfo>::Sort); 00bf5db0 00bf5ea0: 00bf5ea0 00bf44a0
- 00bf6130 00bf6160: 00bf6d50; engine/CLandscapeBackgroundTreeNode.h, one add-only declaration behind a macro nothing at HEAD sets
- Grade in the overlay tree: 25 of 25 MATCH or RELOCATION_MATCH. Targets: none wrong. The one NEW name is _M_fill_insert in 00a49240; the
  landed home 00a4a3d0 has exactly that spelling. Copies: none gained that differs (5 rows have no HEAD entry in the census cache).
- Tests: 25 of 25 PASS. 00bef810 needs the new text src3t/00bef810_test.cpp: the landed one calls the stand-in
  CGuiVarTransferBool_TransferToGui. It prints the row's present PassPattern TRANSFERTOGUI_OK, so build_candidates.ps1 needs no edit for it.
- CShaderResource.h: 51 landed rows include it, no header and no test does (00a5d7a0 only names it in a comment). Each was compiled with
  the HEAD header and with the new one: 50 objects are the same in code, relocations and symbols. 0098acf0, a row of this kit, has the same
  bytes and one other relocation name, ?Initialise@CShaderResource@@AAEX... for QAEX. Results: SR30/oo/k/hdrcmp.log. The rows:
  0098acf0 0098cee0 0098c030 009be210 00a5d720 00a5d5f0 00b2cb40 00b33b50 00b38d10 00b3cb30 00b5a1d0 00b5f090 00b5c460 00b5bbc0 00b52250
  00b56690 00b69000 00b61a20 00b625e0 00b73760 00b8d780 00b8f930 00b86c00 00b89050 00b891b0 00b89080 00b8b5b0 00b99d90 00b9ece0 00bad040
  00babb50 00ba9270 00bb5040 00bb18e0 00bba480 00bbbba0 00bb6e00 00bb9980 00bbeaf0 00bc7b20 00bcff10 00bce070 00bce630 00bc7e90 00bc4d90
  00bc34d0 00bc14e0 00bc2260 00bc6b50 00bc7b00 00bd8660
- 00bf44a0: the helper Add is gone. It uses the shared push_back with FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31 (forced expansion) and
  `#pragma inline_depth(0)` round the third call: 208 bytes, RELOCATION_MATCH. Other trials: the macro without the pragma 196 bytes,
  plain push_back 223 (if chain) or 184 (switch).
- 00bf44a0 keeps its stand-in for push_back 0x00BF5FE0 in this kit, as at HEAD; K3_14 replaces it.
- Stays split afterwards, through rows outside the kit: 0098b860 (00b3b5d0), 00a62920 (009d6490 009c4120), 00b83d30 (00b81d60),
  00bf6d50 (00bdc150).
- Not tested: the gate itself.

## K3_12 CHUNKED FILES (class S, marks 1 and 2): READY, 17 rows (B4 builds it as B_CHUNKEDFILE_1; PLANS/K3_12.md)
- 00aa7710 added as a thin row of 00aa8830: as a unit of its own it defines ??1CChunkedFileChunk@@UAE@XZ strong beside 00aa75c0. Full run with 17 rows: 17 of 17
  match, tests PASS, no wrong target, 72 used copies all equal, selpick 0 STOP 0 LOOK.
Drafts: src3/CHUNKEDFILE/src and include/engine. Lines: K3_12_lines.tsv. LAST IN ORDER: closes.py counts 2 addresses (00aa7590 00aa8490).
- Reworked: 00aa8490 00a9a2e0 00a9ce20 00a9c960 use engine/CChunkedFileSuperChunk.h; it gets one add-only, off-by-default opt-in,
  FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_REMOVEALLSUBCHUNKS (143 rows and 29 tests reach the header, none sets the macro). Graded and tested again.
- lmpre: 0 new models, OK. Step 3b: 12 old names, no table line and no text left outside the kit.
- 00aa7590 00aa75c0 00aa76d0: thin rows of 00aa8830, which defines all three bodies strongly at HEAD already. `// Flags: /GS` as the owner;
  without it the owner's body in them differs from retail. 00aa8830 is not edited.
- 00aa8490 (home of ~CChunkedFileSuperChunk) with 00a9c960 00a9a2e0 00a9ce20
- 00a98ab0 00a9a8c0 00aa9670 00aae0b0 00aae400 00abc8e0 00abfbb0: each holds a differing 5-byte implicit copy of that destructor at HEAD;
  they only declare it now, and the copy is gone.
- 00aa7850 and 00aa83b0 get their own PDB names and the shared headers instead of the _Retail classes. 00aa83b0 is the private copy
  constructor ??0CChunkedFileSuperChunk@@AAE@ABV0@@Z: it hands ChunkType (+4) of its argument to the base constructor. It was landed as a
  constructor from a made-up SChunkInfo.
- Grade in the overlay tree: 16 of 16 RELOCATION_MATCH. Tests: 16 of 16 PASS, no new text. Targets: none wrong; the one NEW name,
  RemoveAllSubChunks, is the Leaf of its landed home 00aa8400. Copies: none gained that differs (2 rows without a HEAD entry in the cache).
- New-self check 2026-12-23: 00ac4fe0 (landed, outside) holds an unused pick-any copy of ??1CChunkedFileChunk@@UAE@XZ, which 00aa75c0 emits strong; step 6b stops
  on it. B4's text p9_b4/k10/src/00ac4fe0.cpp declares the destructor and has no copy: it lands before this kit or in it.
- Stays split afterwards: 00aa75c0 (00aa7370 has a non-virtual ~CChunkedFileChunk on a class of unknown name).
- Not tested: the gate itself, for this kit and the two below.
- CHANGED 2026-12-23 after A's class tables: 00a9a2e0 is ??_GC3DAnimFileRootChunk@@UAEPAXI@Z, 00a9ce20 is ??_GC3DMeshFileRootChunk@@UAEPAXI@Z
  (new texts on the shared headers; both match, class table check OK). Rerun of the kit queued; take the texts only after it.

## K3_3A PARTICLE SYSTEM, rows that go alone (class S, mark 1): READY, 21 rows (B6, within B_ATEXIT_1)
- READY run 2026-12-23 (21 rows): 21 of 21 match, tests PASS, no wrong target, 33 used copies equal retail, 1 as at HEAD; lmpre 0 new models OK, vtpre OK (6 rows),
  selpick 0 STOP 0 LOOK. New-self check: 7 outside copies of 00af7210 00af6e10 00af6690, all identical.
Drafts: src3/PARTICLESYSTEM/src, only these rows, and include/engine. Lines: K3_3A_lines.tsv. No owner is edited.
- closes.py count: 7 addresses of OPEN.tsv have one name after the kit: 00af0d00 00af3f30 00af3f70 00af6120 00af6690 00af6e10 00af7210.
  00af6f90 has one name in the head pairs already.
- Reworked to the shared headers: 00aed1b0 00aed220 00af4360 00af4530 00af6690 00af5900 00af7210 00bc67d0 00af58a0 00af58d0 00af5690.
- Three headers, all add-only and off by default, no user of the macros at HEAD: CParticleEmitter.h (..._HASALLOCATED, two declarations),
  CPSCBase.h (..._SETPARTICLESYSTEM, the PDB inline SetParticleSystem), CComponentInstance.h (..._CTOR). Only 00aed1b0 00aed220 need the
  first and only 00af4530 the other two: those three rows can go in a second step if the header rebuild is unwelcome.
- lmpre: 0 new models, OK. Step 3b: no table line of another row; text hits with their reasons in K3_3A_residual_ok.tsv.
- 00af5330 (DeleteParticle) is OUT: its old name for 00af5090 is also defined by the landed object of 00af56e0, so step 3d would report an
  orphan. It goes with 00af56e0. Its draft with the shared header is in src3/PARTICLESYSTEM/src and matches.
- 00af10e0 (~CParticleEmitter) is IN: it bound SUpdateParameters::~SUpdateParameters, a name the kit takes off 006e2500. It uses
  engine/CParticleUpdateParameters.h now.
- 00af5900 declares only the __destroy_aux instance 0x00AF6F90, so that its copy of 006e2500 has retail's bytes.
- 00aed1b0 00aed220 (call 00af3f30 00af3f70), 00af4360 00af4530 (00af6120), 00af7210 00bc67d0, 00aeefe0 00af0d00, 00af6e10 00af7730
  00af6690, 00af5900 (00af6f90)
- Own names put right on the way (all in both PDBs): 00aed1b0 is HasAllocatedParticles, not HasAllocatedDecals; 00aed220 HasAllocatedDecals;
  00aeefe0 DatabaseCopy(const CParticleEmitter&) in the namespace; 00af5900 the virtual destructor.
- Added for them: 00af0650 (DatabaseClone, calls 00aeefe0), 00aee180 00aee1e0 (the two GetPParticleSystemFromName), 00af7cc0 (thin row of
  00af5900, its ??_G).
- 00af58a0 00af5690 00af58d0 call ClearParticle and ClearDecal by the names that 00af5090 and 00af5430 define at HEAD.
- Grade in the overlay tree: 20 of 20 RELOCATION_MATCH. Tests: 20 of 20 PASS, no new text. Targets: none wrong. NEW names: LowerBound in
  00af4360, which is the Leaf of the landed home 00af60c0; AddParticleSystem in 00aeefe0, the PDB name of 00aeef40, whose self is
  Add@CGuiVarTransferStruct (K4_2): that link stays broken, as at HEAD.
- Copies: none gained that differs (4 rows without a HEAD entry). 00af4530 emits a differing unused copy of 00af5e10, as at HEAD.
- Stays split afterwards: 0099a2e0 (00904540 00a006e0 00aab9a0), 006e2500 (006e2550, another spelling), 00aeef40, 00af5090 (00af56e0 00af5330),
  00af5430 (00af5770), 00af58d0 (00aed1e0).
- For the owner of 00af5430: its `// Leaf:` comment has the _List_val spelling, its object the right one.
- 00bc67d0 keeps HEAD's name in this kit: account C takes its real name with 00bc64f0 and the class tables (C_IPRIM). My draft for it and the two
  header drafts lie in <lane>/qd and qdi.
- ADDED 2026-12-23: 00af4e10 (the constructor, 21st row). It writes its own differing copy of 00af7cc0, the deleting destructor; the new text
  declares the destructor. It matches and the copy now equals its home (B6's text without the word virtual gives the same object).

## K3_14 WATER PATCH VECTOR (00bf5fe0; in no PART list): READY, 2 rows, after K3_4
Drafts: src3/WATERVEC/src. No header edit. Lines: K3_14_lines.tsv. closes.py count: 0 alone; it takes the stand-in out of 00bf44a0.
- Both rows use engine/C3DBoundingBox.h now. lmpre: 0 new models, OK. Step 3b: clean.
- 00bf5fe0 is push_back of std::vector<std::pair<C3DBoundingBox, CWaterPatchMesh*> >. The element type is that of the landed overflow
  00bf5ee0, which it calls; both PDBs have vectors of that pair. No PDB lists this push_back in the STLport spelling (Ego_r has it as
  CArray::push_back), so the name rests on the element type and on the vector spelling of 00bf5ee0 and 00bf5ea0.
- vector::push_back or CArray::push_back? The members are CArray, and the PDBs list only the CArray form for both element types (Ego_r
  ?push_back@?$CArray@U?$pair@VC3DBoundingBox..., FableWin ?push_back@?$CArray@PAVCWaterPatchMesh@@...). Measured with
  FABLE_RETAIL_CARRAY_PUSHBACK_NOINLINE: for 00bf5fe0 the CArray form is a 5-byte jump to the vector form, which has retail's 88 bytes, so
  the vector form is right. For 00bf5ea0 (K3_4) both forms give retail's bytes: the bytes do not decide. "two PDBs" in PLAN3 for its
  vector form is wrong: no PDB lists that form.
- 00bf44a0 on top of its K3_4 text: the four lists have their Ego_r names (the row called them descriptive names); the stand-ins SBoxedWaterPatch and CBoxedWaterPatchVector and the differing strong body are gone. push_back
  of the pair vector is a declaration; the pair constructor is a forced member specialisation in the row, because retail expands it
  (208 bytes, match; a plain one is called, 180 bytes).
- Grade: 2 of 2 RELOCATION_MATCH. Tests: 2 of 2 PASS, new text src3t/00bf5fe0_test.cpp. Targets: none wrong. Copies: none gained that differs.

## K3_3B PARTICLE SYSTEM, the rest: 8 rows, run queued (00af5090 00af5330 00af56e0 00af5430 00af5770 00af7c10 00af7c80 00af7ca0)
Drafts: src3/PARTICLESYSTEM (with K3_3A, same headers). All eight match in single trials.
- 00af5770 and 00af7c10 are thin rows of the unit 00af5430, 00af56e0 of the unit 00af5090. With K3_3A this closes 00af5090, 00af5430, 00af7c10.
- 00af7ca0 is ?Delete@CDecal@NParticleEngine@@UAEXXZ (two PDBs, slot 0 of 0x0129F4FC); 00af7c80 is ??_GCDecal@NParticleEngine@@QAEPAXI@Z
  (FableWin; was named for CEngineSubPrimitiveGameMesh).

## K3_6 QUADRICS (class S, unit of the quadric optimiser): READY, 24 rows, after K3_SHARED and after C_LOCALBODIES_1 (cures 00ac96e0)
- 00aca830's differing copy of 00ad6740 behaves the same: K3_6_DIFFCOPY_OK.txt and K3_6_DIFFCOPY_REF.tsv. So the kit need not wait for C_STLOPTIN_1.
Drafts: src3/QUADRICS/src. Lines: K3_6_lines.tsv. Lands after K3_SHARED (00ad5240 closes with it). No header edit.
- READY run 2026-12-23: 24 of 24 match, tests PASS, no wrong target, 181 used copies equal retail, 4 as at HEAD, lmpre 3 new models OK, vtpre OK,
  selpick 0 STOP (39 LOOK: the unused ?CTCCarryable_OnKill), closes 24 (all PART3), no name split anew.
- Homes that go from strong to pick-any: 00ad22c0 (outside copies 00ac97d0 00ad2f60 00ad3960 00ad39a0 00ad3e30, all equal and used); pick-any already
  at HEAD: 00ad6420 (00ac97d0 equal, used), 00ad6740 (00aca830 DIFFERS and used until C_STLOPTIN_1 has landed).
- Added, because after the kit they would have had a second or a differing copy of a home: 00ac92c0 (strong stand-in body under the name of
  00ac7ff0; now the landed body, pick-any), 00acdb80, 00ac8ae0, 00aca830 (used differing copies). Single trials match, copies equal.
- 00ad22c0 = _Rb_tree::clear, 00ad2e80 = map::clear: both lie between functions of the quadric optimiser (the unit of this kit).
- 00ad54f0 and 00ad7e80 drop their Flags line.
- 00aca830 is NOT in this kit any more: C's one line (FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY, C_STLOPTIN_1) removes its differing copy of
  00ad6740 as well; tried, the row matches and no used copy of a home of this kit differs. So K3_6 lands after C_STLOPTIN_1.
- 00ac92c0: its copy of 00ac82a0 has the landed body now and equals the home (it had become 192 bytes against 180 at HEAD).
- 00ac96e0 (outside, unchanged) keeps a strong 23-byte stand-in under the name of 00ac92c0, as at HEAD: a second strong definition, for a later kit.
- Proof that 00ad22c0 / 00ad2e80 lie in one unit: the members of COptimisedPrimitive and COptimisedMesh (00ac7200..00ace600) lie below them, the
  generated functions of COptimisedVertex, COptimisedSubMesh and COptimisedPrimitive (00ad7260..00ad8810) above. Nothing in the image refers to
  either. Lower = _Rb_tree::clear, higher = map::clear (EXTRA_RULES, container functions of one unit).

## K3_SHARED (class S, one stand-in name on many rows): READY, 55 rows, before K3_6
Drafts: src3/SHARED/src and include/engine; new test text src3t/00aacd80_test.cpp. Lines: K3_SHARED_lines.tsv.
- 55 of 55 match, tests PASS, targets none wrong; 52 used copies, all equal retail; lmpre 3 new models, OK (0098c8a0 CInitialisedValue in
  the anonymous namespace as in FableWin; 009f0080 and 009f00f0 only emit helpers); vtpre OK; selpick 0 STOP.
- closes.py count: 50 (30 of PART3); no name split anew. Touched and still split: 0099b510 0099eae0 0099ec30 (callers outside the kit).
- Clear pairs (lower = tree, higher = container); unit evidence = the landed names between the two addresses:
  009aabe0/009ab640 bank file manager maps; 009eef90/009ef2e0 and 009efa10/009efdb0 console maps; 00a21b20/00a22060 A* navigator states;
  00ad5e90/00ad6560 quadric optimiser; 00b964c0/00b96a10 engine scene and scene grid.
- 00923cb0 = CTCKrakenTentacle::IsReadyToRise (FableWin; reads TickToRise +0x34), not CTCShotDefinitionBase::IsToDie (007bed10).
- Headers: CCodeSectionManager.h, CTCKrakenTentacle.h (add-only), new NParticleEngine_CRegisteredPSCInfo.h. Preprocessed text of all
  landed users (16 + 3 rows) is the same as before.
- 00a3f470 is OUT (coordinator, 2026-12-23): neither Ego_r.pdb nor FableWin.pdb has a pair record with CSoundAtmosChannelLH, and Ego_d has no name.
- 00b97d90 / 00b98040: A accepts the one-object proof (EXTRA_RULES, RC1); the pair lands with B6's B_BANKTREES_1. The table of CEngineScene
  (0x012A3E68) is stored only in 00b94a80 and 00b94b50, so 00b94a80..00b98a10 (its deleting destructor) is one object; both twins lie inside.
- New-self check 2026-12-23: 189 outside copies, 184 identical; 5 unused ones differ and are as at HEAD: 009b8990 in 00a38fe0 00a39010, 009b8ab0 in 00a39010,
  009e7ec0 in 009e5c30 009e5c60.

## K3_HOT (the HOT lines of K3_5, K3_10, K3_13 and the calls that belong to them): READY, 38 rows
Drafts: src3/HOT/src and include/engine. Lines: K3_HOT_lines.tsv, K3_HOT_residual_ok.tsv.
- READY run 2026-12-23 (38 rows): 38 of 38 match, tests PASS, no wrong target, 171 used copies equal retail, 25 whose name leaves the address, 9 as at HEAD;
  lmpre 0 new models OK, vtpre OK (27 rows with a class table), selpick 0 STOP 2 LOOK; closes 12 (all PART3), no name split anew.
- 00ab3b10 added after that run (38 rows): its used copy of ??_GCVertexShaderInput (home 00ab4690) called ~CBaseClass, because its class did not declare
  ~CVertexShaderInput. One added line; matches, copy IDENTICAL (comdat_cmp). The earlier note here, that this copy was equal, was wrong: that check read no target.
- Homes that go from strong to pick-any with outside copies: 00a98600 (00a92900 identical, used).
- Headers: CVertexShaderInput.h add-only (new macro that no landed file sets, two landed users); new: CVertexStreamConverter.h,
  N3DPrimitive_CVertexShaderInputStatic.h, N3DPrimitive_CVertexShaderInputAnimated.h, NParticleEngine_CParticleEmitterInfo.h.
- First run 33 of 33 match, tests PASS, targets none wrong; lmpre stopped it. 13 rows were then moved to shared headers (three new headers, one
  add-only opt-in in CVertexShaderInput.h) and match in single trials.
- 2026-12-23: 00af2010 00b2d330 00cbf9cf 00a910e0 added (now 37 rows). They bind the right names already but run their own differing copies of
  00af1b30 / 00af1c70, 00b2ec80, 00cd2b1c, 00a98760 / 00a987b0; single trials match with equal copies or none.
  00ab4690 is ??_GCVertexShaderInput@@UAEPAXI@Z (class table 0x0129EA08, PDB).
- New header NParticleEngine_CParticleEmitterInfo.h (one model for 00af1b30 and 00af2010). K3_HOT_vt_gone.tsv: the class that HEAD calls CVertexFormat
  in 00a98760 and 00a987b0 is CVertexStreamFormat (table 0x0129D578, RTTI); put the file into the kit folder as VT_GONE.tsv for vtpre.sh.

## K3_8 LIPSYNC AND ANIMATION: READY, 33 rows, one kit with K3_6 (B6)
Drafts: src3/LIPSYNC/src. No header edit. Lines: K3_8_lines.tsv. closes.py count: 15; 0099ec30 and 00a376a0 stay split.
- READY run 2026-12-23 (33 rows): 33 of 33 match, tests PASS, no wrong target, 52 used copies equal retail, 6 as at HEAD, 3 whose name leaves the address, 2
  unreferenced; lmpre 1 new model OK, vtpre OK (4 rows with a class table), selpick 0 STOP 2 LOOK (??1CClassFactory@@UAE, unused);
  closes 15 (all PART3), no name split anew.
- Homes that go from strong to pick-any with outside copies, all equal and used: 00a11210 (00a12ee0 00a13720 00aab570), 00a32020 (00a2f740),
  00a49c10 (00a4ac60). Pick-any already or without a name at HEAD, equal and used: 00a33d90 and 00a34950 (00a2f740), 00a4aa10 (00a495f0 00a4af00 00a4b020),
  00a4aa70 (00a495f0 00a4b020). Differing and used, as at HEAD: 00a38080 (00a373b0, the same name at HEAD).
- 00a39610 added (33 rows): its copies of 00a39460, 009b3100 and 009b25c0 are byte for byte the homes. 00a39a00 is untouched; its stand-in keeps the
  name split of 00a39610 (SR28). Local model: stlport/fable_containers.h cannot be used, its opt-in _M_range_insert calls the tagged __copy directly where
  retail calls std::copy (00a39460); so __copy, __copy_ptrs and __copy_backward are repeated in the row. lmpre for this row alone: "1 row sources, 0 new models, OK".
- 00a38080: one merged text (shared header engine/CBaseClassNonCopyable.h of SR28's text, list destructor with body of mine); only in this kit.
- 2026-12-23: 00a33510 added (now 25 rows): it ran its own differing copy of 00a32170. Run queued.
- 00a3d380 also defines FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32 (landed opt-in): the class overrides GetType and Validate, so the table of
  C3DAnimationStateAlpha (0x01265128) names 0070fe20 and 00a3be20.
- 2026-12-23, second round: 00a13650 00a26830 00a26aa0 00a26ad0 00a2d650 00a2def0 00a38080 added (now 32 rows). They ran differing copies of 00a11210,
  00a23f30, 00a2cfe0, 00a290e0 and 00a37af0; cured, all match in single trials. 00a2d770 (landed, thin row of 00a2d650, text unchanged) follows:
  it needs the OPTION_S line in K3_OPTION_S.tsv.

## K3_7 SCRIPT HEAPS: 19 rows (00cd2ae2 00f37970 added), NOT READY: STOP 00cd3e7b, see PAUSE_SR30.md; after B_CALLERNAMES_7 has landed
- READY run 2026-12-23: 17 of 17 match, tests PASS, no wrong target, 97 used copies equal retail, 59 as at HEAD; lmpre OK, vtpre OK (2 rows), selpick 0 STOP
  0 LOOK; closes 9: 00cd25e8 00cd2613 00cd2725 00cd2afd 00cd2e65 00cd2e90 00cd3625 00d34ec0 00f37ad0. Only outside copy: 00f37ad0 (00f37f60, identical).
- 00cd3a79 (push_back of the CScriptGameResourceObjectScriptedThingBase vector) added as the 17th row.
Drafts: src3/SCRIPTHEAPS/src and include/engine (four add-only opt-ins). All 11 match in single trials. 00f37d30 is open.
- ADDED 2026-12-23, callers that ran their own differing copies: 00cd36df 00cd378d 00cd3dcd 00d35020 00f381f0 00cbfb7d.
- 00cbfb7d: my text is src3/SCRIPTHEAPS/src/00cbfb7d.cpp = HEAD's text plus two lines after the declaration of ~vector<CScreenFilterSThingByPass>
  (explicit specializations declared for _M_clear of the two vectors). It goes on top of B_CALLERNAMES_7 (B_CUTSCENECOPY_1 edits the row too:
  whatever lands first is the base). It KEEPS the unused 5-byte copy of map<CCharString, CScriptGameResourceObjectScriptedThingBase>::clear,
  the same bytes and target as at HEAD, so 00e2a900 needs no row of its own.
- 00cfa340 is NOT in the kit (C_SCRIPTTABLES holds it). It uses its own differing copy of 00cdc000, whose home goes from strong to pick-any. One line
  cures it, before the FABLE_STATIC_ASSERT at the end of the file (tried, matches; <lane>/00cfa340.cpp):
  extern template void __fastcall std::__destroy_aux(NScript::CQ_AmbushTradersScript::TeleportData*, NScript::CQ_AmbushTradersScript::TeleportData*, const std::__false_type&);
  So 00cdc000 is in K3_7B.
- 00cbfb7d has the same leaf and self as B7's binding in k9m/KIT.tsv. The same two lines on top of the text p9_b7/kcc/p/00cbfb7d.cpp match too
  (trial text <lane>/00cbfb7d.cpp), so either order works.
- 00f381f0 is cured after all: its copies of 00f37ad0 and 00f37cc0 equal their homes; its copy of 00f37d30 (open) differs as at HEAD.

## K3_7B SCRIPT HEAPS, second part: READY, 4 rows (00cdc000 00cdd0d0 00f0d600 00f0c140); C_SCRIPTTAB_01 has landed, nothing to wait for
- READY run 2026-12-23: 4 of 4 match, tests PASS, no wrong target, 12 used copies equal retail, 2 as at HEAD (004ab130 and 004115a0 in 00f0c140, RS4: same);
  lmpre 0 new models OK, vtpre OK (1 row), selpick 0 STOP 0 LOOK; closes 00cdc000. New-self check: 2 outside copies, both identical.
- 00f0c140 added: it used its own differing copy (49 bytes) of ~vector<TeleportData>, home 00cdd0d0 (37 bytes). One line, extern template, as in 00cfa340.
Drafts: src3/SCRIPTHEAPS_B/src, header CQ_AmbushTradersScript.h there. The home 00cdc000 goes from strong to pick-any; 00cfa340 is its one outside
user with a differing copy.

## K3_10 PRIMITIVES: 29 rows, rerun queued; after K_LEFT_3 (00b97cb0), B_FILLN_1 (00b95f60) and B_OWN_4 (home 0041c090)
Drafts: src3/PRIMITIVES/src and include/engine (CEnginePrimitiveParticleDecalGroup.h, CPSCSplineBase.h: one declaration switch each). Lines: K3_10_lines.tsv.
K3_10_HOME_CHANGE.tsv goes into the kit folder as HOME_CHANGE.tsv (one line, 00bbbdb0, on A's MAY list). No VT_GONE file any more.
- With C: 00bc3410 00bc34d0 00bc3c00 00bc3c20 (left the kit). In K3_10B: 00b5a0d0.
- Closes 10: 00a82000 00b0f670 00b1b4d0 00b20b60 00b21a00 00b2efb0 00b96150 00bbbdb0 00bedb60 00bee7b0. 00b95fa0 closes with K_LEFT_3; until that and
  B_FILLN_1 are in, 00b95f60 00b96760 00b97cb0 have one name more than at HEAD (the reason for the order).
- One strong definition, home as a thin row of the unit that expands it (same object in the PDBs): 00b20b60 of 00b22530, 00b21a00 of 00b22670,
  00b1b4d0 of 00b1f200. The unit defines the function as an ordinary one before its user. No home changes its kind.
- 00bbbdb0 is a thin row of 00bbbf70 and turns pick-any (retail expands the constructor in two objects).
- 00b2efb0: the destructor has its release in its own body (existing switch), so no copy of UnInitialise; its copy of CGraphicFrameData::Release clashes with
  the strong home 0041c090 until B_OWN_4. If B_OWN_4 is not built when the rest is ready, 00b2efb0 leaves the kit.
- Out: 00b2ef70 (it is in SR29's K1_15). 00bee420 is solved in K6_DECAL.
- Rows added because their own copy or stand-in would clash with a new self: 00b9c6d0 00b5bb00 (each defined its class's PDB constructor with an empty
  body only to emit the table; now it is declared and a marked helper uses the table), 00a84940 (three wrong stand-in bodies are declarations now), 00bef580
  (only its own member is instantiated), 00becba0 with its thin row 00bed440 (one opt-in taken out: its copy of reserve calls the name of 00bedb60).
- 00b96760: element CEngineSceneGrid in place of a stand-in class.

## K3_10B VERTEX SHADER RANGES: 3 rows (00b6b700 00b6bab0 00b5a0d0), run queued
Drafts: src3/PRIMITIVES_B (no header of its own: C5's block in CVertexShader.h has landed). Lines: K3_10B_lines.tsv. 00b5a0d0 has C's text.
- Waits for nothing: C's plan C5 has landed (0x00987CF0 has its name, CVertexShader.h its block).

## K3_13 PARTICLE MAPS: 14 rows, last rerun queued
Drafts: src3/PARTICLEMAPS/src and include/engine/NParticleEngine_CParticleEmitterInfo.h (C's text, the same file as in K3_HOT). Lines: K3_13_lines.tsv.
- Comparators are classes (00af2c50 00b05890 and their users 00af3080 00b15b50 00b059f0 00b179a0), 00ae89e0 (GetEmitterTemplate, two PDBs), 00aeb2d0, 00af40b0.
- Added: 00aed2f0 (IsVisible takes a reference, two PDBs), 00af1280 (its PDB name is GetParticleEmitterInfo(unsigned long), two PDBs), 00b087c0 (its copy of
  GetUpdateParam lacked the depth test; it uses the nested switch now and passes 0, the copy equals retail), 00aeb990 and 00aee560 (their pick-any copies of
  the strong homes 00aeb2d0 and 00af40b0 are declared away).
- Option S: 00aee560 is the unit of the landed thin rows 00af0880 and 00af08d0.
- Closes 5: 00ae94a0 00aeb2d0 00af2c50 00af40b0 00b05890.

## K3_5 GROUPS AND VERTEX DATA: READY, 14 rows, waits for nothing (B6 builds it)
Drafts: src3/GROUPS/src and include/engine (C3DGroup2.h, one add-only opt-in FABLE_RETAIL_C3DGROUP2_DEFAULT_CTOR). Lines: K3_5_lines.tsv.
- READY run 2026-12-23: 14 of 14 match, tests PASS, no wrong target; 40 used copies equal retail, 6 whose name leaves the address, 1 as at HEAD; lmpre
  0 new models OK; vtpre OK (no row with a class table); selpick 0 STOP 0 LOOK.
- Closes 9: 00a53650 00abeb40 00ada7e0 00adb670 00adc120 00ae4ea0 00ae4ee0 00ae5d80 00ae83d0.
- New-self check: 10 outside copies, 5 differ, all under names their homes have at HEAD already: 00ae7ef0 and 00ae7fa0 (copies of 00ae81f0, 00ae83d0),
  00ad9f10 (copy of 00adb960). No strong clash.
- 00ae83d0 added: it bound the CArray copy constructor for 00ae5d80. Rewritten on the shared vector, as are 00adb670 (fable_map.h; the self is the name
  00adb740 binds already) and 00adb960 (SR29's text, taken over from K_REST_1).
- 00ae4ea0 and 00ae4ee0 are thin rows of the unit 00ae6c70 (their only caller, unchanged), so its unproven 12-byte record is modelled once.
- 00ae3920 declares vector<C3DVertexBlend2>::operator= (0x00AE6690) and holds no copy of it any more.

## K3_GAPS: dropped
00a555c0 00b38d10 00b866a0 (callers 00a55400 00b38cc0 00b86510 with 00a4eec0 00b33520 00b84390) are A's group 0_early, claimed by B. My own
texts of the six rows give the same names and right tables. 00cb9840 and 00cbc850 are closed by B7's B_SCRIPTMAP_1.

## Later kits (rows in PLAN3.tsv)
K3_5 STREAM / VERTEX DATA, K3_6 QUADRICS, K3_7 SCRIPT HEAPS, K3_8 LIPSYNC AND ANIMATION, K3_9 rest, K3_10 PRIMITIVES, K3_11 LIBPK, K3_13 rest.
- 41 sheet drafts of these kits matched in single trials (SR30/oo/w/r1.txt, r2.txt); their targets are checked (SR30/oo/k/tgt_sheets.txt):
  none wrong. NEW names mean that the home has to be respelt in the same kit: 008a0cb0 with 009c8990; 00b32f70 with 00b9ab30; 00bf9cc0 with
  00bf9bc0 and 00b31fe0; 00c46c60 00c46ca0 with 00c466c0. 00c12140 still has stand-in names for five targets.
- Names of SR29 (K4_1, K4_2) are out. K3_10 takes 00b97cb0 from K4_1 and does not edit it.
- 00b840a0 (mark 1, released by A): open. resize(n, T()) for CCountedPointer<CParticleSimulation> gives 77 bytes against 32, because retail
  does not destroy the temporary.
- 00c18a80 00c18ad0: out of K3_13; A does them in one unit with 00c18b20 00c18c00 (NE3_CONTAINERS_1).

## Option S units (2026-12-23)
No landed row outside a kit, EH funclet (012xxxxx) or other, includes a row of any K3 kit, but for 00a2d770 (thin row of 00a2d650, K3_8) (3,198 landed rows with such an include read, 1,611 of them
012xxxxx). The thin rows that the kits themselves bring, with their parents: K3_OPTION_S.tsv (K3_1, K3_12, K3_3A, K3_3B; the others have none).

## STATE (2026-12-23, SR30)
Ready, in this order: K3_1 (14), K3_3A (7), K3_14 (0, after K3_4), K3_12 (2, last). K3_4 is with B7. The number is the closes.py count.
Next: K3_6, K3_8, K3_5, K3_7, K3_10, K3_13 as whole kits; none of them is in kit form yet.
