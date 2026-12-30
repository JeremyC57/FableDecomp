// NAnimationEvents::CManager::GetEmbeddedEventTime(unsigned long animation, const CCharString& event) const -- the time of an event that the animation itself carries, as a part of its duration; 0 for an animation of next to no duration
// Leaf: ?GetEmbeddedEventTime@CManager@NAnimationEvents@@ABEMKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9130, 169 bytes.
// Name: private in Ego_r.pdb 0x0071E7B0, FableWin.pdb and Ego_d.pdb.
// Callees: CMeshDataBank::PeekAnimation 0x00A242C0, C3DAnimationInfo::GetAnimationStats 0x00A269C0, C3DAnimationStats::GetEventTime 0x00A4EAE0, operator delete 0x00BFE9BC. Data: DELTA_NOTIONAL_ZERO 0x0129BA3C (1e-4f).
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
extern const float DELTA_NOTIONAL_ZERO;                  // 0x0129BA3C

float NAnimationEvents::CManager::GetEmbeddedEventTime(unsigned long animation, const CCharString& event) const
{
    CCountedPointer<const C3DAnimationStats> stats = MeshDataBank->PeekAnimation(animation)->GetAnimationStats();
    if (stats->GetDuration() > DELTA_NOTIONAL_ZERO) {
        float duration = stats->GetDuration();
        return stats->GetEventTime(event) / duration;
    }
    return 0.0f;
}
