// std::transform(CThing** first, CThing** last, back_insert_iterator<vector<CIntelligentPointer<CThing> > > result, CToIntelligentPointer op) -- wrap every raw thing pointer of [first, last) in an intelligent pointer and push it onto the destination vector, return the advanced back inserter
// Leaf: ??$transform@PAPAVCThing@@V?$back_insert_iterator@V?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@@std@@VCToIntelligentPointer@?A0x1491a608@@@std@@YI?AV?$back_insert_iterator@V?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@@0@PAPAVCThing@@0V10@VCToIntelligentPointer@?A0x1491a608@@@Z
// Flags: /Gr
// /Gr: the range helpers 0x004AA140 / 0x004AA190 that vector::_M_insert_overflow 0x004AC940 calls take first / last in ecx / edx.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008099B0, length 181 bytes (+ int3 padding), `ret 0Ch`.
// Callers: CTCTargetingPlayer::PostProcessTargetedThing @ 0x00803B20 (call 0x00803BFD: `ecx` = the returned inserter's
//   slot, `edx` = first, then last, the back inserter and the one-byte functor pushed).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 /
//   ~CBaseIntelligentPointer @ 0x00A01C10; the vector's _M_insert_overflow @ 0x004AC940 (thiscall: position, x, the
//   __false_type tag, 1, true). Vtable 0x01238C6C = CIntelligentPointer<CThing>.
// Identity: the transform instance over CThing** into a back_insert_iterator<vector<CIntelligentPointer<CThing> > > with the anonymous-namespace
//   functor `class CToIntelligentPointer`, `__fastcall` (`YI`), returning the inserter: Ego_r.pdb 0x007CC760 spells it with its Dinkumware helper
//   name `std::_Transform<...>` and FableWin.pdb 0x024DAB30 as `std::_Transform1<...>`; retail links STLport 4.6.2, whose public algorithm is
//   `std::transform` (RULINGS 2026-12-15 Q2 / A2.3, as 0x007896AF and 0x0080EC50). The PDB names are identity witnesses, not the spelling.
// Respell (pass 34 r03): was the bare `std::_Transform` leaf over a row-local copy of the loop; now the shared stlport/fable_algorithm.h body
//   (FABLE_RETAIL_STLP_TRANSFORM_PASS30), and the functor is a class as both PDBs give it (`VCToIntelligentPointer@?A0x...`).
// Shape: STLport `for (; first != last; ++first, ++result) *result = op(*first); return result;` in a /Gr TU: the hidden
//   result pointer in ecx (spilled), first in edx, last/dest/func on the stack. The functor returns a CIntelligentPointer
//   built straight in the frame temporary (CBaseIntelligentPointer(), the derived vtable store, SetPItem(thing)); the
//   inserter's `container->push_back(temp)` is STLport's inline push_back -- in place through the placement-new null test
//   and the copy constructor (base ctor, vtable, `SetPItem(other.GetPItem())`), `++_M_finish`, else
//   `_M_insert_overflow(_M_finish, x, __false_type(), 1, true)` with the tag homed in a frame byte -- then the temporary's
//   destructor. The 8-byte temporary gives VC7.1's `and esp,-8` frame.
#include "fable_compiler.h"
// Name fix: the local CBaseIntelligentPointer / CIntelligentPointer / std::vector / back_insert_iterator stand-ins replaced by
//   the shared engine/CIntelligentPointer.h (retail branch, FABLE_RETAIL_CINTELLIGENTPOINTER_COPY) over engine/CThing.h and
//   stlport/fable_containers.h (STLport 4.6 vector with its allocator, FABLE_RETAIL_STLP_BACK_INSERTER): the overflow call 0x004AC940 binds
//   ?_M_insert_overflow@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThing@@@@ABV3@ABU__false_type@2@I_N@Z
//   (the landed row's own leaf; was the allocator-less public ...QAEXPAV...ABU__false_type@@K_N@Z).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL   // the copy constructor holds the item in a local, as 0x004AA190 does
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_TRANSFORM_PASS30
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"

namespace {
class CToIntelligentPointer {
public:
    CIntelligentPointer<CThing> operator()(CThing* thing) const { return CIntelligentPointer<CThing>(thing); }
};
}

namespace std {
template back_insert_iterator<vector<CIntelligentPointer<CThing> > > FABLE_FASTCALL transform(
    CThing**, CThing**, back_insert_iterator<vector<CIntelligentPointer<CThing> > >, CToIntelligentPointer);
}
