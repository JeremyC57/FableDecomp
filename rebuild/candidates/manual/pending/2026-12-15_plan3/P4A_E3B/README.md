# PLAN4 kit P4A_E3B: 19 E3 member selves move onto their RTTI classes

Staged and gated; nothing is landed. PLAN4 wave 3, agent A: the second E3 kit, on the route P4A_E3A proved (threshold 40 %).
Each row keeps its retail bytes; only the self moves from a row-local stand-in (a `...Methods` / `_Methods` subclass, a `struct S`
pad model, or a free `extern "C"` / fastcall stand-in) onto the virtual of the class's shared header.

- Gated on origin tip a9b701b6e6, which contains P4A_E3A's landing 1eb6650308 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_E3B_GATES_PASS` (run 3).
- Run 1 stopped at step 3b: the residual-binder text scan for the deleted `?Write@CDataOutputStream@@QAEXPAX@Z` line found 8 sources that
  spell other `CDataOutputStream::Write` functions. RESIDUAL_OK.tsv records them (below).
- Run 2 stopped at step 4 on 0x00899C90's test (LINK_FAIL): it called the old fastcall stand-in. The test now calls the member (below).
- Run 3 passed.

**Tracker moves: 19** (all rtti_identified -> agree_pdb). EXPECTED_MOVES.tsv equals the tracker at step 8; the numbers come from a tracker
dry run (`logs/TRACKER_DRY.txt`). No address gains a spelling.

| tracker moves | count |
|---|---:|
| per kit (P4A_E3B) | 19 |

## Yield: 19 closed of 68 screened (28 %); 19 of 19 built rows close
How the rows were chosen: from `$S/p4a/e3/screen0.tsv` (the 141 untried E3 addresses), less the 12 E3A closed and the addresses on
T3, 115 were left. 68 of them name a method that a PDB name set has on the RTTI class and have an engine header. A row was built only
when the header already declares the virtual (no shared header changes in this kit) and the port is the body unchanged. 18 were built,
all byte-EQ, plus the carried 0x00899C90.
- **The 100 % is true by construction, because rows were picked after screening. E3A counted against addresses chosen before building.**
  In E3A's terms: of the 68 screened, 19 closed (28 %), 23 were read and set aside for a named blocker (below), and 26 were not opened or not
  probed. The coordinator rules on the 40 % threshold from these numbers.
- Not opened, all `decl=1` (the next kit, P4A_E3C, starts here): IsRunnable x4 (0x00933310, 0x0093B740, 0x009577E0, 0x00967650),
  0x00BCFCB0 InitialiseSimulation, the Copy forwarders 0x004E0A00 / 0x004EAD02, and 0x009FC540 HandleFailedAllocation.

