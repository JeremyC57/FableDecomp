#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CCharString; class CRightHandedSet; class CThing; enum ETCInterfaceType;
#pragma optimize("s",on)
// CTCSingleUserActionPoints::CTCSingleUserActionPoints(CThing&) -- base CTCUserActionPointBase(argument) then this class's vtable
// Leaf: ??0CTCSingleUserActionPoints@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCUserActionPointBase(CThing&) (0x007FEC60, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E0350, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCUserActionPointBase::CTCUserActionPointBase ; mov dword ptr [esi],offset CTCSingleUserActionPoints::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x007FEC60; the compiler then stores this class's vtable (0x01241EAC, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;

struct CTCUserActionPointBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsActionPointIndexBlocked(CThing &, C3DVector &, CRightHandedSet &, long) const = 0;

    CTCUserActionPointBase(CThing& argument);            // 0x007FEC60
};

class CTCSingleUserActionPoints : public CTCUserActionPointBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual bool IsActionPointIndexBlocked(CThing &, C3DVector &, CRightHandedSet &, long) const;
 public:
    CTCSingleUserActionPoints(CThing& argument);
};

CTCSingleUserActionPoints::CTCSingleUserActionPoints(CThing& argument)
    : CTCUserActionPointBase(argument)
{
}