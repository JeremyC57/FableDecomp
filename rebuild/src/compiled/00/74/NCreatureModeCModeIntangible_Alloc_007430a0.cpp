// NCreatureMode::CModeIntangible::Alloc(CThing& thing) -- the creature-mode factory: a new CModeIntangible(thing, 0) (operator new(0x44) 0x00BFEA1A,
//   null-checked, the out-of-line constructor 0x00741DB0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeIntangible@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007430A0, 33 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeIntangible@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound, landed callers). Ctor ??0CModeIntangible@NCreatureMode@@QAE@AAVCThing@@PAVCCreatureActionBase@@@Z (Ego_r + FableWin; the landed row's self
//   after run rM3). Model: the landed CModeSad::Alloc 0x00742530 form (class declared here on the shared base header, sizeof 0x44 =
//   the operator new size; no header models CModeIntangible).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEDRAGONBASE_MODEBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeDragonBase.h"
class CCreatureActionBase;
namespace NCreatureMode {
class CModeIntangible : public CModeDragonBase {
public:
    CModeIntangible(CThing& thing, CCreatureActionBase* action_on_deactivate);    // 0x00741DB0
    virtual unsigned long GetType() const;                 // Ego_r + FableWin ?GetType@..@NCreatureMode@@UBEKXZ
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x44 - sizeof(CModeDragonBase)];   // sizeof(CModeIntangible) = 0x44
};
CTCCreatureModeManager::CModeBase* __fastcall CModeIntangible::Alloc(CThing& thing)
{
    return new CModeIntangible(thing, 0);
}
}