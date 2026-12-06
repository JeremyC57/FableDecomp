// NHitLocationCodelets::HLCDragon(CThing& thing, const CHitParameters& hit_parameters) -- the dragon's hit-location codelet: counts the hit on
// its boss component, and on a melee strike queries its mode manager for mode 78
// Leaf: ?HLCDragon@NHitLocationCodelets@@YIXAAVCThing@@ABVCHitParameters@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F5E00, 164 bytes, __fastcall, plain `ret`. Speed TU (the NHitLocationCodelets bodies; landed
//   siblings HLCAutoKill 0x008F5CF0 / HLCTrapDeactivate 0x008F5D00).
// Name: Ego_r.pdb / FableWin.pdb ?HLCDragon@NHitLocationCodelets@@YIXAAVCThing@@ABVCHitParameters@@@Z.
// Callees: CThing::GetTC(TCI_BOSS = 173, &boss) and GetTC(TCI_ENTITY_MODE_MANAGER = 49, &manager) expanded (FABLE_RETAIL_CTHING_GETTC_EXPANDED:
//   the UsingComponents bit test, the key local, the out-of-line CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020, the end-or-greater
//   choice; the out pointer is left unset when the bit is clear, as retail reads the uninitialised local); CTCBoss GenericCounter +0x10
//   (FableWin.pdb ?GetGenericCounter@CTCBoss@@QBEJXZ / ?SetGenericCounter@CTCBoss@@QAEXJ@Z, inline: FABLE_RETAIL_CTCBOSS_GETGENERICCOUNTER);
//   ?IsMeleeStrike@CHitParameters@@QBE_NXZ 0x00868860; ?IsModeActive@CTCCreatureModeManager@@QBE_NK@Z 0x0073A8A0 (78; the result unused, as
//   retail: `push 4Eh ; call` then return in both GetTC branches).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBOSS_GETGENERICCOUNTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBoss.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CHitParameters.h"

namespace NHitLocationCodelets {
void __fastcall HLCDragon(CThing& thing, const CHitParameters& hit_parameters)
{
    CTCBoss* boss;
    thing.GetTC(TCI_BOSS, &boss);
    boss->SetGenericCounter(boss->GetGenericCounter() + 1);
    if (hit_parameters.IsMeleeStrike()) {
        CTCCreatureModeManager* manager;
        thing.GetTC(TCI_ENTITY_MODE_MANAGER, &manager);
        manager->IsModeActive(78);
    }
}
}