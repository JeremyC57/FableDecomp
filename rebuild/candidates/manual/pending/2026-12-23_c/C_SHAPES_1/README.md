# C_SHAPES_1: the shape manager, the emitter thing and their callers use the shared classes, whole table 0x0126A2A4, 27 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Three moves that the build did not foresee.** They stand in EXPECTED_MOVES.tsv by hand, as the tracker measured them. In each case the kit removes the last other spelling of the address:
  - 0x00765210 (split_unknown to agree_std): `_M_insert_overflow` of the vector of CTCShapeManager pointers. 0x00762090 called it by a name without the allocator.
  - 0x0125FEDC (standin to agree_std): the constant 0.9. 0x006E11F0 had a variable `Scale` of its own for it.
  - 0x01380104 (split_unknown to agree_unverified): all three rows that use the variable call it DEFAULT_RHSET now. "Unverified" is the word of the tracker: it takes a variable of an unnamed namespace as proven only through the row of its initializer in Fable.exe (naming_status.py, `P` lines of einit_anchors.tsv), and Fable.exe has no initializer for this one. The proof is the one in section 1 (DEFAULT_RHSET): the variable in all three PDBs, in the object of the three rows.
- **One class table leaves a row (`VT_GONE.tsv`).** At HEAD 0x006E11F0 wrote `??_7?$CParticleUpdateParameters@II@X_006e11f0@@6B@`, a table of its own model of CParticleCreationParameters with a visible constructor. The line names the row that writes the real table 0x0125FFDC, `??_7?$CParticleUpdateParameters@KK@NParticleEngine@@6B@`: 0x006E2640, which is landed and no row of this kit. In Fable.exe:
  - none of the 19 places that hold 0x0125FFDC is in 0x006E11F0;
  - 0x006E11F0 calls the constructor 0x006E2640 at 0x006E1389 and is its only caller;
  - 0x006E2640 stores the table at 0x006E269B;
  - slot 0 of the table is 0x006E2550.

## 1. What changes

