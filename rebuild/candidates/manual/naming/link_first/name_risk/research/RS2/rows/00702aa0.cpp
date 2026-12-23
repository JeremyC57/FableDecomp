// CTCDayOrNightOnlySupport::CTCDayOrNightOnlySupport(CThing& thing) -- CTCBase(thing), then this class's vtable and a null DayNightOrBoth
// Leaf: ??0CTCDayOrNightOnlySupport@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702AA0, 32 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x01264D3C (RTTI .?AVCTCDayOrNightOnlySupport@@ : CTCBase); FableWin.pdb ??0CTCDayOrNightOnlySupport@@QAE@AAVCThing@@@Z; only caller CTCDayOrNightOnlySupport::Alloc 0x004D4927 (landed); Ego_r.pdb DayNightOrBoth (EDayNightOrBoth) at +0x0C.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800.
// Shape (family K017, representative 0x00702AA0): the base call, the vtable store, then the one zero store at 0x0C
//   (an init-list zero or an embedded CDefPointer's inline default ctor) -- agent952 H073's TC ctor shape in a speed TU.
//   CTCBase is modelled locally as the landed G056/H073 rows do (engine/CTCBase.h has no constructor).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;
class CTCDayOrNightOnlySupport : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();

public:
    CTCDayOrNightOnlySupport(CThing& thing);
public:
    long DayNightOrBoth;                                 // +0x0C EDayNightOrBoth
};
CTCDayOrNightOnlySupport::CTCDayOrNightOnlySupport(CThing& thing)
    : CTCBase(thing), DayNightOrBoth(0)
{
}