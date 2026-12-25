// NCreatureMode::CModeStandFront::CModeStandFront(CThing& thing) -- construct the CModeStandBase base, install this mode's vtable, then build Filter from the animation groups "STAND_FRONT", "NOT_CARRYING", "STAND"
// Leaf: ??0CModeStandFront@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073e320, 129 bytes, thiscall, returns this, `ret 4`.
// Identity (proven): it stores vtable 0x012674AC (RTTI .?AVCModeStandFront@NCreatureMode@@, base CModeStandBase) after the base constructor 0x00861E00 (Ego_r.pdb ??0CModeStandBase@@QAE@AAVCThing@@@Z), then constructs NCreatureMode::CModeStandFront::Filter (Ego_r.pdb CAnimFilterOf3Groups at +0x68) from "STAND_FRONT", "NOT_CARRYING", "STAND"; Ego_r.pdb ??0CModeStandFront@NCreatureMode@@QAE@AAVCThing@@@Z; caller NCreatureMode::CModeStandFront::Alloc 0x0073EBC0.
// Callees: CModeStandBase::CModeStandBase 0x00861E00, CCharString::CCharString(const char*, long) 0x0099EBF0 (three times, length -1),
//   CAnimFilterOf3Groups::CAnimFilterOf3Groups(const CCharString&, const CCharString&, const CCharString&) 0x0073E0D0,
//   CCharString::~CCharString 0x0099EAE0 (three times).
// Shape (family L055): base ctor, vptr store, the member initialiser's three implicit const char* -> CCharString conversions built right to left
//   (two in the frame, the third in the dead `thing` slot) and destroyed in reverse after the filter constructor.
// Class (account C, 2026-12-24): the shared engine/CModeStandBase.h and engine/CAnimFilterOf3Groups.h in place of the local copies; the class table 0x012674ac has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOf3Groups.h"
namespace NCreatureMode {
class CModeStandFront : public CModeStandBase {
public:
    CModeStandFront(CThing& thing);                                      // 0x0073E320
    virtual unsigned long GetType() const;                               // slot 1, 0x0073E3B0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x0073E3C0
    virtual bool IsIdleMode() const;                                     // slot 8, 0x0073E3D0
private:
    CAnimFilterOf3Groups Filter;                                         // +0x68
};
CModeStandFront::CModeStandFront(CThing& thing)
    : CModeStandBase(thing), Filter("STAND_FRONT", "NOT_CARRYING", "STAND")
{
}
}
