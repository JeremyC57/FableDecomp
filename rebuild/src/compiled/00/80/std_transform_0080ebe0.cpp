// std::transform(CIntelligentPointer<CThing>* first, CIntelligentPointer<CThing>* last, std::back_insert_iterator<std::vector<CThing*> > result, CGetThingFromIntelligentPointer opr) -- STLport transform of an intelligent-pointer array into a vector of raw thing pointers through a back inserter, returning the inserter
// Leaf: ??$transform@PAV?$CIntelligentPointer@VCThing@@@@V?$back_insert_iterator@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@std@@VCGetThingFromIntelligentPointer@?A0xf0da13e4@@@std@@YI?AV?$back_insert_iterator@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@0@PAV?$CIntelligentPointer@VCThing@@@@0V10@VCGetThingFromIntelligentPointer@?A0xf0da13e4@@@Z
// Retail: Fable.exe @ 0x0080EBE0, 107 bytes (+ int3 padding), `ret 0Ch`: __fastcall (the algorithm TUs are /Gr) returning
//   the 4-byte back_insert_iterator through the hidden pointer in ecx (it has a user constructor), first in edx; last,
//   the inserter and the empty functor (a pushed byte) on the stack.
// Caller: CTCDExplosion::UpdateExplosiveAdditionalImpulse 0x0080C5D0. Callees: CBaseIntelligentPointer::GetPItem
//   0x00A01B50, vector<CThing*>::_M_insert_overflow 0x00436AC0 (the shared body, kept out of line).
// Identity: Ego_r.pdb `??$_Transform@PAV?$CIntelligentPointer@VCThing@@@@V?$back_insert_iterator@V?$vector@PAVCThing@@...
//   VCGetThingFromIntelligentPointer@?A0x41ace303@@` (the CTCDExplosion TU's anonymous-namespace functor; FableWin.pdb has
//   the same functor in the TLC TU). Label: catalogued `std_vector_CopyToIntelligentPointer` (descriptive, direction wrong).
// Shape: STLport `for (; first != last; ++first, ++result) *result = opr(*first); return result;` -- the inserter's
//   container pointer is held in esi and its argument slot reused for the pushed value AND the overflow's __true_type tag
//   (the overflow body is visible, out of line and never touches its tag -- GOTCHA 1276).
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"

#include "engine/CThing.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
namespace {
class CGetThingFromIntelligentPointer {                      // empty functor (anonymous namespace of the TU)
public:
    CThing* operator()(const CIntelligentPointer<CThing>& p) const { return p.Get(); }
};
}
namespace std {
template <class InputIter, class OutputIter, class UnaryOperation>
OutputIter __fastcall transform(InputIter first, InputIter last, OutputIter result, UnaryOperation opr)
{
    for (; first != last; ++first, ++result)
        *result = opr(*first);
    return result;
}
template back_insert_iterator<vector<CThing* > > __fastcall transform(CIntelligentPointer<CThing>*,
    CIntelligentPointer<CThing>*, back_insert_iterator<vector<CThing* > >, CGetThingFromIntelligentPointer);
}