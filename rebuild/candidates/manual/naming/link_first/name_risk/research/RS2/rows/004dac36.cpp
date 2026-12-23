#define FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCActionUseBase.h"
class CCharString; class CThing;
#pragma optimize("s",on)
// CTCActionUseKickChicken::CTCActionUseKickChicken(CThing&) -- base CTCActionUseBase(argument) then this class's vtable
// Leaf: ??0CTCActionUseKickChicken@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCActionUseBase(CThing&) (0x004DA939, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DAC36, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCActionUseBase::CTCActionUseBase ; mov dword ptr [esi],offset CTCActionUseKickChicken::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004DA939; the compiler then stores this class's vtable (0x0123F80C, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;


struct CTCActionUseKickChicken : CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual bool IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const;

    CTCActionUseKickChicken(CThing& argument);
};

CTCActionUseKickChicken::CTCActionUseKickChicken(CThing& argument)
    : CTCActionUseBase(argument)
{
}