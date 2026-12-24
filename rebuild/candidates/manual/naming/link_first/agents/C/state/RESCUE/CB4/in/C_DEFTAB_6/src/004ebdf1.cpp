// std::_Construct(CCardPositionsDef*, const CCardPositionsDef&) -- placement copy of a card-positions def: the CParentDefClassBase copy, CCardPositionsDef's vtable, then the Offset vector copy
// Leaf: ??$_Construct@VCCardPositionsDef@@V1@@std@@YIXPAVCCardPositionsDef@@ABV1@@Z
// Retail: Fable.exe @ 0x004EBDF1, 37 bytes (an unaligned, densely packed TU: CCardPositionsDef::GetSizeofClass follows at 0x004EBE16);
//   __fastcall-shaped STLport helper (ecx = element slot, edx = source element).
// Callees: CParentDefClassBase copy ctor 0x0046EE98, vector<C2DVector> copy ctor 0x004EBE1A; CCardPositionsDef vtable 0x012439DC
//   (rtti-vtables.tsv: slot 20 GetSizeofClass 0x004EBE16, slot 19 Copy 0x004EBEBC). The catalog label pair<CCharString const,
//   CArray<unsigned long>> is propagated.
// Layout: CParentDefClassBase is 0x3C bytes in retail (the landed CCardPositionsDef ctor 0x004F9D15 puts the first own member at
//   +0x3C); Ego_r.pdb CCardPositionsDef: vector<C2DVector> Offset after the base. engine/CParentDefClassBase.h flattens the vptr
//   into a packed 0x3D-byte body, so the polymorphic base is modelled locally.
// Shape: the implicit copy constructor -- base copy (ecx = slot, push source), vtable store, member copy at +0x3C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CCARDPOSITIONSDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
namespace std {
template <> vector<C2DVector>::~vector();                    // 0x00440D60: called, so that the deleting destructor is the one of 0x004EBE96
}
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

namespace std {
template void __fastcall _Construct<CCardPositionsDef, CCardPositionsDef>(CCardPositionsDef* __p, const CCardPositionsDef& __val);
}
