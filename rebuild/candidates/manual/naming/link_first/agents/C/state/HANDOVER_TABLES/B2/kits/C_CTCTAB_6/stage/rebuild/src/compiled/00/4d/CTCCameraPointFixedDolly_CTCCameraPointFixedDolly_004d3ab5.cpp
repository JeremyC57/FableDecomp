// CTCCameraPointFixedDolly::CTCCameraPointFixedDolly(CThing&) -- base CTCCameraPointShapeActivationBase(argument) then this class's vtable
// Leaf: ??0CTCCameraPointFixedDolly@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCCameraPointShapeActivationBase(CThing&) (0x004D3A03, as FableWin.pdb spells it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D3AB5, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCCameraPointShapeActivationBase::CTCCameraPointShapeActivationBase ; mov dword ptr [esi],offset CTCCameraPointFixedDolly::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004D3A03; the compiler then stores this class's vtable (0x0123B03C, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCAMERAPOINT
#include "engine/CTCCameraPointGeneralCase.h"   // the base class with every virtual function
class CCharString;
class CTCCameraPointFixedDolly : public CTCCameraPointShapeActivationBase {   // virtual functions: FableWin.pdb class record; members: Ego_r.pdb
public:
    CTCCameraPointFixedDolly(CThing& thing);
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
};

CTCCameraPointFixedDolly::CTCCameraPointFixedDolly(CThing& argument)
    : CTCCameraPointShapeActivationBase(argument)
{
}