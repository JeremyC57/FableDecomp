// CTCCreatureGenerator::UpdateCreatureTrigger(long frame) -- self-triggering: (re)arms the activation frame while waiting for the last batch to die, gives up when no triggers are left, then walks the triggerer creatures; a creature that enters the self-trigger radius (2D) fires a generation if the reset interval has passed since the last activation, and an external trigger fires on the interval alone; firing stamps the activation frame, spends one trigger, creates the creatures and latches ExternalTrigger to UndeadTriggered
// Leaf: ?UpdateCreatureTrigger@CTCCreatureGenerator@@IAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074BAA0, 384 bytes (`ret 4`).
// Callees: CIntelligentPointer<CThingCreatureBase>::GetPItem() @ 0x00A01B50, CThing::GetPos() @ 0x004C73D0,
// CMainGameComponent::ConvertWFToSeconds(float) @ 0x00415FD3 (float / frames-per-second), _ftol @ 0x00BFEA70,
// CTCCreatureGenerator::CreateCreatures(CThingCreatureBase*) @ 0x0074B2B0.
// Agent BEH33 (2026-12-07): ported onto the shared headers. The row-local CTCCreatureGenerator / CThingCreatureBase / CListNode / C2DVector
//   models are gone for engine/CTCCreatureGenerator.h's retail branch (FABLE_RETAIL_CTCCREATUREGENERATOR with _UNDEAD (the typed
//   std::list CreatedCreatures +0x18), _TRIGGERERS (the typed vector CreatureTriggerers +0x1c) and FABLE_RETAIL_GENERATOR_FRAME_PASS29 (the
//   protected UpdateCreatureTrigger(long) declaration, Ego_r + FableWin IAEXJ@Z), the FrameUpdate 0x0074C130 set) and
//   engine/CThingCreatureBase.h; members by their Ego_r names (GenParams.SelfTriggerRadius +0x2c, GenParams.SelfTriggerResetInterval +0x34).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_UNDEAD
#define FABLE_RETAIL_CTCCREATUREGENERATOR_TRIGGERERS
#define FABLE_RETAIL_GENERATOR_FRAME_PASS29
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CArray.h"
#include "engine/CDefIndex.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureGenerator.h"

void CTCCreatureGenerator::UpdateCreatureTrigger(long frame)
{
    if (WaitForAllCreaturesDead && !UndeadTriggered && !CreatedCreatures.empty())
        ActivationFrame = frame;
    if (!UndeadTriggered) {
        if (WaitForAllCreaturesDead && !CreatedCreatures.empty())
            return;
        if (NumTriggersLeft == 0)
            return;
    }
    for (std::vector<CIntelligentPointer<CThingCreatureBase> >::iterator it = CreatureTriggerers.begin(); it != CreatureTriggerers.end(); ++it) {
        CThingCreatureBase* creature = it->Get();
        bool spaceTrigger = true;
        bool timeTrigger = true;
        C3DVector creaturePos(creature->GetPos());
        C3DVector myPos(GetParentThing().GetPos());
        if ((long)CMainGameComponent::ConvertWFToSeconds((float)(frame - ActivationFrame)) < GenParams.SelfTriggerResetInterval)
            timeTrigger = false;
        if (!UndeadTriggered) {
            float dx = myPos.X - creaturePos.X;
            float dy = myPos.Y - creaturePos.Y;
            float r = GenParams.SelfTriggerRadius;
            if (dx * dx + dy * dy < r * r) {
                if (LastSpaceTest)
                    spaceTrigger = false;
                ActivationFrame = frame;
                LastSpaceTest = true;
            } else {
                LastSpaceTest = false;
                spaceTrigger = false;
            }
        }
        if ((spaceTrigger && timeTrigger && Active) || (ExternalTrigger && timeTrigger)) {
            ActivationFrame = frame;
            if (NumTriggersLeft > 0)
                NumTriggersLeft--;
            CreateCreatures(creature);
            ExternalTrigger = UndeadTriggered;
            return;
        }
    }
}
