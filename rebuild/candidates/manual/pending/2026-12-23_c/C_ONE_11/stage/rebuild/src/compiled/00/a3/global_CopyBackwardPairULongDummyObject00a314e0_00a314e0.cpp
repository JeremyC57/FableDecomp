// _global::CopyBackward_PairULongDummyObject_00a314e0(pair<unsigned long,C3DDummyObject>*, pair<unsigned long,C3DDummyObject>*, pair<unsigned long,C3DDummyObject>*, const random_access_iterator_tag&, int*) -- SGI __copy_backward over 0x38-byte POD pairs
// Leaf: ??$__copy_backward@PAU?$pair@KVC3DDummyObject@@@std@@PAU12@H@std@@YIPAU?$pair@KVC3DDummyObject@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A314E0, length 73 bytes (+ int3 padding).
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall: first in
// ecx, last in edx, result + the two tag arguments on the stack, `ret 0Ch`). The count is (last - first) / 0x38
// (`imul 92492493h ; add ; sar 5`); each step moves both pointers back one element and copies it with the implicit
// operator= of a POD, which VC7.1 emits as a 14-dword `rep movsd`. Element identity: pair<unsigned long, C3DDummyObject>
// (Ego_r.pdb C3DDummyObject 0x34: CMatrix3x4 Transform + long BoneIndex); the caller 0x00A33800 __linear_insert
// (landed by chunk 330) passes this pair type. The manifest's `_Copy_backward` label is the Dinkumware name propagated
// across byte-identical bodies.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, C3DDummyObject> TElem;
typedef CKeyPairCompareLess<unsigned long, C3DDummyObject> TLess;
template TElem* __fastcall std::__copy_backward(TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*);