| kind | built / passed |
|---|---:|
| CAnimComponent*::TransferBinaryOut (6 siblings of the landed 0x005DB370 / 0x005DB480) | 6 / 6 |
| free stand-ins that become virtuals not reading `this` (2 getters as E3A's 0x004DF48C / 0x004DF4A3, 2 stdcall compares) | 4 / 4 |
| `...Methods` / `_Methods` / pad-model rows onto the header class (GetChunkDescription x2, GetConsoleEnableFunctionName, SetSeaBodyToRender, GetDefault, ReadFromFile x2, EventScanEnd) | 8 / 8 |
| carried: 0x00899C90 CGameScriptInterface::GetPlayerCreatureCombatMultiplier | 1 / 1 |
| **total** | **19 / 19** |

Read and not built (no T3 line added: they stay in the untried pool):
- header adds needed (`decl=0` or the base call's callee not declared): CIEngine::Initialise 0x00B232D0 (CInitBaseClass::Initialise is not in
  engine/CInitBaseClass.h), CEnvironment x3 (no virtuals in the header), CAIStateGroup_TavernServer::InitStateGroup, CStreamingFontDataBank,
  CEngineSimulationManager x2, CEngineSurfaceCompositionManager, CSBGoal, CLandscapeBackgroundPatch, C3DMesh2, C3DMeshFilePartitionChunk;
- identity questions in a forwarder's target: CWADFile::Open 0x00A39DC0 (its target 0x00A39CC0 is landed as a non-virtual Open with the same
  parameters), CAIStateGroup_SitInPub 0x00900216 (target a `?M@C` stand-in), CGraphicDataBank::NotifyBankOpened 0x009FF580 (target self
  `?InitFrames@CGraphicDataBank@@QAEXXZ`, the PDBs' `AAE`), CNavigatorManager::AddNewClassType 0x00A17590 (the header has no CClassFactory base);
- template / helper bodies in the TU: CMemoryAllocatorFixedSize x2 (helper chunk methods with stand-in names), CTextureReplacementDef::Copy
  (a CArray operator= copy with no home), C3DMeshFileXUVTangentChunk / C3DMeshFileVerticesChunk::ReadFromFile (CArray instances),
  the ~18 CreateNewInstance factories (not probed: they construct the class, the shape that cost E3A two gate runs; E3C probes two), CExplosiveTrailDef / CStealthDef::Transfer (CPersistContext::Transfer stand-ins);
- the BankStateBlock Set pair (CFontBankStateBlock / CStreamingFontBankStateBlock): the header's nested CStateBlock is opaque;
- the CCreatureAction / CCombatAction rows: left for the action family.

## Rows (19 owners, in place; no source renamed; no shared header changed)
| row | new self (Ego_r + FableWin name sets) | was | header and opt-in | leaf |
|---|---|---|---|---|
| 0x005DB210 | `?TransferBinaryOut@CAnimComponentTransitionInTime@@UBEXAAVCDataOutputStream@@@Z` | `?TransferBinaryOut@S@@QAEXPAVCDataOutputStream@@@Z` | CAnimComponentTransitionInTime.h, FABLE_RETAIL_ANIMCOMPONENT | EQ 16 B, callee mapped |
| 0x005DB240 | `?TransferBinaryOut@CAnimComponentDelayTime@@UBE...` | same `S` model | CAnimComponentDelayTime.h, same | EQ 16 B, callee mapped |
| 0x005DB330 | `?TransferBinaryOut@CAnimComponentCombatRecoil@@UBE...` | same | CAnimComponentCombatRecoil.h, same | EQ 16 B, callee mapped |
| 0x005DB440 | `?TransferBinaryOut@CAnimComponentSetCreatureMode@@UBE...` | same | CAnimComponentSetCreatureMode.h, same | EQ 16 B, callee mapped |
| 0x005DB520 | `?TransferBinaryOut@CAnimComponentFollowingOnAnim@@UBE...` | same | CAnimComponentFollowingOnAnim.h, same, + CDefString's inline TransferBinaryOut | EQ 16 B, callee mapped |
| 0x005DB590 | `?TransferBinaryOut@CAnimComponentFollowingOnAnimFilter@@UBE...` | same | CAnimComponentFollowingOnAnimFilter.h, same | EQ 16 B, callee mapped |
| 0x006CDB00 | `?GetConstantFPS@CGroundNavigatorExternalInterface@@UBEJXZ` | `_CGroundNavigatorExternalInterface_GetConstantFPS` | CGroundNavigatorExternalInterface.h, _VIRTUAL_MODEL | EQ 6 B |
| 0x006CDB10 | `?GetForwardNavigationWidthExtension@CGroundNavigatorExternalInterface@@UBEMXZ` | `_CGround..._GetForwardNavigationWidthExtension` | same | EQ 7 B |
| 0x00A23C20 | `?CanAbortResourceLoad@C3DMeshLODInfo@@UBE_NJ@Z` | `_C3DMeshLODInfo_CanAbortResourceLoad@4` | C3DMeshLODInfo.h, FABLE_RETAIL_C3DMESHLODINFO + _CMESHDATABANK_STATS_LOADING_PASS33 | EQ 15 B |
| 0x00BB6DC0 | `?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleDecalGroup@@UAE_NJ@Z` | `_CEngine..._PrimTypeMatchesGroup@4` | CEngineInternalPrimitiveParticleDecalGroup.h, _PARTICLE_GROUP_DESTRUCTOR_PASS29 (0x00BB6D70's preamble) | EQ 15 B |
| 0x009E41C0 | `?EventScanEnd@CJoystick@@MBEXPAVCInputEventScanInfo@@@Z` | `?EventScanEnd@S@@QAEXPAVCInputEvent@@@Z` | CJoystick.h, FABLE_RETAIL_CJOYSTICK + _VIRTUALS | EQ 16 B |
| 0x00AA75D0 | `?GetChunkDescription@CChunkedFileChunk@@UBE?BVCCharString@@XZ` | `CChunkedFileChunk_Methods` | CChunkedFileChunk.h, FABLE_RETAIL_CCHUNKEDFILECHUNK | EQ 25 B |
| 0x00AC1270 | `?GetChunkDescription@C3DMeshFileMaterialListChunk@@UBE?BVCCharString@@XZ` | `C3DMeshFileMaterialListChunk_Methods` | C3DMeshFileMaterialListChunk.h | EQ 25 B |
| 0x00B7ED80 | `?GetConsoleEnableFunctionName@CEngineWaterRenderer@@UAE?AVCCharString@@XZ` | `CEngineWaterRenderer_Methods` | CEngineWaterRenderer.h, FABLE_RETAIL_CENGINEWATERRENDERER | EQ 25 B |
| 0x00B23610 | `?SetSeaBodyToRender@CIEngine@@UAEXVCCharString@@@Z` | `CIEngine_Methods` + local CCharString | CIEngine.h, FABLE_RETAIL_CIENGINE (as the landed 0x00B232F0 / 0x00B23300) | EQ 12 B |
| 0x009FCEF0 | `?GetDefault@CGraphicBankStateBlock@@UAEXAAVCBankStateBlock@@@Z` | `CGraphicBankStateBlockMethods` + local GraphicState models | CGraphicBankStateBlock.h, FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK (PDB member names) | EQ 299 B |
| 0x00AA4E40 | `?ReadFromFile@C3DMeshFileXBoundingSphereChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z` | `...Methods` + friend helper CInputStreamAccess | C3DMeshFileXBoundingSphereChunk.h; CDataInputStream.h _READ_ISVALIDPOSITION | EQ 364 B |
| 0x00AA5030 | `?ReadFromFile@C3DMeshFileXBoundingBoxChunk@@UAE...` | same | C3DMeshFileXBoundingBoxChunk.h; same | EQ 534 B |
| 0x00899C90 | `?GetPlayerCreatureCombatMultiplier@CGameScriptInterface@@UBEJXZ` | fastcall stand-in `?CGameScriptInterface_GetPlayerCreatureCombatMultiplier@@YIJPBVCGameScriptInterface@@@Z` | CGameScriptInterface.h, FABLE_RETAIL_NSCRIPT (HDR_AS_HEAD: keeps HEAD's other local models) | EQ 93 B |

Evidence and checks:
- **Identity:** each address sits in its class's retail vftable (rebuild/manifest/rtti-vtables-full.tsv; vftable and slot in each row's
  Naming note), the class header already declared the virtual, and the new spelling is in the Ego_r and FableWin name sets.
- **0x00899C90, the carry:** ported and byte-EQ in P4A_E3A and held there because c32book `flags` / `catalog_block` cannot read its one-line
  `Address = '00899c90'; Module = 'CGameScriptInterface'` catalog block. This kit lists it in CATALOG_REINDENT.txt: the gate's step 1d
  (kit/catalog_reindent.py) rewrites that block one key per line, keys and values unchanged. Its flags, stated by hand: the catalog block
  carries no CompilerFlags and the source no `// Flags:` line, so the row builds with the base flags (/O2 /Oy), and c32book `flags` reads
  "flags bad 0" after the re-indent. It was still the only one-line block among this kit's rows.
  - Its test called the old free fastcall stand-in, which the row no longer defines (run 2, LINK_FAIL). The test's local probe class now
    declares the member virtual (vptr at +0x00, PlayerManager kept at +0x14), and a wrapper calls it non-virtually on a zeroed buffer. It
    links the row object. hdr_gate notes the added declaration on the test's local model (a note, not a stop).
- **0x009E41C0, a const member that writes:** retail's EventScanEnd is const (`MBE` in both PDBs) and decrements NoEventScansRunning. The
  landed slot-0 EventScanStart 0x009E4230 bumps the same member through a local model that declares it mutable; the shared header does not,
  so the write goes through const_cast (the same bytes; no header change).
- **CAnimComponent callee:** retail calls 0x00993EB0, bound as `?WriteSLONG@CDataOutputStream@@QAEXJ@Z` (witness 0x00A382E0). The members
  are longs (TransitionInTime, Delay, RecoilAnimIndex, Mode) or CDefStrings, whose inline TransferBinaryOut (FableWin
  `?TransferBinaryOut@CDefString@@QBEXAAVCDataOutputStream@@@Z`) writes TablePos through WriteSLONG. LEAFEQ maps the old callee.
- **Tests:** 16 tests are unchanged self-contained host tests (they link alone). The two CGroundNavigatorExternalInterface getter tests were
  print-only; as in E3A they now link the row object and check the returned value. 0x00899C90's test: above.
- **Includers:** none of the 19 row files is included anywhere (include_gate: 0 includer lines).
- **Pending overlap:** no pending kit names any of the rows.
- **Verbatim TU copies (R5):** the grep for "owner TU (from the landed row" finds no copy of any of the 19 owners.
- **CPhysicsForceModelBase 0x00850410:** not folded. 0x00850330's selection fix (it defines ~CPhysicsCollisionPointsObject explicitly,
  NODUPLICATES) was not attempted this round; it stays on its T3 line.

## Tables
- reloc_bindings: 1 delete, `?Write@CDataOutputStream@@QAEXPAX@Z` at 0x00993EB0 (witness 0x005DB210). Its only callers were the six
  CAnimComponent rows, which now call `?WriteSLONG@CDataOutputStream@@QAEXJ@Z`, already bound there. 0x00993EB0 keeps two spellings, so
  multi-target stays 44.
- RESIDUAL_OK.tsv, 1 line: the 8 text hits of step 3b's scan (0x0046FE8A, 0x006808C0, 0x00701E40, 0x00757500, 0x0081ACE0, 0x0081AD50,
  0x008708F0, 0x00995EB0). They spell the virtual slot-4 `Write(const void*, long)`, called through the vftable, and the landed
  `Write(const CByteBlock&)` row 0x00995EB0. None binds 0x00993EB0.
