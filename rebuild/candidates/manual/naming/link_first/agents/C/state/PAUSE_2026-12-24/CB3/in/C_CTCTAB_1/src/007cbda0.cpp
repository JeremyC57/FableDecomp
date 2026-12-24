// CTCGold::CTCGold(CThing& thing) -- CTCBase(thing), then this class's vtable and a null Gold
// Leaf: ??0CTCGold@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CBDA0, 32 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x0126ED04 (RTTI .?AVCTCGold@@ : CTCBase); FableWin.pdb ??0CTCGold@@QAE@AAVCThing@@@Z; only caller CTCGold::Alloc 0x004D580D (landed); Ego_r.pdb Gold (long) at +0x0C.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800.
// Shape (family K017, representative 0x00702AA0): the base call, the vtable store, then the one zero store at 0x0C
//   (an init-list zero or an embedded CDefPointer's inline default ctor) -- agent952 H073's TC ctor shape in a speed TU.
//   CTCBase is modelled locally as the landed G056/H073 rows do (engine/CTCBase.h has no constructor).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;
class CTCGold : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;

public:
    CTCGold(CThing& thing);
public:
    long Gold;                                           // +0x0C
};
CTCGold::CTCGold(CThing& thing)
    : CTCBase(thing), Gold(0)
{
}