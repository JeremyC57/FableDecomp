// CEnginePrimitiveManagerAnimatedMeshesBase::GetSupportedTypes(CEnginePrimitiveTypeList&) const -- append the three primitive types this manager handles (9, 0xb, 0xd) to the caller's type list
// Leaf: ?GetSupportedTypes@CEnginePrimitiveManagerAnimatedMeshesBase@@UBEXAAVCEnginePrimitiveTypeList@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD27F0, 176 bytes (+ int3 padding), `ret 4` (`this` is never read).
// Name: Ego_r.pdb and FableWin.pdb; slot 2 of the class's RTTI vftable (public virtual const).
// Callee: std::vector<long>::_M_insert_overflow 0x00440990 (landed), called out of line.
// Shape: three inline Add of the shared CEnginePrimitiveTypeList (a public CArray<long> in both PDBs), which binds the enum-to-long temporary for the inline push_back; the empty __true_type tag is
//   passed by const reference to the overflow call.
//   The overflow body stays visible (never expanded): it tells the compiler that the tag does not escape.
#include <new>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26   // the row's own copy of push_back is that of its home 0x00485FF3
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
#define FABLE_RETAIL_CENGINEPRIMITIVETYPELIST_ADD
#include "engine/CEnginePrimitiveTypeList.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CEnginePrimitiveManagerAnimatedMeshesBase.h"

void CEnginePrimitiveManagerAnimatedMeshesBase::GetSupportedTypes(CEnginePrimitiveTypeList& types) const
{
    types.Add(ENGINE_PRIMITIVE_ANIMATING_MESH);
    types.Add(ENGINE_PRIMITIVE_MORPHED_ANIMATING_MESH);
    types.Add(ENGINE_PRIMITIVE_ANIMATING_MESH_FROM_FILE);
}
