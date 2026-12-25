// NCreatureMode::CModeSitChairStudious::CModeSitChairStudious(CThing& thing) -- construct the NCreatureMode::CModeSitBase base, install this mode's vtable, then build Filter from the animation groups "SIT_CHAIR", "SIT_CHAIR_NORMAL", "SIT_CHAIR_STUDIOUS"
// Leaf: ??0CModeSitChairStudious@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00910830, 129 bytes, thiscall, returns this, `ret 4`.
// Identity (proven): it stores vtable 0x0128F590 (RTTI .?AVCModeSitChairStudious@NCreatureMode@@, base NCreatureMode::CModeSitBase) after the base constructor 0x008D7CA0 (Ego_r.pdb ??0CModeSitBase@NCreatureMode@@QAE@AAVCThing@@@Z), then constructs NCreatureMode::CModeSitChairStudious::Filter (Ego_r.pdb CAnimFilterOf3Groups at +0x2C) from "SIT_CHAIR", "SIT_CHAIR_NORMAL", "SIT_CHAIR_STUDIOUS"; Ego_r.pdb ??0CModeSitChairStudious@NCreatureMode@@QAE@AAVCThing@@@Z; caller CAIStateGroup_MinionSitAtSchool::AllocChairSittingMode 0x0090F7D0.
// Callees: NCreatureMode::CModeSitBase::CModeSitBase 0x008D7CA0, CCharString::CCharString(const char*, long) 0x0099EBF0 (three times, length -1),
//   CAnimFilterOf3Groups::CAnimFilterOf3Groups(const CCharString&, const CCharString&, const CCharString&) 0x0073E0D0,
//   CCharString::~CCharString 0x0099EAE0 (three times).
// Shape (family L055): base ctor, vptr store, the member initialiser's three implicit const char* -> CCharString conversions built right to left
//   (two in the frame, the third in the dead `thing` slot) and destroyed in reverse after the filter constructor.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeSitFloor.h (CModeSitBase) and engine/CAnimFilterOf3Groups.h in place of the local copies; the class table 0x0128f590 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_FRAMEUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ANIMUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ONACTIVATE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeSitFloor.h"
#include "engine/CAnimFilterOf3Groups.h"
namespace NCreatureMode {
class CModeSitChairStudious : public CModeSitBase {
public:
    CModeSitChairStudious(CThing& thing);                                // 0x00910830
    virtual unsigned long GetType() const;                               // slot 1, 0x009108C0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x009108D0
private:
    CAnimFilterOf3Groups Filter;                                         // +0x2c
};
CModeSitChairStudious::CModeSitChairStudious(CThing& thing)
    : CModeSitBase(thing), Filter("SIT_CHAIR", "SIT_CHAIR_NORMAL", "SIT_CHAIR_STUDIOUS")
{
}
}
