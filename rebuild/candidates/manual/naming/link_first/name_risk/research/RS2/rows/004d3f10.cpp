#define FABLE_ONHIT_TEST_ACCESS
#define FABLE_RETAIL_CTCDRIVERBASE_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
#pragma optimize("s",on)
// CTCDNone::CTCDNone(CThing&) -- base CTCDriverBase(argument) then this class's vtable
// Leaf: ??0CTCDNone@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D3F10, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCDriverBase::CTCDriverBase ; mov dword ptr [esi],offset CTCDNone::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x00771200; the compiler then stores this class's vtable (0x0123B504, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;


class CTCDNone : public CTCDriverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
 public:
    CTCDNone(CThing& argument);
};

CTCDNone::CTCDNone(CThing& argument)
    : CTCDriverBase(argument)
{
}