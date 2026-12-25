// std::_Construct(CCardPositionsDef*, const CCardPositionsDef&) -- placement copy of a card-positions def: the CParentDefClassBase copy, CCardPositionsDef's vtable, then the Offset vector copy
// Leaf: ??$_Construct@VCCardPositionsDef@@V1@@std@@YIXPAVCCardPositionsDef@@ABV1@@Z
// Retail: Fable.exe @ 0x004EBDF1, 37 bytes (an unaligned, densely packed TU: CCardPositionsDef::GetSizeofClass follows at 0x004EBE16);
//   __fastcall-shaped STLport helper (ecx = element slot, edx = source element).
// Callees: CParentDefClassBase copy ctor 0x0046EE98, vector<C2DVector> copy ctor 0x004EBE1A; CCardPositionsDef vtable 0x012439DC
//   (rtti-vtables.tsv: slot 20 GetSizeofClass 0x004EBE16, slot 19 Copy 0x004EBEBC). The catalog label pair<CCharString const,
//   CArray<unsigned long>> is propagated.
// Layout: CParentDefClassBase is 0x3C bytes in retail (the landed CCardPositionsDef ctor 0x004F9D15 puts the first own member at
//   +0x3C); Ego_r.pdb CCardPositionsDef: vector<C2DVector> Offset after the base. The class is local: engine/CCardPositionsDef.h declares the
//   destructor, and then the deleting destructor this file emits for the class table is not the one of retail (0x004EBE96, both destructors inline).
// Shape: the implicit copy constructor -- base copy (ecx = slot, push source), vtable store, member copy at +0x3C.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"         // vector<C2DVector> copy constructor 0x004EBE1A
#pragma pack(push, 1)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"      // copy constructor 0x0046EE98
#pragma pack(pop)
class C2DVector { public: float X, Y; };
class CCardPositionsDef : public CParentDefClassBase { public: // class table 0x012439DC
    virtual void Transfer(CPersistContext& context);           // ?Transfer@CCardPositionsDef@@UAEXAAVCPersistContext@@@Z
    virtual void Copy(const CDefClassBase* other);             // ?Copy@CCardPositionsDef@@UAEXPBVCDefClassBase@@@Z
    virtual unsigned long GetSizeofClass();                    // ?GetSizeofClass@CCardPositionsDef@@UAEKXZ
    FABLE_FORCEINLINE CCardPositionsDef(const CCardPositionsDef& other) : CParentDefClassBase(other), Offset(other.Offset) { }
    std::vector<C2DVector> Offset;                             // +0x3C
};
// STLport _Construct: placement-copy one element (null-checked placement new, then the implicit copy constructor)
template void __fastcall std::_Construct<CCardPositionsDef, CCardPositionsDef>(CCardPositionsDef* p, const CCardPositionsDef& v);
