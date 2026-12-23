// CEnginePrimitiveManagerRepeatedStaticMeshes::GetSupportedTypes(CEnginePrimitiveTypeList&) const -- append the one primitive type this manager handles (0x2a) to the caller's type list
// Leaf: ?GetSupportedTypes@CEnginePrimitiveManagerRepeatedStaticMeshes@@UBEXAAVCEnginePrimitiveTypeList@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9BFA0, 62 bytes (+ int3 padding), `ret 4` (`this` is never read).
// Name: Ego_r.pdb and FableWin.pdb; slot 2 of the class's RTTI vftable (public virtual const).
// Callee: std::vector<long>::_M_insert_overflow 0x00440990 (landed), called out of line.
// Shape: one inline Add of the shared CEnginePrimitiveTypeList (a public CArray<long> in both PDBs), which binds the enum-to-long temporary for the inline push_back; the empty __true_type tag is
//   passed by const reference to the overflow call.
#include <new>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26   // the row's own copy of push_back is that of its home 0x00485FF3
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
#define FABLE_RETAIL_CENGINEPRIMITIVETYPELIST_ADD
#include "engine/CEnginePrimitiveTypeList.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_OVERRIDES
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"

void CEnginePrimitiveManagerRepeatedStaticMeshes::GetSupportedTypes(CEnginePrimitiveTypeList& types) const
{
    types.Add(static_cast<EEnginePrimitiveType>(0x2a));   // FableWin.pdb EEngineInternalPrimitiveType: ENGINE_INTERNAL_PRIMITIVE_REPEATED_STATIC_MESH
}
