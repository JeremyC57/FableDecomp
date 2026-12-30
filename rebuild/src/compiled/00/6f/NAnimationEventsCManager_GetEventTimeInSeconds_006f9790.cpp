// NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long animation, const CCharString& event) const -- the time of an animation event in seconds: the event's part of the duration (from the embedded events when they are enabled and the animation carries the event, else from the manager's own event table) times the animation's duration
// Leaf: ?GetEventTimeInSeconds@CManager@NAnimationEvents@@QBEMKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9790, length 141 bytes.
// Name: Ego_r.pdb 0x0071EE50, FableWin.pdb and Ego_d.pdb; the callers 0x006946C0, 0x00694890 and 0x00858A20 bind it.
// Callees: CMeshDataBank::PeekAnimation @ 0x00A242C0, C3DAnimationInfo::GetAnimationStats @ 0x00A269C0 (counted pointer by hidden result),
//   AnimHasEmbeddedEvent @ 0x006F90D0, GetEmbeddedEventTime @ 0x006F9130, GetExtraEventTime @ 0x006F96C0, operator delete @ 0x00BFE9BC.
// Shape: the product is held in a `double` local and returned as `(float)seconds`: VC7.1 then stores it into the dead
//   `animation` argument slot (`fst [esp+18h]`) before popping edi/esi; a float local or the product returned directly
//   pops first.
// Classes: the shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DANIMATIONSTATS_EVENTTIME
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimationStats.h"
#include "engine/CMeshDataBank.h"
#include "engine/NAnimationEvents_CManager.h"
float NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long animation, const CCharString& event) const
{
    CCountedPointer<const C3DAnimationStats> stats = MeshDataBank->PeekAnimation(animation)->GetAnimationStats();
    float time;
    if (UseEmbeddedEvents && AnimHasEmbeddedEvent(animation, event))
        time = GetEmbeddedEventTime(animation, event);
    else
        time = GetExtraEventTime(animation, event);
    double seconds = time * stats->GetDuration();
    return (float)seconds;
}
