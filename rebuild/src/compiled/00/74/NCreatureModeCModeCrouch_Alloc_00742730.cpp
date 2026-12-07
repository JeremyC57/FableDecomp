// NCreatureMode::CModeCrouch::Alloc(CThing& thing) -- the creature-mode factory: a new CModeCrouch(thing) (operator new(0x34) 0x00BFEA1A,
//   null-checked, the out-of-line constructor 0x0073FDB0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeCrouch@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742730, 31 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeCrouch@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound, landed callers). Ctor ??0CModeCrouch@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; the landed row's self
//   after run rM3). Model: the landed CModeSad::Alloc 0x00742530 form (class declared here on the shared base header, sizeof 0x34 =
//   the operator new size; no header models CModeCrouch).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeCrouch : public CTCCreatureModeManager::CModeBase {
public:
    CModeCrouch(CThing& thing);    // 0x0073FDB0
    virtual unsigned long GetType() const;                 // Ego_r + FableWin ?GetType@..@NCreatureMode@@UBEKXZ
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x34 - sizeof(CTCCreatureModeManager::CModeBase)];   // sizeof(CModeCrouch) = 0x34
};
CTCCreatureModeManager::CModeBase* __fastcall CModeCrouch::Alloc(CThing& thing)
{
    return new CModeCrouch(thing);
}
}