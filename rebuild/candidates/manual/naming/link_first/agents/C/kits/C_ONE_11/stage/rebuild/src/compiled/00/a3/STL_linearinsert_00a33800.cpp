// std::__linear_insert(pair<unsigned long,C3DDummyObject>* first, pair<unsigned long,C3DDummyObject>* last, pair<unsigned long,C3DDummyObject> val, CKeyPairCompareLess comp) -- insertion-sort step: a value smaller than the first element shifts the run up one slot and goes first, anything else goes through the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@KVC3DDummyObject@@@std@@U12@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@std@@YIXPAU?$pair@KVC3DDummyObject@@@0@0U10@V?$CKeyPairCompareLess@KVC3DDummyObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A33800, 84 bytes, `ret 3Ch` (__fastcall: first in ecx, last in edx, the
// 0x38-byte value and the empty comparator on the stack).
// Callees: 0x00A314E0 std::__copy_backward(first, last, result, const random_access_iterator_tag&, ptrdiff_t*)
// (__fastcall, 3 stack arguments; also called from the three other sort helpers at 0x00A325CC/0x00A32D4C/0x00A3319C),
// 0x00A31320 std::__unguarded_linear_insert(last, val, comp) (__fastcall).
// Identity: the manifest's `CPersistContext_TransferableVector<CReverbEnvironmentEntry>::Resize` is propagated (no code
// references this body; it is the out-of-line COMDAT of an insertion-sort helper). The element is 0x38 bytes =
// pair<unsigned long, C3DDummyObject> (Ego_r.pdb C3DDummyObject 0x34: CMatrix3x4 Transform, long BoneIndex; the
// copy_backward callee is catalogued for pair<.., C3DDummyObject>), ordered by the unsigned key (`cmp ; jae`).
// Shape: copy_backward is inlined down to __copy_backward with the iterator-category tag as a 1-byte temporary homed
// in the dead comparator slot (`lea eax,[esp+48h]`, user-constructed tag) and a null distance pointer; `*first = val`
// is a 14-dword `rep movsd` (implicit operator=); in the else arm the by-value argument copy of `val` is memberwise --
// the key already loaded for the compare (`mov [eax],ecx`) then 13 dwords -- so pair has STLport's user copy
// constructor `first(p.first), second(p.second)` (the implicit one block-copies 14 dwords and loads the key in eax).
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/C3DDummyObject.h"
#include "engine/CVectorMap.h"

template void FABLE_STLP_FASTCALL std::__linear_insert(
    std::pair<unsigned long, C3DDummyObject>*, std::pair<unsigned long, C3DDummyObject>*, std::pair<unsigned long, C3DDummyObject>,
    CKeyPairCompareLess<unsigned long, C3DDummyObject>);
