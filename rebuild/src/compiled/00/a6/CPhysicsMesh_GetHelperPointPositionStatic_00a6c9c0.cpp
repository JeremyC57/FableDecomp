// CPhysicsMesh::GetHelperPointPositionStatic(const CCharString& name, long index) const -- the static (mesh-space) position of the index-th helper point registered under the name
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6C9C0, 49 bytes (+15 int3), thiscall `ret 0Ch` (hidden C3DVector
//   result, name, index). Ego_r.pdb `?GetHelperPointPositionStatic@CPhysicsMesh@@QBE?AVC3DVector@@ABVCCharString@@J@Z`.
// Callee: CVectorMap<CCharString,C3DHelperPoint,CCompareString<C3DHelperPoint> >::LowerBound 0x00A6F290 (landed under the
//   propagated CNavLineMapValue name; 20-byte entries = pair<CCharString, C3DHelperPoint>; entry pointer in eax).
// Caller: 0x00A11778 (CPhysicsMeshObject code, which scales the returned vector by the object's transform).
// Label: the manifest's "CVectorMap_GetValueByIndex" is descriptive; the map is CPhysicsMesh::HelperPoints (+0x10) and
//   the value read is C3DHelperPoint::Position, so it is the PDB's CPhysicsMesh::GetHelperPointPositionStatic.
// Layout: Ego_r.pdb CPhysicsMesh with the retail 16-byte CVectorMap: HelperPoints +0x10; C3DHelperPoint = { C3DVector
//   Position +0, long BoneIndex +0xC } (16 bytes), so an entry is 20 bytes and Position sits at entry +4.
// Shape: `return HelperPoints.LowerBound(name)[index].second.Position;` -- `lea ecx,[ecx+ecx*4]` is the 20-byte stride,
//   the C3DVector copied into the hidden result word by word through its memberwise user copy constructor (stores
//   through eax, the source re-based in ecx after the first load); the implicit copy keeps the result pointer apart
//   (`push esi ; mov ecx,eax`, 51 v 49). C3DVector is 1-aligned in retail (pack(1)).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a6c9c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetHelperPointPositionStatic@CPhysicsMesh@@QBE?AVC3DVector@@ABVCCharString@@J@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_PHYSICS_HELPER_POSITION_PASS33
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_PHYSICS_MESH_BASELINE_PASS30
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_C2DLINEF_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#ifdef _MSC_VER
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#endif
#include "fable_assert.h"
#include "engine/C2DLineF.h"
#include "engine/CPlane.h"
#include "engine/CPhysicsMesh.h"
#include "engine/GFAngles.h"
#include "engine/fable_script_text.h"

C3DVector CPhysicsMesh::GetHelperPointPositionStatic(const CCharString& name, long index) const
{
    return HelperPoints.LowerBound(name)[index].second.GetPosition();
}
