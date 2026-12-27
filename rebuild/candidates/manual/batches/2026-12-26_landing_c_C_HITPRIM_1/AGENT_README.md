# C_HITPRIM_1: the hit-location primitives write their whole class tables, 36 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

36 rows. 17 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 3 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_HITPRIM_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0067F5B0 | `CCharString CPhysicalPrimitiveMesh_Methods::GetTypeAsString(void)` | `CCharString NHitLocations::CPhysicalPrimitiveMesh::GetToken(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0067F710 | `void * CPhysicalPrimitiveBase::`scalar deleting dtor'(unsigned int)` | `void * NHitLocations::CPhysicalPrimitiveSphere::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0067F740 | `CCharString CPhysicalPrimitiveCylinder_Methods::GetTypeAsString(void)` | `CCharString NHitLocations::CPhysicalPrimitiveCylinder::GetToken(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0067F770 | `void * CPhysicalPrimitiveBase::`scalar deleting dtor'(unsigned int)` | `void * NHitLocations::CPhysicalPrimitiveCylinder::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0067F7B0 | `void * CPhysicalPrimitiveBase::`scalar deleting dtor'(unsigned int)` | `void * NHitLocations::CPhysicalPrimitiveMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00814B90 | `void CPhysicalPrimitiveMesh::TransferBinaryIn(int)` | `void NHitLocations::CPhysicalPrimitiveMesh::TransferBinaryIn(CMemoryDataInputStream &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00814BA0 | `void CPhysicalPrimitiveMesh::TransferBinaryOut(int)` | `void NHitLocations::CPhysicalPrimitiveMesh::TransferBinaryOut(CDataOutputStream &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00814C10 | `void CPhysicalPrimitiveSphere::TransferBinaryOut(CDataOutputStream *)` | `void NHitLocations::CPhysicalPrimitiveSphere::TransferBinaryOut(CDataOutputStream &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00814D10 | `bool CPhysicalPrimitiveSphere::GetFirstIntersectionWithFiniteLine(CThing *, C3DVector c...` | `bool NHitLocations::CPhysicalPrimitiveSphere::GetFirstIntersectionWithFiniteLine(CThing const &, C3DVector const &, C3DVector const &, C3DVector &, C3DVector &, float)...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00814D90 | `bool NHitLocations::CPhysicalPrimitiveSphere::GetFirstIntersectionWithTriangle(CThing c...` | `bool NHitLocations::CPhysicalPrimitiveSphere::GetFirstIntersectionWithTriangle(CThing const &, std::vector<C3DVector> const &, C3DVector &, C3DVector &, float) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00814E10 | `bool CPhysicalPrimitiveSphere::IsPosInside(CThing *, C3DVector const &) const` | `bool NHitLocations::CPhysicalPrimitiveSphere::IsPosInside(CThing const &, C3DVector const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00814F90 | `void CPhysicalPrimitiveSphere::GetBoundingSphere(CThing *, C3DVector &, float &) const` | `void NHitLocations::CPhysicalPrimitiveSphere::GetBoundingSphere(CThing const &, C3DVector &, float &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00815010 | `void CPhysicalPrimitiveCylinder::TransferBinaryOut(CDataOutputStream *)` | `void NHitLocations::CPhysicalPrimitiveCylinder::TransferBinaryOut(CDataOutputStream &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00815620 | `void CPhysicalPrimitiveSphere::TransferBinaryIn(CMemoryDataInputStream *)` | `void NHitLocations::CPhysicalPrimitiveSphere::TransferBinaryIn(CMemoryDataInputStream &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00815770 | `bool NHitLocations::CPhysicalPrimitiveMesh::GetFirstIntersectionWithTriangle(CThing *, ...` | `bool NHitLocations::CPhysicalPrimitiveMesh::GetFirstIntersectionWithTriangle(CThing const &, std::vector<C3DVector> const &, C3DVector &, C3DVector &, float) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00815BA0 | `bool CPhysicalPrimitiveCylinder::GetFirstIntersectionWithFiniteLine(CThing *, C3DVector...` | `bool NHitLocations::CPhysicalPrimitiveCylinder::GetFirstIntersectionWithFiniteLine(CThing const &, C3DVector const &, C3DVector const &, C3DVector &, C3DVector &, floa...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00815C40 | `bool CPhysicalPrimitiveCylinder::GetFirstIntersectionWithTriangle(CThing *, void const ...` | `bool NHitLocations::CPhysicalPrimitiveCylinder::GetFirstIntersectionWithTriangle(CThing const &, std::vector<C3DVector> const &, C3DVector &, C3DVector &, float) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00A58B50 | `bool NBBBMaths::CSphere::GetFirstIntersectionWithTriangle(std::vector<C3DVector> const &, C3DVector &, C3DVector &) c...` | 0x00814D90 |
| 0x00A593F0 | `bool NBBBMaths::CCylinder::GetFirstIntersectionWithTriangle(std::vector<C3DVector> const &, C3DVector &, C3DVector &)...` | 0x00815C40 |
| 0x00A59FD0 | `bool NBBBMaths::CCylinder::GetFirstIntersectionWithFiniteLine(C3DVector const &, C3DVector const &, C3DVector &, C3DV...` | 0x00815BA0 |
| 0x0125B97C | `const NHitLocations::CPhysicalPrimitiveBase::`vftable'` | 0x0067F710, 0x0067F770, 0x0067F7B0 |
| 0x0129BA3C | `float const DELTA_NOTIONAL_ZERO` | 0x00814D10, 0x00814D90, 0x00814E10, 0x00814F90, 0x00815BA0, 0x00815C40 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x008158D0 - -> /O2 /Oy /W3 /Gr.

**Not a plain rename.** The class tables of `NHitLocations::CPhysicalPrimitiveBase` (0x0125B97C), `CPhysicalPrimitiveMesh` (0x0125B9B0), `CPhysicalPrimitiveSphere` (0x0125B9FC) and `CPhysicalPrimitiveCylinder` (0x0125BA4C) have 12 slots in Fable.exe. The objects of the three `Alloc` functions and of `CPhysicalPrimitiveInit::StatRegisterClass` wrote two, those of the deleting destructors one. Seventeen functions of the tables had made-up or truncated names or parameters. A call through a missing slot would read the bytes behind the table. The kit has 36 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0125B97C | `NHitLocations::CPhysicalPrimitiveBase` | 12 | 2 | 0 | 12 | 0 | 0x0067F710 0x0067F770 0x0067F790 0x0067F7B0 0x0067F9B0 0x0067FDB0 0x0067FDD0 |
| 0x0125B9B0 | `NHitLocations::CPhysicalPrimitiveMesh` | 12 | 2 | 0 | 12 | 0 | 0x0067F790 0x0067F7B0 0x0067F9B0 |
| 0x0125B9FC | `NHitLocations::CPhysicalPrimitiveSphere` | 12 | 2 | 0 | 12 | 0 | 0x0067F710 0x0067F9B0 0x0067FDB0 |
| 0x0125BA4C | `NHitLocations::CPhysicalPrimitiveCylinder` | 12 | 2 | 0 | 12 | 0 | 0x0067F770 0x0067F9B0 0x0067FDD0 |

**Renamed homes.** 17 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0067F5B0 | `?GetTypeAsString@CPhysicalPrimitiveMesh_Methods@@QAE?AVCCharString@@XZ` | `?GetToken@CPhysicalPrimitiveMesh@NHitLocations@@UBE?AVCCharString@@XZ` |
| 0x0067F710 | `??_GCPhysicalPrimitiveBase@@UAEPAXI@Z` | `??_GCPhysicalPrimitiveSphere@NHitLocations@@UAEPAXI@Z` |
| 0x0067F740 | `?GetTypeAsString@CPhysicalPrimitiveCylinder_Methods@@QAE?AVCCharString@@XZ` | `?GetToken@CPhysicalPrimitiveCylinder@NHitLocations@@UBE?AVCCharString@@XZ` |
| 0x0067F770 | `??_GCPhysicalPrimitiveBase@@UAEPAXI@Z` | `??_GCPhysicalPrimitiveCylinder@NHitLocations@@UAEPAXI@Z` |
| 0x0067F7B0 | `??_GCPhysicalPrimitiveBase@@UAEPAXI@Z` | `??_GCPhysicalPrimitiveMesh@NHitLocations@@UAEPAXI@Z` |
| 0x00814B90 | `?TransferBinaryIn@CPhysicalPrimitiveMesh@@QAEXH@Z` | `?TransferBinaryIn@CPhysicalPrimitiveMesh@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z` |
| 0x00814BA0 | `?TransferBinaryOut@CPhysicalPrimitiveMesh@@QAEXH@Z` | `?TransferBinaryOut@CPhysicalPrimitiveMesh@NHitLocations@@UBEXAAVCDataOutputStream@@@Z` |
| 0x00814C10 | `?TransferBinaryOut@CPhysicalPrimitiveSphere@@QAEXPAVCDataOutputStream@@@Z` | `?TransferBinaryOut@CPhysicalPrimitiveSphere@NHitLocations@@UBEXAAVCDataOutputStream@@@Z` |
| 0x00814D10 | `?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveSphere@@QBE_NPAVCThing@@ABVC3DVector@@1PAV3@2J@Z` | `?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@1AAV4@2M@Z` |
| 0x00814D90 | `?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABU?$vector@VC3DVector@@@@AAVC3DVector@@2M@Z` | `?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z` |
| 0x00814E10 | `?IsPosInside@CPhysicalPrimitiveSphere@@QBE_NPAVCThing@@ABVC3DVector@@@Z` | `?IsPosInside@CPhysicalPrimitiveSphere@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z` |
| 0x00814F90 | `?GetBoundingSphere@CPhysicalPrimitiveSphere@@QBEXPAVCThing@@AAVC3DVector@@AAM@Z` | `?GetBoundingSphere@CPhysicalPrimitiveSphere@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z` |
| 0x00815010 | `?TransferBinaryOut@CPhysicalPrimitiveCylinder@@UAEXPAVCDataOutputStream@@@Z` | `?TransferBinaryOut@CPhysicalPrimitiveCylinder@NHitLocations@@UBEXAAVCDataOutputStream@@@Z` |
| 0x00815620 | `?TransferBinaryIn@CPhysicalPrimitiveSphere@@QAEXPAVCMemoryDataInputStream@@@Z` | `?TransferBinaryIn@CPhysicalPrimitiveSphere@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z` |
| 0x00815770 | `?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NPAVCThing@@ABU?$vector@VC3DVector@@@@AAVC3DVector@@2M@Z` | `?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NABVCThing@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z` |
| 0x00815BA0 | `?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveCylinder@@QBE_NPAVCThing@@ABVC3DVector@@1PAV3@2J@Z` | `?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveCylinder@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@1AAV4@2M@Z` |
| 0x00815C40 | `?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveCylinder@@QBE_NPAVCThing@@PBXPAVC3DVector@@2J@Z` | `?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveCylinder@NHitLocations@@UBE_NABVCThing@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z` |

**Deleting destructors.** 3 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0067F710 0x0067F770 0x0067F7B0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0067F5B0 | CPhysicalPrimitiveMesh_Methods | none |
| 0x0067F5D0 | CPhysicalPrimitiveMesh | none |
| 0x0067F710 | CPhysicalPrimitiveBase | none |
| 0x0067F740 | CPhysicalPrimitiveCylinder_Methods | none |
| 0x0067F760 | CPhysicalPrimitiveCylinder | none |
| 0x0067F770 | CPhysicalPrimitiveBase | none |
| 0x0067F790 | CPhysicalPrimitiveBase CPhysicalPrimitiveMesh | none |
| 0x0067F7B0 | CPhysicalPrimitiveBase | none |
| 0x0067F9B0 | CDefString CPhysicalPrimitiveBase CPhysicalPrimitiveCylinder CPhysicalPrimitiveInit CPhysicalPrimitiveMesh CPhysicalPrimitiveSphere _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x0067FDB0 | CDefString CPhysicalPrimitiveBase CPhysicalPrimitiveSphere | none |
| 0x0067FDD0 | CDefString CPhysicalPrimitiveBase CPhysicalPrimitiveCylinder | none |
| 0x00814B80 | CPhysicalPrimitiveMesh | none |
| 0x00814B90 | CPhysicalPrimitiveMesh | none |
| 0x00814BA0 | CPhysicalPrimitiveMesh | none |
| 0x00814BB0 | CPhysicalPrimitiveMesh | none |
| 0x00814BC0 | CPhysicalPrimitiveMesh | none |
| 0x00814C10 | CDataOutputStream CPhysicalPrimitiveSphere | none |
| 0x00814C70 | CCharString CDefString CDefStringTable CPhysicalPrimitiveSphere CRightHandedSet CTCGraphicAppearance CTCPhysicsBase CThing | none |
| 0x00814D10 | CDefString CPhysicalPrimitiveSphere CThing CThingCreatureBase CThingDef_Physics | none |
| 0x00814D90 | CDefString CPhysicalPrimitiveSphere CSphere CThing CThingCreatureBase CThingDef_Physics vector | none |
| 0x00814E10 | CDefString CPhysicalPrimitiveSphere CSphere CThing CThingCreatureBase CThingDef_Physics | none |
| 0x00814F90 | CDefString CPhysicalPrimitiveSphere CSphere CThing CThingCreatureBase CThingDef_Physics | none |
| 0x00815010 | CDataOutputStream CDefString CPhysicalPrimitiveCylinder | none |
| 0x00815070 | C3DVector CIVCountedPointeeBase CIVCountedPointer CMatrix3x4 CMeshIntersectionData CPhysicalPrimitiveBase CPhysicalPrimitiveMesh CPhysicsMeshObject CSphere CTCPhysicsBase CThing CThingPhysicsMeshInfo | none |
| 0x00815200 | CPhysicalPrimitiveMesh CTCPhysicsBase CThing | none |
| 0x00815620 | CDataInputStream CDefString CMemoryDataInputStream CPhysicalPrimitiveSphere | none |
| 0x008156A0 | CDataInputStream CDefString CMemoryDataInputStream CPhysicalPrimitiveCylinder | none |
| 0x00815770 | CPhysicalPrimitiveMesh vector | none |
| 0x008158D0 | CCharString CDefPointer CDefString CDefStringTable CPhysicalPrimitiveBase CPhysicalPrimitiveCylinder CRightHandedSet CTCGraphicAppearance CTCPhysicsBase CThing CThingDef | none |
| 0x00815AA0 | CDefPointer CPhysicalPrimitiveBase CPhysicalPrimitiveCylinder CThing CThingCreatureBase CThingDef CThingGraphic | none |
| 0x00815BA0 | CCylinder CDefString CPhysicalPrimitiveCylinder CThing CThingCreatureBase CThingDef_Physics | none |
| 0x00815C40 | CCylinder CDefString CPhysicalPrimitiveCylinder CThing CThingCreatureBase CThingDef_Physics | none |
| 0x00815CE0 | C3DVector CPhysicalPrimitiveCylinder CTCPhysicsBase CThingCreatureBase | none |
| 0x00816000 | CBasicString CCharString CCharStringData CDefString CPersistTraits CPhysicalPrimitiveSphere CStringParser | none |
| 0x00816150 | CBasicString CCharString CCharStringData CDefString CPersistTraits CPhysicalPrimitiveCylinder CStringParser | none |
| 0x00816410 | CPhysicalPrimitiveCylinder | none |

**New headers** (one class each):

- engine/NHitLocations_CPhysicalPrimitiveCylinder.h
- engine/NHitLocations_CPhysicalPrimitiveMesh.h
- engine/NHitLocations_EPhysicalPrimitiveType.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/NHitLocations_CPhysicalPrimitiveBase.h | FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS | leaves out the three members that both PDBs mark as made by the compiler | 32 rows |
| engine/NHitLocations_CPhysicalPrimitiveCylinder.h | FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_HEIGHT | `GetCylinderHeight` in the class | 0x00815AA0 0x00815CE0 0x00816410 |
| engine/NHitLocations_CPhysicalPrimitiveCylinder.h | FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS | `GetCylinderRadius` in the class | 0x00815AA0 0x00815BA0 0x00815C40 0x00815CE0 0x00816410 |
| engine/NHitLocations_CPhysicalPrimitiveSphere.h | FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_SHARED_BASE | takes the base class and the enum from their own headers and leaves out the destructor that the compiler makes | 10 rows |

**Rule R1 (EXTRA_RULES.md).** All four classes have an `Alloc` function, and both PDBs mark their default constructors as made by the compiler. The headers declare none; the `Alloc` rows rely on the implicit ones. Fable.exe holds one copy of each that nothing calls. The copies in our objects have the same bytes and the same table.

| Constructor | Address in Fable.exe | Ego_r.pdb | FableWin.pdb | `Alloc` row | Expanded there at |
|---|---|---|---|---|---|
| `??0CPhysicalPrimitiveBase@NHitLocations@@QAE@XZ` | 0x0067F590 | compiler | compiler | the class is abstract | not visible: the derived constructors store their own table only |
| `??0CPhysicalPrimitiveMesh@NHitLocations@@QAE@XZ` | 0x0067F5A0 | compiler | compiler | 0x0067F790 | 0x0067F79E |
| `??0CPhysicalPrimitiveSphere@NHitLocations@@QAE@XZ` | 0x0067F6D0 | compiler | compiler | 0x0067FDB0 | 0x0067FDBE |
| `??0CPhysicalPrimitiveCylinder@NHitLocations@@QAE@XZ` | 0x0067F730 | compiler | compiler | 0x0067FDD0 | 0x0067FDDE |

The destructors of the mesh, the sphere and the cylinder are made by the compiler in both PDBs too and are not declared.

**The destructor of the base class** is written and `UAE` in both PDBs. Its body stands in the header, behind the switch that landed with 0x0067F560. The functions of these classes are in tc_hit_locations.obj; the destructor (FableWin.pdb) and the deleting destructors that expand it are in tc_hit_locations_def.obj, so the body was visible to another source file. Its home 0x0067F560 is no row of this kit and does not change.

**The four slots that are no row of the kit** agree with the names of their homes: 0x0067F570 `??_GCPhysicalPrimitiveBase`, 0x0067F6E0 `CPhysicalPrimitiveSphere::GetToken`, 0x0067F700 `CPhysicalPrimitiveSphere::GetType`, 0x00814EA0 `CPhysicalPrimitiveSphere::GetClosestPointToPos2D`.

**0x00816000 and 0x00816150, `Init` of the sphere and the cylinder.** The bodies of `CPersistTraits<CDefString>::TransferIn` and `CPersistTraits<float>::TransferIn` stand in engine/CPersistTraits.h. Both rows turn on its landed switches FABLE_RETAIL_CPERSISTTRAITS_CDEFSTRING_TRANSFERIN_BODY and FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY. With a declaration alone the function gets one stack slot more than Fable.exe.

**0x008158D0 `GetCylinderBaseAndTop` and 0x00816410 `GetClosestPointToPos2D` stand in one file.** The second one needs the body of the first in its own source file, so its landed file had a second strong definition of it. That one is the only one now, and 0x008158D0 is a thin row of the file. The file also held two copies from STLport that nothing calls and that differed from Fable.exe at HEAD: the constructor of `_Vector_base<float>` 0x00450E3A and the copy constructor of `vector<float>` 0x00477428. Both are compiled for size now and equal their homes, and so does the `__uninitialized_copy` they call (0x0045EFE5). The used copy of `GetRootsNumerically` 0x008185B0 in the same file still equals its home. The row 0x008158D0 takes the compiler flags of its parent, with `/Gr` (CATALOG_EDITS.tsv).

**The rows change from local classes to the shared headers (not a plain rename).** engine/NHitLocations_CPhysicalPrimitiveCylinder.h and engine/NHitLocations_CPhysicalPrimitiveMesh.h are new; the sphere and the base had a header. Base class, virtual functions, members, names and access are those of Ego_r.pdb, the slots and offsets are read from Fable.exe and agree with it. Both PDBs mark the default constructors, the copy constructors, `operator=` and the destructors of the three classes as made by the compiler; the headers do not declare them. `~CPhysicalPrimitiveBase` is written.

**Names.** Seventeen homes take the names of both PDBs. The three deleting destructors 0x0067F710 (sphere), 0x0067F770 (cylinder) and 0x0067F7B0 (mesh) were all called `CPhysicalPrimitiveBase`; each stands in slot 0 of the table of its class and is a thin row of the `Alloc` function of that class now. 0x0067F5B0 and 0x0067F740 were `GetTypeAsString`; the PDBs have `GetToken` in slot 2. No landed row outside the kit defines or calls one of the old names.

**`GetSphereRadius`, `GetCylinderRadius` and `GetCylinderHeight`** are written functions in both PDBs without a copy in Fable.exe; their callers expand them. The two of the cylinder stand in the shared header behind switches, since they need the headers of the thing classes.

**0x0067F9B0 `CPhysicalPrimitiveInit::StatRegisterClass`** uses the shared vector and engine/CPhysicalPrimitiveInit.h; its own stand-in for `_M_insert_overflow` (0x0067FF30) is gone. That copy is used and differed at HEAD (43 bytes against 218); it equals Fable.exe now, and so do the three functions it calls, `__uninitialized_copy` 0x0067FCF0, `__uninitialized_fill_n` 0x0067FD30 and `__destroy_aux` 0x0067FE60. Fable.exe has the three as functions of their own, `__fastcall`, and calls them from 0x0067FF30; three landed switches of the containers header give this form.

**Tests.** No test changes. The test of every row was run with the new text and passes.

**Comments.** The rows have new head comments; notes on the local classes are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0067F710, 0x0067F770, 0x0067F790, 0x0067F7B0, 0x0067F9B0, 0x0067FDB0, 0x0067FDD0.
- Slot names against the homes: all 192 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 36 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

The four default constructors in the table under rule R1 have a copy in Fable.exe that nothing calls, and no row in the repository.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 36.
- Behaviour tests (`logs/kit_tests.log`): 36 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 36 rows pass, 0 stop.
- Call targets (step 4c): C_HITPRIM_1: 185 references, 0 BAD, 0 BAD VALUE, 4 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_HITPRIM_1: 36 rows read, 30 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 36 row objects, 0 clashes; 29 new self names, 3 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_HITPRIM_1 renamed homes 29 call sites 10 groups to look at 0
- Local classes (`local_models.py`): 36 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 261 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- Header text (`hdreq.py`): 134 landed rows can reach the changed headers, 0 outside the kit change.
- The rows built are the rows claimed: 36.
- The length of 0x00814C70 is 156 bytes (`ret 8` at 0x00814D09), as the catalogue has it; the head comment at HEAD said 157.
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on b0f24fed06 (`logs/land_check.log`).

## Landing

- Queue subject: land: the hit-location primitives write their whole class tables, 36 rows
- Body: The sphere, cylinder and mesh primitives of NHitLocations had a local copy of their classes in every row, so the objects that make them wrote class tables of one or two slots where Fable.exe has 12. The three classes have one shared header each now, and every slot has the name of the PDBs.
