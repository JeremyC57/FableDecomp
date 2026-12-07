// NCreatureMode::CModeScorpionKingTailPlunge::Alloc(CThing& thing) -- the creature-mode factory: a new CModeScorpionKingTailPlunge(thing) (operator new(0xBC)
//   0x00BFEA1A, null-checked, the out-of-line constructor 0x008D81F0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeScorpionKingTailPlunge@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073A250, 34 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeScorpionKingTailPlunge@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound). Ctor
//   ??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; the landed row's self after run rM4, already bound by 0x008C48A0).
//   GetType: ?GetType@CModeScorpionKingTailPlunge@NCreatureMode@@UBEKXZ (Ego_r + FableWin). Model: the landed CModeSad::Alloc 0x00742530 / landing beh57 nM3
//   form (class declared here on the shared base header, sizeof 0xBC = the operator new size; no header models CModeScorpionKingTailPlunge).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeScorpionKingTailPlunge : public CModeStandBase {
public:
    CModeScorpionKingTailPlunge(CThing& thing);    // 0x008D81F0
    virtual unsigned long GetType() const;         // Ego_r + FableWin ?GetType@..@NCreatureMode@@UBEKXZ
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0xbc - sizeof(CModeStandBase)];   // sizeof(CModeScorpionKingTailPlunge) = 0xBC
};
CTCCreatureModeManager::CModeBase* __fastcall CModeScorpionKingTailPlunge::Alloc(CThing& thing)
{
    return new CModeScorpionKingTailPlunge(thing);
}
}