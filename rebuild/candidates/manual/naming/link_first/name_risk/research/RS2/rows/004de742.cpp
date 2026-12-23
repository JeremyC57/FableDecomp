#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s",on)
// CTCCreatureItemLevitationHero::CTCCreatureItemLevitationHero(CThing&) -- base CTCCreatureItemLevitationBase(argument) then this class's vtable
// Leaf: ??0CTCCreatureItemLevitationHero@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCCreatureItemLevitationBase(CThing&) (0x004DE6B6, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DE742, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase ; mov dword ptr [esi],offset CTCCreatureItemLevitationHero::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004DE6B6; the compiler then stores this class's vtable (0x0124167C, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;

struct CTCCreatureItemLevitationBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    enum ELevitationLeaves;
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual CTCCreatureItemLevitationBase::ELevitationLeaves GetLeafType() const = 0;
    virtual void DropItems();
protected:
    virtual long GetMaxNumItems() const = 0;
    virtual void LeafUpdate();
public:
    CTCCreatureItemLevitationBase(CThing& argument);            // 0x004DE6B6
};

struct CTCCreatureItemLevitationHero : CTCCreatureItemLevitationBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual CTCCreatureItemLevitationBase::ELevitationLeaves GetLeafType() const;
protected:
    virtual long GetMaxNumItems() const;
    virtual void LeafUpdate();
    virtual void DropItems();
public:
    CTCCreatureItemLevitationHero(CThing& argument);
};

CTCCreatureItemLevitationHero::CTCCreatureItemLevitationHero(CThing& argument)
    : CTCCreatureItemLevitationBase(argument)
{
}