27 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SHAPES_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006E11F0 | `X_006e11f0::CThing * X_006e11f0::Create(int, int, float, X_006e11f0::C3DVector const &,...` | `CThing * CTCDParticleEmitter::Create(long, long, float, C3DVector const &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00755F40 | `void CPersistTraits<pair<EReactionSpeechType, long>>::TransferIn(CPersistContext *, CSt...` | `void CPersistTraits<std::pair<long, long>>::TransferIn(CPersistContext &, CStringParser &, std::pair<long, long> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007640F0 | `long * Find_007640f0(long *, long *, long const &, CIteratorTag)` | `CTCShapeManager ** std::__find<CTCShapeManager **, CTCShapeManager *>(CTCShapeManager **, CTCShapeManager **, CTCShapeManager *const &, std::random_access_iterator_tag...` | STLport 4.6 (`_algobase.h`), element type from the caller: see "`std::__find` and `std::__copy`" |
| 0x00764BC0 | `CCountedPointer * Move_CountedPointer_00764bc0(CCountedPointer *, CCountedPointer *, CC...` | `CCountedPointer<NShape::CSubdivisionTriangle> * std::__copy<CCountedPointer<NShape::CSubdivisionTriangle> *, CCountedPointer<NShape::CSubdivisionTriangle> *, int>(CCou...` | STLport 4.6 (`_algobase.h`), element type from the caller: see "`std::__find` and `std::__copy`" |
| 0x00765810 | `void * CTCShapeManager::ScalarDeletingDestructor(unsigned int)` | `void * CTCShapeManager::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00789238 | `CHitParameters::CHitParameters(CHitLocation *, CThing *, CThing *, C3DVector const &, C...` | `CHitParameters::CHitParameters(NHitLocations::CHitLocation *, CThing *, CThing *, C3DVector const &, C3DVector const &, bool, bool, bool, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00453554 | `std::map<EDamageAttribute, float, std::less<EDamageAttribute>>::map<EDamageAttribute, float, std::less<EDamageAttribu...` | 0x00789238 |
| 0x004A96F0 | `CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(CThing *)` | 0x00789238 |
| 0x004C9B80 | `void CThing::Kill(bool)` | 0x006E11F0 |
| 0x006E2640 | `CTCDParticleEmitter::CParticleCreationParameters::CParticleCreationParameters(long, long, float, CRightHandedSet cons...` | 0x006E11F0 |
| 0x006E2710 | `void CCountedPointer<CTCDParticleEmitter::CParticleCreationParameters>::Reset(CTCDParticleEmitter::CParticleCreationP...` | 0x006E11F0 |
| 0x006F0810 | `std::vector<C3DVector>::vector<C3DVector>(std::vector<C3DVector> const &)` | 0x00762E10, 0x00B12EF0 |
| 0x0075B8D0 | `std::vector<C3DVector> & std::vector<C3DVector>::operator=(std::vector<C3DVector> const &)` | 0x00762E10 |
| 0x00762110 | `CTCShapeManager::~CTCShapeManager(void)` | 0x00765810 |
| 0x007624E0 | `CCountedPointer<NShape::CShape> CTCShapeManager::GetInstantiationFromEnum(NShape::EShape, std::vector<C3DVector> &)` | 0x00762E10 |
| 0x00762580 | `void CTCShapeManager::AddNewShape(CCountedPointer<NShape::CShape>)` | 0x00762E10 |
| 0x00764D10 | `CCountedPointer<NShape::CShape> * std::vector<CCountedPointer<NShape::CShape>>::erase(CCountedPointer<NShape::CShape> *)` | 0x00762E10 |
| 0x00765210 | `void std::vector<CTCShapeManager *>::_M_insert_overflow(CTCShapeManager **, CTCShapeManager *const &, std::__true_typ...` | 0x00762090 |
| 0x0082F0D0 | `std::_Rb_tree_node<std::pair<unsigned __int64 const, CScriptedMapBrush::CThingPosAndOrientation>> * std::_Rb_tree<uns...` | 0x0082FB90 |
| 0x0082F930 | `std::_Rb_tree_iterator<std::pair<unsigned __int64 const, CScriptedMapBrush::CThingPosAndOrientation>, std::_Nonconst_...` | 0x0082FB90 |
| 0x008E3240 | `bool CDefClassBase::GetSubDef<CThunderBattleDef>(CDefPointer<CThunderBattleDef const> *) const` | 0x0096C2E0 |
| 0x0099EAE0 | `CCharString::~CCharString(void)` | 0x006E11F0 |
| 0x0099EBF0 | `CCharString::CCharString(char const *, long)` | 0x006E11F0 |
| 0x0125FEDC | `__real@3f666666` | 0x006E11F0 |
| 0x01380104 | `CRightHandedSet const `anonymous namespace'::DEFAULT_RHSET` | 0x006DFE70, 0x006E11F0, 0x006E13E0 |
| 0x01380108 | `CRightHandedSet const `anonymous namespace'::DEFAULT_RHSET` | 0x006DFE70, 0x006E11F0 |
| 0x0138010C | `CRightHandedSet const `anonymous namespace'::DEFAULT_RHSET` | 0x006DFE70, 0x006E11F0 |
| 0x01380110 | `CRightHandedSet const `anonymous namespace'::DEFAULT_RHSET` | 0x006DFE70, 0x006E11F0 |
| 0x01380114 | `CRightHandedSet const `anonymous namespace'::DEFAULT_RHSET` | 0x006DFE70, 0x006E11F0 |
| 0x01380118 | `CRightHandedSet const `anonymous namespace'::DEFAULT_RHSET` | 0x006DFE70, 0x006E11F0 |
| 0x013B8A1C | `CThingManager *CThing::PCurrentThingManager` | 0x006E11F0 |
| 0x013BAD80 | `std::vector<CTCShapeManager *> CTCShapeManager::RegisteredInstantiations` | 0x00762090, 0x00762110 |
| 0x013BAD84 | `std::vector<CTCShapeManager *> CTCShapeManager::RegisteredInstantiations` | 0x00762090, 0x00762110 |
| 0x013BAD88 | `std::vector<CTCShapeManager *> CTCShapeManager::RegisteredInstantiations` | 0x00762090 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0082FB90 - -> /O2 /Oy /W3 /Gr.

**Not a plain rename.** Each function is right in its own row, but the row wrote its classes out by hand. So one function had two names (for example `?Create@X_006e11f0@@...` for CTCDParticleEmitter::Create) and the table 0x0126A2A4 had one slot of its real length. A call through a missing slot would read the bytes behind the table. The kit has 27 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122D644 | `CPersistContext_TransferableComponentGenericType` | 2 | 2 | 0 | 2 | 0 | 10 rows |
| 0x0122DEFC | `CPersistContext_TransferableComponent<CCharString>` | 2 | 2 | 0 | 2 | 0 | 10 rows |
| 0x0122DF38 | `?$CPersistContext_TransferableComponent@J` | 2 | 2 | 0 | 2 | 0 | 10 rows |
| 0x0122DFE0 | `?$CPersistContext_TransferableComponent@M` | 2 | 2 | 0 | 2 | 0 | 10 rows |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 0x00789238 0x0078D250 0x00854DD0 |
| 0x0126A208 | `NShape::CShape` | 6 | 6 | 0 | 6 | 0 | 12 rows |
| 0x0126A224 | `NShape::CClosedShapeBase` | 6 | 6 | 0 | 6 | 0 | 12 rows |
| 0x0126A240 | `NShape::CSubdivisionTriangle` | 6 | 6 | 0 | 6 | 0 | 0x00763060 0x007634E0 |
| 0x0126A288 | `NShape::CTrack` | 6 | 6 | 0 | 6 | 0 | 10 rows |
| 0x0126A2A4 | `CTCShapeManager` | 29 | 1 | 0 | 29 | 0 | 0x00762090 0x00762110 0x00765810 |
| 0x0126A31C | `NShape::CBasicShape` | 6 | 6 | 0 | 6 | 0 | 10 rows |

**Renamed homes.** 6 homes change their name. 4 of the new names are in the PDBs. Not in this spelling in a PDB: 0x007640F0 0x00764BC0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x006E11F0 | `?Create@X_006e11f0@@YIPAUCThing@1@HHMABUC3DVector@1@_N@Z` | `?Create@CTCDParticleEmitter@@SIPAVCThing@@JJMABVC3DVector@@_N@Z` |
| 0x00755F40 | `?TransferIn@?$CPersistTraits@U?$pair@W4EReactionSpeechType@@J@@@@QAEXPAVCPersistContext@@PAVCStringParser@@PAU?$pair@W4EReactionSpeechType@@J@@@Z` | `?TransferIn@?$CPersistTraits@U?$pair@JJ@std@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAU?$pair@JJ@std@@@Z` |
| 0x007640F0 | `?Find_007640f0@@YIPAJPAJ0ABJUCIteratorTag@@@Z` | `??$__find@PAPAVCTCShapeManager@@PAV1@@std@@YIPAPAVCTCShapeManager@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z` |
| 0x00764BC0 | `?Move_CountedPointer_00764bc0@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z` | `??$__copy@PAV?$CCountedPointer@VCSubdivisionTriangle@NShape@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCSubdivisionTriangle@NShape@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x00789238 | `??0CHitParameters@@QAE@PAUCHitLocation@@PAVCThing@@1ABVC3DVector@@2_N333@Z` | `??0CHitParameters@@QAE@PAVCHitLocation@NHitLocations@@PAVCThing@@1ABVC3DVector@@2_N333@Z` |
| 0x00765810 | `?ScalarDeletingDestructor@CTCShapeManager@@QAEPAXI@Z` | `??_GCTCShapeManager@@UAEPAXI@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x01380104 | `?DefaultAxes@X_006e11f0@@3UCRightHandedSet@1@A` | `?DEFAULT_RHSET@?A0x@@3VCRightHandedSet@@B` | 0x006E11F0 |
| 0x01380104 | `?g_IdentityRHSet@@3VCRightHandedSet@@B` | `?DEFAULT_RHSET@?A0x@@3VCRightHandedSet@@B` | 0x006E13E0 0x006DFE70 |
| 0x013BAD80 | `?g_ShapeManagers@@3V?$vector@PAVCTCShapeManager@@@std@@A` | `?RegisteredInstantiations@CTCShapeManager@@0V?$vector@PAVCTCShapeManager@@V?$allocator@PAVCTCShapeManager@@@std@@@std@@A` | 0x00762090 0x00762110 |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00765810. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x006E11F0 | C3DVector CBasicString CCharString CCharStringData CDefinitionManagerAdapter CGameDefinitionManager CParticleCreationParameters CParticleUpdateParamDesc CParticleUpdateParameters CRightHandedSet CTCDParticleEmitter CTCPhysicsBaseVirtualSlots CThing CThingManager CVectorMap CWorldMapAdapter CWorldMapVirtualSlots CWorldVirtualSlots Entry | none |
| 0x00761200 | CRetailVector CShape | none |
| 0x00762090 | C2DBoxF CTCBase CTCShapeManager __true_type vector | none |
| 0x00762110 | C2DBoxF CTCBase CTCShapeManager __false_type bidirectional_iterator_tag forward_iterator_tag input_iterator_tag random_access_iterator_tag vector | none |
| 0x007624E0 | CBasicShape CTrack | none |
| 0x00762E10 | CPointVector CShape CShapePointer CShapeVector CTCShapeManager | none |
| 0x007640F0 | CIteratorTag | none |
| 0x00764BC0 | CCountedPointer SCountBlock SIteratorTag | none |
| 0x00765810 | CTCShapeManager | none |
| 0x00789238 | CDamageMap CDefPointer CHitParameters CIntelligentPointer CRetailVector _STLP_alloc_proxy _Vector_base allocator | none |
| 0x0082FB90 | _Rb_tree _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _Select1st allocator less map pair | C3DAngles CScriptedMapBrush CThingPosAndOrientation |
| 0x0096C2E0 | CCharString CDefClassBase CDefVirtual CThunderDef | CAIBrain CAIStateGroupBase CAIStateGroup_Thunder CIntelligentPointerCreature CIntelligentPointerThing CTCEnvironmentValue CTCTargeting CThing CThingFilter_HasScriptName CThingSearchTools |
| 0x00B12EF0 | CPointVector | CCardinalSpline CPSCBase_00b12ef0 CPSCEmitterGeneric CParticleUpdateParamDesc |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CTCShapeManager.h | FABLE_RETAIL_CTCSHAPEMANAGER_CTOR | declares the constructor, the destructor and the overrides `FrameUpdate` and `DrawPreparePrimitivesForRendering` that the class table 0x0126A2A4 holds (Ego_r.pdb, FableWin.pdb); no layout change | 0x00762090 0x00762110 |
| engine/NShape_STLHelpers.h | FABLE_RETAIL_NSHAPE_COPY_PICKANY | makes the `std::__copy` of the subdivision triangles a pick-any copy in 0x007634E0 and 0x00763060, because the row 0x00764BC0 carries that name now | 0x007634E0 |

**One unit for the shape object.** The file of 0x00762620 (`CShape::StatOnSerialise`) already held the constructors of CTrack (0x00761F40) and CBasicShape (0x00762440) and `CTCShapeManager::InitialiseFrom` (0x00762AB0). It gets `CShape::UpdateDisplacePoints` (0x00761200), `CTCShapeManager::GetInstantiationFromEnum` (0x007624E0) and `CTCShapeManager::EditUpdateDisplacement` (0x00762E10), each at its place in the order of the addresses; these three rows include the file. Other forms were tried: with the two constructors declared only, 0x00762E10 has 305 bytes instead of 311; with the constructor of CBasicShape as an inline body in a file of its own, its copy collides with the landed function 0x00762440. Six more rows include the same file (0x00761F40, 0x00762440, 0x00762AB0, 0x00764FC0, 0x00765080, 0x00765B10). They are in the kit because their objects change with it; their texts and names do not.

**The deleting destructor of CTCShapeManager.** The whole table 0x0126A2A4 uses it in slot 0. Its home 0x00765810 had a class of its own and the name `?ScalarDeletingDestructor@CTCShapeManager@@QAEPAXI@Z`; it takes the PDB name `??_GCTCShapeManager@@UAEPAXI@Z` and includes the file of the destructor 0x00762110. Its old text called the destructor `?Dtor@CTCShapeManager@@QAEXXZ`; the line with that name in reloc_bindings.tsv (witness 0x00765810) has no user after the kit.

**FractureShape.** 0x007634E0 had a full copy of 0x00763060 in its file, and 0x00763060 had the same body again. There is one text now: 0x00763060 includes the file of 0x007634E0.

**CTCDParticleEmitter::Create.** 0x006E11F0 is a static member; at HEAD it was a free function in a namespace made for the row.

**DEFAULT_RHSET.** The variable 0x01380104 was called `g_IdentityRHSet` (0x006E13E0, 0x006DFE70) and `DefaultAxes` (0x006E11F0); both names were made up. It is `` `anonymous namespace'::DEFAULT_RHSET ``, a file static of tcd_particle_emitter.obj: Ego_r.pdb and FableWin.pdb have the variable in that object with the type CRightHandedSet, and FableWin.pdb and Ego_d.pdb have its initializer with the unnamed namespace. Fable.exe has the constant data (0,0,1, 0,1,0) there and no initializer, while FableWin has one. All 13 places in Fable.exe that hold the address of one of its six words lie in the three rows 0x006DFE70, 0x006E11F0 and 0x006E13E0. The rows only declare the variable, as 0x00762620 does with its three strings. 0x006E13E0 and 0x006DFE70 are in the kit for this name alone.

**The three strings of 0x00762620.** Their names are as at HEAD: `CLOSED_STRING_NAME` 0x013BAD8C, `LINE_STRING_NAME` 0x013BAD90 and `LEGACY_SHAPE_TYPE` 0x013BAD94. The initializers 0x0121EE30 and 0x0121EE50 build the first two from "SHAPE_TYPE_CLOSED" and "SHAPE_TYPE_LINE", 0x0121EE70 copies the third from the first; Ego_r.pdb and FableWin.pdb have the three initializers in this order.

**`std::__find` and `std::__copy`.** 0x007640F0 searches the vector `CTCShapeManager::RegisteredInstantiations` for the destructor 0x00762110, its only caller, so its element type is `CTCShapeManager*` (the vector's name is from Ego_d.pdb). 0x00764BC0 copies `CCountedPointer<NShape::CSubdivisionTriangle>`.

**The nine-argument constructor of CHitParameters.** 0x00789238 is a function of the shared header engine/CHitParameters.h now and turns from strong to pick-any (HOME_CHANGE.tsv). All three PDBs have it in tc_trap.obj, which has nothing to do with the class, and the three other constructors in three more unrelated objects: each time the first object that uses it, as for an inline function. A small function in an unnamed namespace makes the row's object write it out; a comment says that it is not retail's.

**Optimisation switches.** 0x0078D250 and 0x00854DD0 have `optimize("s", on)` and `optimize("y", off)` around the include of engine/CHitParameters.h and `optimize("", on)` after it, because Fable.exe has the constructor 0x00789238 size-optimised with a frame pointer; the row 0x00789238 had `optimize("y", off)` at HEAD for its whole text and has it only around that include now. 0x0082FB90 has `optimize("s", on)` around the body of `_Rb_global<bool>::_M_decrement`, whose home 0x004294E2 is size-optimised. The own functions of the rows are outside these ranges.

**Compiler flag.** 0x0082FB90 is compiled with /Gr now (CATALOG_EDITS.tsv), because Fable.exe passes the pair of 0x0082F930 in ecx and edx and the shared STLport helpers are fastcall without a keyword. The own function is equal with and without it.

**Two copies that this kit adds.** The object of 0x0096C2E0 gains the destructor and `Release` of `CDefPointer<CDefClassBase>` (PK_DEBT.tsv). They have other bytes than the homes 0x0048550C and 0x00485033, which are size-optimised. Nothing in the object uses them, and the landed row 0x007677E0 has the same two copies, byte for byte.

**Tests.** The test of 0x0078D250 gets one more stub: the row object only declares the constructor of the damage map 0x00453554 now, so the test gives the linker a body for it. What the test checks is the same. The other tests are as at HEAD.

**Comments.** The head comments of the changed rows name the shared classes now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x006E11F0, 0x00762090, 0x00762110; wrong as at HEAD in 0x0096C2E0.
- Slot names against the homes: all 448 slots of the 13 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x0078D250: `?_M_erase@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$l` (home 0x00450903, 51 bytes)
  - 0x0078D250: `??1?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$less@W4E` (home 0x00451AC6, 66 bytes)
  - 0x00854DD0: `?_M_erase@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$l` (home 0x00450903, 51 bytes)
  - 0x00854DD0: `??1?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$less@W4E` (home 0x00451AC6, 66 bytes)
  - 0x0096C2E0: `??$GetPFirstThing@VCThingFilter_HasScriptName@@VCThing@@@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@@PAPAVCThing@@@Z` (home 0x0056D050, 34 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` (home 0x00434740) in 0x0078D250
  - `?clear@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$less` (home 0x0045128D) in 0x0078D250, 0x00854DD0
  - `??$GetTC@VCTCCreatureModeManager@@@CThing@@QAE_NPAPAVCTCCreatureModeManager@@@Z` (home 0x005CC447) in 0x0078D250
  - `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (home 0x00485033) in 0x0096C2E0
  - `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (home 0x0048550C) in 0x0096C2E0

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004A96F0: 0x004DABBC, 0x0078839A, 0x007898A3, 0x00961E80, 0x00961FB0; 0x006F0810: 0x00953BC0, 0x00B21630, 0x00BD8B30; 0x0075B8D0: 0x00764E90, 0x00B21DD0, 0x00BCD8F0; 0x0099EAE0: 0x00591F62, 0x005DCF70, 0x006D41F0, 0x009EB590.
- The test of 0x006E26F0, which is no row of this kit, has a variable of its own with the old name `g_IdentityRHSet`. It links only the object of 0x006E26F0.
- The check of the call sites names 0x007645C0, 0x007647A0, 0x00764D10 and 0x00765650 as callers of 0x007640F0 and 0x00764BC0 without a name. The four sites stand behind the end of these rows, in functions that are not landed (0x00764610, 0x00764880, 0x00764E30, 0x00765690).
- The test of 0x00765810 only prints PASS, as at HEAD.
- 0x0096C2E0 keeps local models of the intelligent pointers, the brain and the state group; two class tables of the pointer models have no counterpart in Fable.exe, the same as at HEAD.
- CTrack has no shared header; the unit file models it as before.
- 0x007560C0, 0x007563E0 and 0x00756D00 were in an older draft of this kit and are landed since.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 27.
- Behaviour tests (`logs/kit_tests.log`): 27 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 27 rows pass, 0 stop.
- Call targets (step 4c): C_SHAPES_1: 427 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SHAPES_1: 27 rows read, 37 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 27 row objects, 0 clashes; 15 new self names, 23 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 2; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SHAPES_1 renamed homes 11 call sites 51 groups to look at 3
- Local classes (`local_models.py`): 21 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 724 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 5 homes, 0x00755F40, 0x007640F0, 0x00764BC0, 0x00765810, 0x00789238, go from strong to pick-any: 1 deleting destructor, 3 template functions and members of class templates (0x00755F40, 0x007640F0, 0x00764BC0), 1 with the reason in HOME_CHANGE.tsv (0x00789238).
- Full gate, all steps, on this stage: GATES_PASS on 2103b300c3 (`logs/land_check.log`).

## Landing

- Queue subject: land: CTCShapeManager writes its whole class table and its functions stand in one unit; CTCDParticleEmitter::Create and the nine-argument constructor of CHitParameters use the shared classes (27 rows)
- Body: The constructor 0x00762090 and the destructor 0x00762110 of CTCShapeManager had local models; the class table 0x0126A2A4 had one slot and is whole now. 0x00761200, 0x007624E0 and 0x00762E10 join the unit of 0x00762620, as in the one object of Fable.exe. NShape::FractureShape (0x00763060) becomes a row that includes the file of its caller 0x007634E0. CTCDParticleEmitter::Create (0x006E11F0) was a free function over classes of its own. The variable 0x01380104 gets its name from the PDBs in the three rows that use it.
