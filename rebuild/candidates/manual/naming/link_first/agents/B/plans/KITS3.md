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

## K3_12 CHUNKED FILES (class S, marks 1 and 2): READY, 16 rows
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
- Stays split afterwards: 00aa75c0 (00aa7370 has a non-virtual ~CChunkedFileChunk on a class of unknown name).
- Not tested: the gate itself, for this kit and the two below.
- CHANGED 2026-12-23 after A's class tables: 00a9a2e0 is ??_GC3DAnimFileRootChunk@@UAEPAXI@Z, 00a9ce20 is ??_GC3DMeshFileRootChunk@@UAEPAXI@Z
  (new texts on the shared headers; both match, class table check OK). Rerun of the kit queued; take the texts only after it.

## K3_3A PARTICLE SYSTEM, rows that go alone (class S, mark 1): READY, 20 rows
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
  declares the destructor. It matches and the copy is gone.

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

## K3_6 QUADRICS (class S, unit of the quadric optimiser): 25 rows, NOT READY: rerun queued after four rows were added
Drafts: src3/QUADRICS/src. Lines: K3_6_lines.tsv. Lands after K3_SHARED (00ad5240 closes with it). No header edit.
- First 21 rows: all match, tests PASS, targets none wrong, 113 used copies equal retail, 2 as at HEAD, lmpre / vtpre OK, selpick 0 STOP,
  closes 24 (all PART3), no name split anew.
- Added, because after the kit they would have had a second or a differing copy of a home: 00ac92c0 (strong stand-in body under the name of
  00ac7ff0; now the landed body, pick-any), 00acdb80, 00ac8ae0, 00aca830 (used differing copies). Single trials match, copies equal.
- 00ad22c0 = _Rb_tree::clear, 00ad2e80 = map::clear: both lie between functions of the quadric optimiser (the unit of this kit).
- 00ad54f0 and 00ad7e80 drop their Flags line.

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

## K3_HOT (the HOT lines of K3_5, K3_10, K3_13 and the calls that belong to them): 33 rows, second READY run running
Drafts: src3/HOT/src and include/engine. Lines: K3_HOT_lines.tsv. closes.py count (first run): 12, no name split anew.
- First run 33 of 33 match, tests PASS, targets none wrong; lmpre stopped it. 13 rows were then moved to shared headers (three new headers, one
  add-only opt-in in CVertexShaderInput.h) and match in single trials. 00af1b30 matches only with its row-local CEmitterData.
- 2026-12-23: 00af2010 00b2d330 00cbf9cf 00a910e0 added (now 37 rows). They bind the right names already but run their own differing copies of
  00af1b30 / 00af1c70, 00b2ec80, 00cd2b1c, 00a98760 / 00a987b0; single trials match with equal copies or none. Rerun queued.
  00ab4690 is ??_GCVertexShaderInput@@UAEPAXI@Z (class table 0x0129EA08, PDB).

## K3_8 LIPSYNC AND ANIMATION: 24 rows, second READY run queued
Drafts: src3/LIPSYNC/src. No header edit. Lines: K3_8_lines.tsv. closes.py count: 15; 0099ec30 and 00a376a0 stay split.
- First run 24 of 24 match, tests PASS, targets none wrong. 00a37360 got better copies since.
- 00a39610 is out (it needs an edit of 00a39a00 that gains no used differing copy).
- 2026-12-23: 00a33510 added (now 25 rows): it ran its own differing copy of 00a32170. Run queued.

## K3_7 SCRIPT HEAPS: 11 rows, READY run queued
Drafts: src3/SCRIPTHEAPS/src and include/engine (four add-only opt-ins). All 11 match in single trials. 00f37d30 is open.

## K3_10 PRIMITIVES: 23 rows (with 00a82000), run queued
Drafts: src3/PRIMITIVES/src and include/engine. All match in single trials. Open: 00bee420 (shared __push_heap gives 185 v 179 bytes).

## K3_13 PARTICLE MAPS: 9 rows, run queued
Drafts: src3/PARTICLEMAPS/src. All match in single trials: the comparators are classes (00af2c50 00b05890 and their users 00af3080 00b15b50
00b059f0 00b179a0), 00ae89e0 (GetEmitterTemplate, two PDBs), 00aeb2d0, 00af40b0.

## K3_5 GROUPS AND VERTEX DATA: 13 rows, run queued
Drafts: src3/GROUPS/src. All match in single trials. 00ae83d0 keeps its name vector<C3DGroup2>::push_back (what VC7.1 emits: CArray's own is
the expanded wrapper); its callers 00ae37d0 00ae3920 00ae8490 bind that name now. 00ae8490 is ?push_back@?$CArray@VC3DGroup2@@@@QAEXXZ (FableWin).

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

## STATE (2026-12-23, SR30)
Ready, in this order: K3_1 (14), K3_3A (7), K3_14 (0, after K3_4), K3_12 (2, last). K3_4 is with B7. The number is the closes.py count.
Next: K3_6, K3_8, K3_5, K3_7, K3_10, K3_13 as whole kits; none of them is in kit form yet.
