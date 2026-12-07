// NCreatureMode::CModeJackOfBladesFloat::Alloc(CThing& thing) -- the creature-mode factory: a new CModeJackOfBladesFloat(thing) (operator new(0x84) 0x00BFEA1A,
//   null-checked, the out-of-line constructor 0x00740340), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeJackOfBladesFloat@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742850, 34 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeJackOfBladesFloat@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound, landed callers). Ctor ??0CModeJackOfBladesFloat@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; the landed row's self
//   after run rM3). Model: the landed CModeSad::Alloc 0x00742530 form (class declared here on the shared base header, sizeof 0x84 =
//   the operator new size; no header models CModeJackOfBladesFloat).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeJackOfBladesFloat : public CModeStandBase {
public:
    CModeJackOfBladesFloat(CThing& thing);    // 0x00740340
    virtual unsigned long GetType() const;                 // Ego_r + FableWin ?GetType@..@NCreatureMode@@UBEKXZ
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x84 - sizeof(CModeStandBase)];   // sizeof(CModeJackOfBladesFloat) = 0x84
};
CTCCreatureModeManager::CModeBase* __fastcall CModeJackOfBladesFloat::Alloc(CThing& thing)
{
    return new CModeJackOfBladesFloat(thing);
}
}