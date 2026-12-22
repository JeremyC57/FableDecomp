// std::vector<CArray<CRandomAppearanceMorph::CBodyPartMesh> >::resize(size_type newSize) -- STLport one-argument resize: resize(newSize, value_type()) with an empty CArray built and destroyed in the frame
// Leaf: ?resize@?$vector@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@V?$allocator@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086EE50, length 44 bytes, `ret 4`; no references (an unreferenced instantiation).
// Name: Ego_r.pdb 0x0085A0F0 and FableWin.pdb 0x0289CA70 have this spelling. Element type: the two callees, by their landed names, are
//   ?resize@?$vector@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@...QAEXIABV?$CArray@...@Z 0x0086EDE0 and std::vector<CBodyPartMesh>::~vector 0x006755A0
//   (~CArray is inline and adds nothing). Was the stand-in ?resize@CRecordVectorVector_0086ee50@@QAEXI@Z.
// Pick-any: ??1?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@XZ (the wrapper level over ~vector, inlined at every call here; VC7.1 still emits a copy, nothing refers to it. The landed 0x00675B10 emits the same).
// Shape: the landed resize(n) form (0x0056A230): the default CArray is three zero words stored from one `xor eax,eax`
// (count loaded into edx first), passed by address with the count, `this` left in ecx, destroyed after the call.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE          // 0x006755A0
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY  // 0x0086EDE0
#include "stlport/fable_map.h"
#include "engine/CRandomAppearanceMorph.h"

template void std::vector<CArray<CRandomAppearanceMorph::CBodyPartMesh> >::resize(unsigned int);
