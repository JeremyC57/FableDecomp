// std::__uninitialized_fill_n(CTCDivineWrath::PerEffectInfo* first, unsigned int n, const CTCDivineWrath::PerEffectInfo& x, const __false_type&) -- STLport placement copy-construct n 20-byte records from x, return the end of the run
// Flags: /Gr
// Leaf: ??$__uninitialized_fill_n@PAUPerEffectInfo@CTCDivineWrath@@IU12@@std@@YIPAUPerEffectInfo@CTCDivineWrath@@PAU12@IABU12@ABU__false_type@0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00792550, 86 bytes, __fastcall (first in ecx, n in edx, &x and the empty
//   __false_type tag reference on the stack), `ret 8`.
// Identity: its only caller is 0x00793432 in vector<CTCDivineWrath::PerEffectInfo>::_M_insert_overflow 0x00793370 (bound ?_M_insert_overflow@?$vector@UPerEffectInfo@CTCDivineWrath@@...; the landed push_back 0x007935D0 calls it).
//   Element = Ego_r.pdb CTCDivineWrath::PerEffectInfo (struct) {C3DVector Position +0; CIntelligentPointer<CThing> Effect +0xC}, the record of the landed __uninitialized_copy 0x007924F0 of the same vector.
//   The catalog label "Vector_CopyConstruct_CBaseIntelligentPointer" is descriptive / propagated.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, GetPItem 0x00A01B50 (on x), SetPItem 0x00A01B90;
//   CIntelligentPointer<CThing> vtable 0x01238C6C (RTTI .?AV?$CIntelligentPointer@VCThing@@@@).
// Shape: STLport 4.6 _uninitialized.h verbatim (`cur = first; for (; n > 0; --n, ++cur) _Construct(&*cur, x); return cur;`,
//   unsigned size_t -> `test edx,edx ; jbe`), placement-new null test, the element's implicit copy: the C3DVector (user copy, three dwords addressed off the pointer member) then the intelligent pointer at +0xC.
//   Register lever: the copy constructor of engine/CIntelligentPointer.h in its original chain (SetPointer(item.GetPointer())), which names
//   the item: retail's cur-in-ebx / x-in-edi assignment. The class table's deleting destructor is then 0x004A9710 (28 bytes) by itself;
//   the old local model with an inline empty destructor wrote a 36-byte one.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY                  // the copy constructor of the shared header, as in the home rows
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN   // of CIntelligentPointer<CThing> (0x004AA190, 0x004AA030)
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CTCDivineWrath {
public:
    struct PerEffectInfo {                                 // Ego_r.pdb (struct), 20 bytes
        C3DVector Position;                               // +0x00
        CIntelligentPointer<CThing> Effect;               // +0x0C
    };
};
namespace std {
template CTCDivineWrath::PerEffectInfo* __fastcall __uninitialized_fill_n<CTCDivineWrath::PerEffectInfo*, unsigned int, CTCDivineWrath::PerEffectInfo>(
    CTCDivineWrath::PerEffectInfo*, unsigned int, const CTCDivineWrath::PerEffectInfo&, const __false_type&);
}