#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCActionUseBase.h"
class CCharString; class CThing; enum ETCInterfaceType;
#pragma optimize("s",on)
// CTCCarriedActionUseFishingRod::CTCCarriedActionUseFishingRod(CThing&) -- base CTCCarriedActionUseBase(argument) then this class's vtable
// Leaf: ??0CTCCarriedActionUseFishingRod@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCCarriedActionUseBase(CThing&) (0x004DAC61, as FableWin.pdb spells it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB265, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCCarriedActionUseBase::CTCCarriedActionUseBase ; mov dword ptr [esi],offset CTCCarriedActionUseFishingRod::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004DAC61; the compiler then stores this class's vtable (0x01240634, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.

class CThing;
class CTCCarriedActionUseBase : public CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnActionUseInHand(CThing &);
 public:
    CTCCarriedActionUseBase(CThing& argument);            // 0x004DAC61
};

struct CTCCarriedActionUseFishingRod : CTCCarriedActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual void OnActionUseInHand(CThing &);

    CTCCarriedActionUseFishingRod(CThing& argument);
};

CTCCarriedActionUseFishingRod::CTCCarriedActionUseFishingRod(CThing& argument)
    : CTCCarriedActionUseBase(argument)
{
}