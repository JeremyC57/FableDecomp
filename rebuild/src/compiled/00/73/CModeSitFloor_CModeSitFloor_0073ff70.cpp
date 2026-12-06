// NCreatureMode::CModeSitFloor::CModeSitFloor(CThing& thing) -- the out-of-line CModeSitBase base constructor with the owner, this mode's vtable, then the
//   CAnimFilterOfGroup member Filter (+0x2C) built from "SIT_FLOOR" through an implicit CCharString temporary
// Leaf: ??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073FF70, thiscall, `ret 4`: CModeSitBase::CModeSitBase 0x008D7CA0, the vtable 0x01267BBC, the filter (string
//   0x01267BEC; CCharString 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 / ~ 0x0099EAE0, CCRC::Calc 0x004014A0).
// Identity: Ego_r.pdb + FableWin.pdb ??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@@Z (user-declared public, CThing&; the (CThing&, const CCharString&) overload is
//   0x008AC3C0); the vtable is RTTI .?AVCModeSitFloor@NCreatureMode@@ (direct base NCreatureMode::CModeSitBase@0); its caller is NCreatureMode::CModeSitFloor::Alloc
//   0x00742770.
// Respell (agent BEH2, modeunits2 run): was ??0CModeSitFloor@@QAE@PAVCThing@@@Z (global namespace, CThing*) on row-local models; now on the shared
//   engine/CTCCreatureModeManager.h (NO_CONTAINERS) and engine/CAnimFilterOfGroup.h (inline ctor).
// CModeSitBase: no engine header models it; declared here as the landed CModeSitChair::Alloc row 0x00742750 declares it (its PDB ctor
//   ??0CModeSitBase@NCreatureMode@@QAE@AAVCThing@@@Z = the Leaf of the landed row 0x008D7CA0; Ego_r.pdb sizeof 0x2C, members opaque), plus its out-of-line
//   virtual destructor ??1CModeSitBase@NCreatureMode@@UAE@XZ (= the Leaf of the landed row 0x008D71D0), so this TU emits no copy of it.
// Members: Ego_r.pdb CModeSitFloor (sizeof 0x38) Filter +0x2C. Virtuals declared as the landed sibling rows spell them: GetType 0x0073FFF0, GetAnimFilter 0x00740000.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeSitBase : public CTCCreatureModeManager::CModeBase {
public:
    CModeSitBase(CThing& thing);                                         // 0x008D7CA0
    virtual ~CModeSitBase();                                             // 0x008D71D0 (Ego_r.pdb + FableWin.pdb, landed row's Leaf)
private:
    unsigned char Members[0x2c - sizeof(CTCCreatureModeManager::CModeBase)];   // sizeof(CModeSitBase) = 0x2c
};
class CModeSitFloor : public CModeSitBase {
public:
    CModeSitFloor(CThing& thing);
    virtual unsigned long GetType() const;                               // 0x0073FFF0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x00740000
private:
    CAnimFilterOfGroup Filter;                                           // +0x2c
};
CModeSitFloor::CModeSitFloor(CThing& thing)
    : CModeSitBase(thing), Filter("SIT_FLOOR")
{
}
}
