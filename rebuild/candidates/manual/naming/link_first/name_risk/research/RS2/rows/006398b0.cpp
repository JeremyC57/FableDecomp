// CTCRegionDisplay::CTCRegionDisplay(CThing& thing) -- CTCBase(thing), own vtable, two empty area-name strings, counters/alpha/time zeroed, time-out and update-while-paused on, info display off, then join the global update list
// Leaf: ??0CTCRegionDisplay
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCRegionDisplay@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCRegionDisplay@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006398B0, length 72 bytes.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, CWideString::CWideString() @ 0x0099AED0 (twice), CTCBase::AddToGlobalTCs()
// @ 0x00686ED0. Vtable 0x0125A0EC = CTCRegionDisplay (rtti-vtables.tsv).
// Layout = Ego_r.pdb CTCRegionDisplay (0x28): CurrentAreaName +0x0c, CurrentAreaNameExtra +0x10 (CWideString, one pointer each),
// FrameNameChanged +0x14, CurrentAlpha +0x18, LastAlpha +0x1c, DisplayTime +0x20, TimeOut +0x24, InfoDisplay +0x25,
// UpdateWhilePaused +0x26.
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;


class CWideString { public:
    void* m_pData;
    CWideString();                                          // 0x0099AED0
};

class CTCRegionDisplay : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCRegionDisplay();
    virtual void GlobalUpdate(bool);
    virtual bool HasFrameUpdate() const;
 public:                   // vtable 0x0125A0EC
    CWideString CurrentAreaName;                            // +0x0c
    CWideString CurrentAreaNameExtra;                       // +0x10
    long        FrameNameChanged;                           // +0x14
    long        CurrentAlpha;                               // +0x18
    long        LastAlpha;                                  // +0x1c
    float       DisplayTime;                                // +0x20
    bool        TimeOut;                                    // +0x24
    bool        InfoDisplay;                                // +0x25
    bool        UpdateWhilePaused;                          // +0x26
    CTCRegionDisplay(CThing& thing);
};

CTCRegionDisplay::CTCRegionDisplay(CThing& thing)
    : CTCBase(thing)
    , FrameNameChanged(0)
    , CurrentAlpha(0)
    , LastAlpha(0)
    , DisplayTime(0)
    , TimeOut(true)
    , InfoDisplay(false)
    , UpdateWhilePaused(true)
{
    AddToGlobalTCs();
}