- self_symbols: 19 respelt, through SELF_SYMBOLS.tsv and booking (SELF_SYMBOLS.tsv writes RELOCATION_MATCH on all 19 lines; run 3 graded
  0x00A23C20, 0x00BB6DC0 and 0x009E41C0 MATCH, so those three grade cells should read MATCH at landing): 15 replaced, and 4 added for the free stand-ins that had no line
  (0x006CDB00, 0x006CDB10, 0x00A23C20, 0x00BB6DC0).
- Catalog: 0x00899C90's block re-indented (CATALOG_REINDENT.txt). Catalog Module / oracle / manifest names were already the class names.

## Gates (`logs/land_check.log`, run 3)
- **1:** include_gate 22 paths, 0 includer lines, 0 not carried; 1e 0 gained warnings, 1 note (0x00899C90's test, above). 1d: 1 catalog block rewritten; step 2 flags bad 0.
- **3c:** self_symbols symbols at 2+ addresses 1,026 -> **1,025** (the shared `?TransferBinaryOut@S@@...` self of the six CAnimComponent rows
  is gone); 19 respelt selves, 0 descriptive lines left on an old spelling. Multi-target 44 -> 44.
- **3d:** 11 symbols lose their last address; each has 0 landed definers or references, so 0 are uncleared. 3b: 0 residual binders (RESIDUAL_OK).
- **4:** 19 / 19 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf; HDR_AS_HEAD for 0x00899C90).
- **5:** pk_all EQ 0, NOADDR 11, **NEQ 0**; debt copies changed 0. No-home copies: 0 stopping, 11 listed, all unreached (`logs/NOHOME_gained.txt`):
  CDefString::TransferBinaryOut (x2), CMainGameComponent::GetConstantFPS, and the inline CDataInputStream Read / ReadType<float> /
  ReadFloat / IsValidPosition (x2 objects). All are inline bodies the leaf expands.
