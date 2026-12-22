#ifndef FABLE_ENGINE_CPHYSICSMESHOBJECT_H
#define FABLE_ENGINE_CPHYSICSMESHOBJECT_H
#include "engine/CBaseClass.h"
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVVOLUMES
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
class CContainmentVolume;
#endif
class CCharString;class C3DVector;class CMeshIntersectionData;
// Ego_r TPI size40, CBaseClass base, Mesh+4, PositionMatrix+8, Scale+38.
// Native GetPhysicsMeshObject 006b0850 and destructor00a127d0 agree.
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_MATRIX
#include "engine/CMatrix3x4.h"
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT
#include "engine/CIVCountedPointer.h"
class CPhysicsMesh;
#endif
class CPhysicsMeshObject : public CBaseClass {
private:
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT
    // Retail opt-in (chunk 734, row 0x004A1CB0 CWorld::PreparePrimitivesForEngine): the member's Ego_r.pdb type (same offset and
    // size) and FableWin.pdb's inline ?GetMesh@CPhysicsMeshObject@@QBE?AV?$CIVCountedPointer@$$CBVCPhysicsMesh@@@@XZ (no Ego_r.pdb
    // copy; PreparePrimitivesForEngine copies the pointer and AddRefs it in place, 0x004A2084..8B). Needs FABLE_RETAIL_CIVCOUNTEDPOINTER
    // (the counted copy constructor) and the includer's complete CPhysicsMesh for the returned pointer's operator->.
    CIVCountedPointer<const CPhysicsMesh> Mesh;
public:
    CIVCountedPointer<const CPhysicsMesh> GetMesh() const { return Mesh; }
private:
#else
    unsigned char Mesh[4]; // CIVCountedPointer<const CPhysicsMesh>
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_GETNOHELPERS
    // LF5 opt-in (link-first, rows 0x00A11750 / 0x00A11800): Ego_r.pdb 0x00B7F1F0 / 0x00B7F2A0 + FableWin.pdb 0x031D18D0 / 0x031D1960
    // ?GetNoHelperPoints@CPhysicsMeshObject@@QBEJABVCCharString@@@Z and ?GetNoDummyObjects@CPhysicsMeshObject@@QBEJABVCCharString@@@Z, out of line in
    // retail (`mov ecx,[ecx+4] ; jmp` to the Mesh's CPhysicsMesh method). Declarations only: no layout change.
public:
    long GetNoHelperPoints(const CCharString& name) const;              // 0x00A11750
    long GetNoDummyObjects(const CCharString& name) const;              // 0x00A11800
private:
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_GETALLDUMMYOBJECTNAMES
    // Opt-in (row 0x00A11810): Ego_r.pdb / FableWin.pdb ?GetAllDummyObjectNames@CPhysicsMeshObject@@QBEXAAV?$vector@VCCharString@@...@Z. Declaration only.
public:
    void GetAllDummyObjectNames(std::vector<CCharString>& names) const;     // 0x00A11810
private:
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_MATRIX
    // Chunk 756 (row 0x00A11C20): the member's Ego_r.pdb type (CMatrix3x4, same offset and size).
    CMatrix3x4 PositionMatrix;
#else
    unsigned char PositionMatrix[48]; // CMatrix3x4
#endif
    float Scale;
    float OO_Scale;
public:
#ifdef FABLE_RETAIL_MESH_OBJECT_POSITION_CTOR_PASS31
    // Ego_r 00b80a30 and FableWin 031d1160 agree on the counted mesh and both const references.
    CPhysicsMeshObject(const CIVCountedPointer<const CPhysicsMesh>& mesh, const C3DVector& position,
                       const class CRightHandedSet& axes, float scale);
#endif
    virtual ~CPhysicsMeshObject();
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVIGATION_LINE_LIST
    // Ego_r 00B80A00 and FableWin 031D2D60. The retail functor calls 00A12C90.
    bool HasNavigationLineListInfo() const;
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVIGATIONLINELEVELS
    // NF394 opt-in (rows 0x00A127C0 / 0x006A4F10): Ego_r.pdb (0x00B80500, lib_physics_mesh_object_2.obj, 8 bytes) / FableWin.pdb
    // (0x031D2AC0) ?GetNumberOfNavigationLineLevels@CPhysicsMeshObject@@QBEJXZ (public, const, long), out of line at retail 0x00A127C0
    // (`mov ecx,[ecx+4] ; jmp 0x00A73CF0`, the Mesh's CPhysicsMesh::GetNumberOfNavigationLineLevels, as Ego_r 0x00B80500 -> 0x00C12630).
    // Called by CThingPhysical::GetNoNavCollisionLineLists 0x006A4F10 and the CTCGraphicAppearance navigation-mesh draw (0x004BD4C4 /
    // 0x004BD5FB; FableWin DrawNavigationMesh). Declaration only: no layout change.
    long GetNumberOfNavigationLineLevels() const;                        // 0x00A127C0
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_ZEDGE
    // wf18 (row 0x007EB6A0): Ego_r.pdb ?GetBoundingBoxZEdge@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ, out of line at 0x00A11BA0 (landed).
    C3DVector GetBoundingBoxZEdge() const;  // 0x00A11BA0
#endif
#ifdef FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
    // Both donor publics and both calls in the transition-point loop.
    void GetAllHelperPointNames(std::vector<CCharString>& names) const;
    C3DVector GetHelperPointPositionStatic(const CCharString& name, long index) const;
#endif
#ifdef FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
    // Both donor PDBs declare this const reference and signed layer index.
    void GetNavigationLineList(std::vector<C2DLineF>& lines, long layer) const;
#endif
    bool HasContainmentVolume(const CCharString&) const;
    bool GetPointIntersectionFromTo(const C3DVector&,const C3DVector&,CMeshIntersectionData&) const;
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_SPHEREINTERSECTION
    // Retail opt-in (chunk Q8, row 0x006A4FB0 CThingPhysical::GetFirstCollision): Ego_r.pdb / FableWin.pdb
    // ?GetSphereIntersectionFromTo@CPhysicsMeshObject@@QBE_NMABVC3DVector@@0AAVCMeshIntersectionData@@@Z, out of line at retail
    // 0x00A120D0. Declaration only: no layout change.
    bool GetSphereIntersectionFromTo(float,const C3DVector&,const C3DVector&,CMeshIntersectionData&) const;   // 0x00A120D0
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_EDGES
    // Chunk 756 (rows 0x00875F00 / 0x00A11C20): Ego_r.pdb ?GetBoundingBoxXEdge@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ (0x00A11C20)
    // and ?GetBoundingBoxYEdge@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ (0x00A11C90), out of line, by value.
    C3DVector GetBoundingBoxXEdge() const;
    C3DVector GetBoundingBoxYEdge() const;
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVIGATION
    // Retail opt-in (chunk Q23, row 0x0063F7C0 ForEachInRoughArea<CThingPhysical, CFilter_Bind3<...>, CThingFindNavigationLayerAt>):
    // Ego_r.pdb ?GetNavigationLevelAt@CPhysicsMeshObject@@QBEJABVC3DVector@@@Z and ?IsPointContainedInBoundingBox@CPhysicsMeshObject@@
    // QBE_NABVC3DVector@@@Z, out of line in retail at 0x00A11D10 / 0x00A12890 (the catalog's CMainGameComponent::BeginInputLoading at
    // 0x00A12890 is a propagated label; calls at 0x0063F9EB / 0x0063F9A4 on a GetPhysicsMeshObject temporary). Declarations only.
    long GetNavigationLevelAt(const C3DVector& pos) const;               // 0x00A11D10
    bool IsPointContainedInBoundingBox(const C3DVector& pos) const;      // 0x00A12890
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_CONTAINMENTVOLUME
    // Ego_r.pdb / FableWin.pdb ?IsInContainmentVolume@CPhysicsMeshObject@@QBE_NABVCCharString@@ABVC3DVector@@M@Z (retail 0x00A128E0)
    // and ?PeekRoughProportionOfSphereContainedInVolume@CPhysicsMeshObject@@QBEMABVCCharString@@ABVC3DVector@@M@Z (retail 0x00A12AB0).
    // Declarations only.
    bool IsInContainmentVolume(const CCharString& name, const C3DVector& pos, float radius) const;   // 0x00A128E0
    float PeekRoughProportionOfSphereContainedInVolume(const CCharString& name, const C3DVector& pos, float radius) const;   // 0x00A12AB0
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_BOUNDINGBOXCONTAINS
    // Retail opt-in (agentNF27, rows 0x00A12890 / 0x0063F150 / 0x0063F1E0): Ego_r.pdb / FableWin.pdb
    // ?IsSpherePartContainedInBoundingBox@CPhysicsMeshObject@@QBE_NABVC3DVector@@M@Z (retail 0x00A11F20: the radius scaled by OO_Scale
    // +0x3C, the point taken into mesh space by the inverse PositionMatrix), the callee of IsPointContainedInBoundingBox 0x00A12890
    // (`push 0 ; push pos ; call 0x00A11F20` with ecx passed through, i.e. the sphere test with a zero radius). IsPointContainedIn-
    // BoundingBox is declared here too unless FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVIGATION (above) already declares it. Declarations
    // only: no layout change.
    bool IsSpherePartContainedInBoundingBox(const C3DVector& pos, float radius) const;   // 0x00A11F20
#ifndef FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVIGATION
    bool IsPointContainedInBoundingBox(const C3DVector& pos) const;                      // 0x00A12890
#endif
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_SETPOSITIONMATRIX
    // Retail opt-in (wf1, row 0x00A114B0): Ego_r.pdb / FableWin.pdb
    // ?SetPositionMatrix@CPhysicsMeshObject@@QAEXABVC3DVector@@ABVCRightHandedSet@@M@Z, out of line at retail 0x00A114B0 (sole caller
    // the constructor 0x00A12CC0). Declaration only: no layout change.
    void SetPositionMatrix(const C3DVector& position,const class CRightHandedSet& axes,float scale);   // 0x00A114B0
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_RIGIDBODY
    // Retail opt-in (wf17, row 0x0075B000 CTCPhysicsRigidBody::InitialiseBody): Ego_r.pdb / FableWin.pdb
    // ?GetBoundingBoxZEdge@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ, ?GetCentreOfGravity@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ and
    // ?GetRigidBodyBoundingPoints@CPhysicsMeshObject@@QBEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z, out of line.
    // Declarations only: no layout change. Needs the includer's std::vector (stlport/fable_containers.h) and C3DVector.
    C3DVector GetBoundingBoxZEdge() const;                               // 0x00A11BA0
    C3DVector GetCentreOfGravity() const;                                // 0x00A11EC0
    void GetRigidBodyBoundingPoints(std::vector<C3DVector>& points) const;   // 0x00A12840
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVVOLUMES
    // Retail opt-in (chunk 2005, row 0x00A12EE0): Ego_r.pdb
    // ?GetNavigationLevelVolumes@CPhysicsMeshObject@@QBEXAAV?$CVectorMap@JV?$CCountedPointer@VCContainmentVolume@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@@@Z.
    void GetNavigationLevelVolumes(CVectorMap<long,CCountedPointer<CContainmentVolume>,CKeyPairCompareLess<long,CCountedPointer<CContainmentVolume> > >& volumes) const;
#endif
#ifdef FABLE_RETAIL_CPHYSICSMESHOBJECT_CENTRE
    // Nested opt-in (chunk 760, row 0x00A11AE0): Ego_r.pdb ?GetBoundingBoxCentre@CPhysicsMeshObject@@QBE?AVC3DVector@@XZ.
    C3DVector GetBoundingBoxCentre() const;                              // 0x00A11AE0
#endif
};
FABLE_STATIC_ASSERT_AT(113, sizeof(CPhysicsMeshObject)==0x40);
#endif
