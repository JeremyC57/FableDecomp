#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESFLASH_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESFLASH_H
// Original complete owner: both PDBs, CModeStandBase inheritance and native fields.
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
namespace NCreatureMode {
class CModeJackOfBladesFlash:public CModeStandBase {
public:
 static unsigned long FABLE_FASTCALL StatGetType();
 virtual unsigned long GetType()const;
 virtual void OnActivate();
#ifdef FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT
 // Add-only opt-in (agent BEH65, run uJF: the class unit 0x008D7E60 / 0x008D7320 / 0x008C3260 / 0x008C0C00 and the Alloc 0x0073A2E0).
 // Public members in the PDB spellings: Alloc ?Alloc@CModeJackOfBladesFlash@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
 // (Ego_r 0x00750F90 + FableWin 0x024BAF90); ctor ??0..@QAE@AAVCThing@@@Z (Ego_r 0x008191C0 + FableWin 0x02849430); no destructor is declared:
 // retail's 0x008E3720 (called by the slot-0 ??_G 0x008E3700) is the implicit one (member dtors from +0x90 down, then ~CModeStandBase; the ctor object's implicit
 // ??1 COMDAT matches it instruction for instruction; Ego_r has no ??1, only debug FableWin); GetAnimFilter UBE (Ego_r 0x00756A10 + FableWin
 // 0x02849640; slot 4, 0x008E36F0); OnDeactivate UAE (Ego_r 0x0081EE60 + FableWin 0x0284B550; slot 6, 0x008DF310); SetTarget
 // ?SetTarget@..@QAEXAAVCThingCreatureBase@@@Z (Ego_r 0x00818690 + FableWin 0x02849750; 0x008D7320). Declarations only: no layout change.
 static CTCCreatureModeManager::CModeBase* FABLE_FASTCALL Alloc(CThing& thing);
 CModeJackOfBladesFlash(CThing& thing);
 virtual const CAnimFilterBase& GetAnimFilter()const;
 virtual void OnDeactivate();
 void SetTarget(CThingCreatureBase& target);
#endif
#ifdef FABLE_RETAIL_JACK_FLASH_FRAME_PASS29
 virtual void FrameUpdate();
private:
 void Flash();
 void ExtinguishFlames();
#endif

private:
 long Timer,BurnCounter;
 CAnimFilterOfGroup Filter;
 CThingCreatureBase* PCreature;
 CIntelligentPointer<CThingCreatureBase> PTarget;
 CIntelligentPointer<CThing> PEmitter;
 CIntelligentPointer<CThing> PSpotLight;
};
}
FABLE_STATIC_ASSERT_AT(31, sizeof(NCreatureMode::CModeJackOfBladesFlash)==0x98);
#endif
