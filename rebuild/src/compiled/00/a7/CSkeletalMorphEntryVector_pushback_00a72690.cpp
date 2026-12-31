// CSkeletalMorphEntryVector::push_back(const SSkeletalMorphEntry& x) -- STLport vector push_back of a 20-byte record {CCharString, four longs}: copy-construct at the finish when there is room, else the overflow path
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@VC3DHelperPoint@@@std@@V?$allocator@U?$pair@VCCharString@@VC3DHelperPoint@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@VC3DHelperPoint@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A72690, length 112 (97 + int3 padding) bytes.
// Label correction: the catalog "CScriptModuleFullTransition::OnInitLeaf" is a propagated name; the body is
// an STLport vector<T>::push_back (`this` is the vector: start +0, finish +4, end_of_storage +8) called
// from CTCSkeletalMorph::AddSkeletalMorph (0x00A72BCA). The element type is not identified; it is named after that caller.
// Callees: CCharString copy ctor @ 0x0099EC30, _M_insert_overflow(pos, x, __false_type, 1, true) @ 0x00A71FC0.
// Shape: the landed 0x00CB7210 push_back: placement new under VC's null test with a `__forceinline`
// memberwise copy ctor, finish re-read and advanced by 0x14; the empty __false_type temporary is homed in
// the dead `x` argument slot.
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DHelperPoint.h"
#include "stlport/fable_containers.h"

template void std::vector<std::pair<CCharString, C3DHelperPoint> >::push_back(const std::pair<CCharString, C3DHelperPoint>&);
