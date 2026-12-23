#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s",on)
// CTCPlot::CTCPlot(CThing&) -- base CTCDiceGame(argument) then this class's vtable
// Leaf: ??0CTCPlot@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDiceGame(CThing&) (0x004DB3DB, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB433, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCDiceGame::CTCDiceGame ; mov dword ptr [esi],offset CTCPlot::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004DB3DB; the compiler then stores this class's vtable (0x012409B4, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;

class CTCDiceGame : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
 public:
    CTCDiceGame(CThing& argument);            // 0x004DB3DB
};

class CTCPlot : public CTCDiceGame {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
 public:
    CTCPlot(CThing& argument);
};

CTCPlot::CTCPlot(CThing& argument)
    : CTCDiceGame(argument)
{
}