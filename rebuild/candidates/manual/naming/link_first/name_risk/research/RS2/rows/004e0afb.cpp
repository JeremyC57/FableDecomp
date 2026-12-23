#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s",on)
// CTCGatherPointBuilding::CTCGatherPointBuilding(CThing&) -- base CTCGatherPointBase(argument) then this class's vtable
// Leaf: ??0CTCGatherPointBuilding@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCGatherPointBase(CThing&) (0x004E0AAB, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E0AFB, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCGatherPointBase::CTCGatherPointBase ; mov dword ptr [esi],offset CTCGatherPointBuilding::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004E0AAB; the compiler then stores this class's vtable (0x01242264, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;

struct CTCGatherPointBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsPointInside(const C3DVector &) const = 0;
protected:
    virtual void Init();
    virtual void OnSerialiseLeaf(CPersistContext &);
public:
    CTCGatherPointBase(CThing& argument);            // 0x004E0AAB
};

struct CTCGatherPointBuilding : CTCGatherPointBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void Init();
    virtual bool IsPointInside(const C3DVector &) const;
public:
    CTCGatherPointBuilding(CThing& argument);
};

CTCGatherPointBuilding::CTCGatherPointBuilding(CThing& argument)
    : CTCGatherPointBase(argument)
{
}