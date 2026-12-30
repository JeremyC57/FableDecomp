// CArray<C3DGroup2>::push_back() -- appends a default-constructed C3DGroup2 (BoneIndex -1, empty VertexBlends) to the array
// Leaf: ?push_back@?$CArray@VC3DGroup2@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE8490, length 45 bytes.
// Callees: C3DGroup2::C3DGroup2() @ 0x00AC40C0 (landed), std::vector<C3DGroup2>::push_back(const C3DGroup2&)
//          @ 0x00AE83D0 (called), free @ 0x00BFEA14 (the temporary's VertexBlends release).
// Label: the manifest's "CTCInventory::SetHighlightedItemAsQuickAccessItem" is propagated; the body works on
//        `this` as a 16-byte-element vector and builds C3DGroup2 temporaries exactly like
//        CParticleProgram::AddGroup (0x00AE37D0) does for SimGroups (+0xFC) and NonSimGroups (+0x108).
// Layout: retail CArray<T> is 12 bytes {first, last, end_of_storage}; C3DGroup2 is {long BoneIndex,
//         CArray<C3DVertexBlend2> VertexBlends} = 16 bytes (the landed 0x00AC40C0 model).
// Shape: a bare temporary argument reuses the constructor's returned `this` (push eax); its inline
//        destructor is the CArray release `if (data) free(data)`.

#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_C3DGROUP2_ADDVERTEXBLEND
#define FABLE_RETAIL_CARRAY_PUSHBACK_DEFAULT_DECL
#include "stlport/fable_containers.h"
#include "engine/C3DGroup2.h"
namespace std { template<> void vector<C3DGroup2>::push_back(const C3DGroup2& x); }   // 0x00AE83D0
template <class T> void CArray<T>::push_back() { std::vector<T>::push_back(T()); }
template void CArray<C3DGroup2>::push_back();
