// NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long animation, const CCharString& event) const -- the time of an animation event in seconds: the event's part of the duration (from the embedded events when they are enabled and the animation carries the event, else from the manager's own event table) times the animation's duration
// Leaf: ?GetEventTimeInSeconds@CManager@NAnimationEvents@@QBEMKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9790, length 141 bytes.
// Name: Ego_r.pdb 0x0071EE50 + FableWin.pdb; the callers 0x006946C0, 0x00694890 and 0x00858A20 bind it.
// Callees: CMeshDataBank::PeekAnimation @ 0x00A242C0, C3DAnimationInfo::GetAnimationStats @ 0x00A269C0 (counted pointer by hidden result),
//   AnimHasEmbeddedEvent @ 0x006F90D0, GetEmbeddedEventTime @ 0x006F9130, GetExtraEventTime @ 0x006F96C0, operator delete @ 0x00BFE9BC.
// Shape: the product is held in a `double` local and returned as `(float)seconds`: VC7.1 then stores it into the dead
//   `animation` argument slot (`fst [esp+18h]`) before popping edi/esi; a float local or the product returned directly
//   pops first.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/CCountedPointer.h"
class C3DAnimationStats { public:                    // Duration is private in engine/C3DAnimationStats.h, which has no getter for it yet
    unsigned char _pad[0xc];
    float         Duration;                        // +0x0c
};
class C3DAnimationInfo { public:
    CCountedPointer<const C3DAnimationStats> GetAnimationStats() const;   // 0x00A269C0
};
class CMeshDataBank { public:
    const C3DAnimationInfo* PeekAnimation(unsigned long animation) const;   // 0x00A242C0
};
float NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long animation, const CCharString& event) const
{
    CCountedPointer<const C3DAnimationStats> stats = MeshDataBank->PeekAnimation(animation)->GetAnimationStats();
    float time;
    if (UseEmbeddedEvents && AnimHasEmbeddedEvent(animation, event))
        time = GetEmbeddedEventTime(animation, event);
    else
        time = GetExtraEventTime(animation, event);
    double seconds = time * stats->Duration;
    return (float)seconds;
}
