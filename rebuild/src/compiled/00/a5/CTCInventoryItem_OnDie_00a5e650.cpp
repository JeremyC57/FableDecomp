// CVertexStreamFormat::~CVertexStreamFormat() -- the compiler-generated destructor: frees DataElements (+0x04), then ~CBaseClass
// Leaf: ??1CVertexStreamFormat@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5E650.
// Identity: Ego_r.pdb layout (CArray<CDataElement> DataElements +0x04; base CBaseClass); the body sits next to the class's own deleting destructor.
// Callees: free 0x00BFEA14, ~CBaseClass 0x0099A2E0 (tail jump).
// Form: the class type record in Ego_r.pdb and FableWin.pdb flags the destructor compiler-generated (compgen=1), and the retail body stores no
//   vftable, so it is the implicit destructor. Was the propagated label CTCInventoryItem::OnDie.
#include "engine/CVertexStreamFormat.h"

// Emission harness (owner 2026-12-19, compiler-generated destructors land in their implicit form); not a retail function.
namespace {
template <class T>
struct CImplicitDestructorEmission {
    static void Destroy(T* object) { object->T::~T(); }
};
template struct CImplicitDestructorEmission<CVertexStreamFormat >;
}
