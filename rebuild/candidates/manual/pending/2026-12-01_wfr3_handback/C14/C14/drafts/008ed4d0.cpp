// std::for_each<CContainerItem*, CCreateItemNamesFromIndices>(first, last, f) -- call the functor on every element of [first, last) and return it (the persist container transfer
//   CTCContainer::OnSerialise 0x008ED2B0 calls it)
// Leaf: ??$for_each@PAU?$pair@JVCCharString@@@std@@VCCreateItemNamesFromIndices@@@std@@YI?AVCCreateItemNamesFromIndices@@PAU?$pair@JVCCharString@@@0@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ED4D0, length 61 bytes (+ int3 padding).
// Identity (wfr3 C14): the STLport 4.6 _algo.h for_each instantiation (stlport/fable_algorithm.h, FABLE_RETAIL_STLP_FOR_EACH_BODY: the body,
//   here instantiated out of line), the spelling the landed caller 0x008ED2B0 already binds at this address; Ego_r / FableWin name the same
//   pointer-range body ??$_For_each<...> (their Dinkumware for_each forwards to it; STLport has no _For_each). Its only callee is the functor's
//   operator()(const CContainerItem& item) at 0x008ed3b0. Was the made-up free Copy_ToNameInserter_008ed4d0 over an output-iterator stand-in (SDefEntry / CDefNameInserter).
//   The 4-byte functor (Ego_r struct_layouts: ItemNames, std::vector<CCharString>*) is row-local as in the landed target row 0x008ed3b0 and the caller 0x008ED2B0 (no engine
//   header declares it); its inline user constructor (FableWin.pdb ??0) keeps it non-POD, so the hidden result pointer travels in ecx.
// Shape: __fastcall, hidden result pointer in ecx, first in edx, last + the functor by value on the stack (`ret 8`); the functor word is copied
//   to the result slot on both exits.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

typedef std::pair<long, CCharString> CContainerItem;

class CCreateItemNamesFromIndices {
public:
    std::vector<CCharString>* ItemNames;                                  // +0x00
    CCreateItemNamesFromIndices(std::vector<CCharString>& v) : ItemNames(&v) {}
    void operator()(const CContainerItem& item);                    // 0x008ed3b0
};

template CCreateItemNamesFromIndices __fastcall std::for_each(CContainerItem*, CContainerItem*, CCreateItemNamesFromIndices);