- **6:** vtgate2: no row object defines a `??_7`.
- **6b:** strong-definition 0 clashes, 0 HEAD debt. The definer census (N4_TOOLS3b) finds 0 landed objects outside the kit defining any of
  the 19 new selves. **OUTSIDE: 0 pre-existing outside copies.**
- **7d:** LEAFEQ PASS 19 / 19.
- **7b owner link:** kit LNK2005 / LNK1169 0, against **HEAD 6 lines (5 LNK2005 + LNK1169)**: the six HEAD CAnimComponent objects all defined
  `?TransferBinaryOut@S@@QAEXPAVCDataOutputStream@@@Z` strongly. The class selves remove them. Gained 0.
- **8:** moves 19 == expected 19; 0 addresses gain a spelling. 8b: 0 T3 lines added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 11; 3d uncleared 0.
- Multi-target and step 3c: 44 -> 44; 1,026 -> 1,025. LNK2005: 0 gained, and 5 removed (kept apart from LNK1169, which goes with them).

## T3
- Added: none (T3_ADD.tsv is empty; every built row closed).
- To strike after landing (coordinator): `p4a_e3a 0x00899C90 E3 member self: tools (catalog block form)`. This kit closes it.

## Landing block
Queue subject: `land: E3 second kit, 19 member selves move onto their RTTI classes (CAnimComponent TransferBinaryOut x6, navigator getters, chunk and engine virtuals, the carried GetPlayerCreatureCombatMultiplier) (PLAN4 kit P4A_E3B)`

Body: 19 rows respelt in place onto the virtuals their class headers already declare (rtti_identified -> agree_pdb, 19 tracker moves).
No shared header changed and no source renamed. One reloc_bindings delete: the stand-in `CDataOutputStream::Write(void*)` at 0x00993EB0,
whose six callers now bind WriteSLONG. One catalog block re-indented (0x00899C90). Five HEAD LNK2005s removed; 3c 1,026 -> 1,025.
Strike T3 `p4a_e3a 0x00899C90` after the landing.
