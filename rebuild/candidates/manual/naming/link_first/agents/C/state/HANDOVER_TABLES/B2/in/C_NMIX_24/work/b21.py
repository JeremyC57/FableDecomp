from b3 import *
A='''#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
'''
B0='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
'''
wr('00a36df0','''// C3DMeshObject::GetEventTime(const CCharString& name, const C3DAnimationBlendState& blend_state, const C3DAnimationManager& manager) const -- the time of the event in the first animation of the blend state's base animation
// Leaf: ?GetEventTime@C3DMeshObject@@QBEMABVCCharString@@ABVC3DAnimationBlendState@@ABVC3DAnimationManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A36DF0, 113 bytes. No caller in Fable.exe.
// Callees: the base animation's FindFirstAnimation (virtual slot 3), CMeshDataBank::PeekAnimation 0x00A242C0, C3DAnimationInfo::GetAnimationStats 0x00A269C0, C3DAnimationStats::GetEventTime 0x00A4EAE0, operator delete 0x00BFE9BC.
// Classes: the shared headers. C3DMeshObject and C3DAnimationStats are written here because their headers do not declare GetEventTime.
'''+B0+'''#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONMANAGER_PEEKMESHBANK
'''+A+'''#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimationState.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/C3DAnimationManager.h"
#include "engine/CMeshDataBank.h"
class C3DAnimationStats { public:
    float GetEventTime(const CCharString& name) const;   // 0x00A4EAE0
};
class C3DMeshObject { public:
    virtual ~C3DMeshObject();
    float GetEventTime(const CCharString& name, const C3DAnimationBlendState& blend_state, const C3DAnimationManager& manager) const;
};

float C3DMeshObject::GetEventTime(const CCharString& name, const C3DAnimationBlendState& blend_state, const C3DAnimationManager& manager) const
{
    const C3DAnimationState& first = blend_state.PeekBaseAnimation().FindFirstAnimation();
    const C3DAnimationInfo* info = manager.PeekMeshBank()->PeekAnimation(first.GetAnimationIndex());
    return info->GetAnimationStats()->GetEventTime(name);
}''')
N=B0+'''#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
'''+A+'''#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CMeshDataBank.h"
#include "engine/NAnimationEvents_CManager.h"
class C3DAnimationStats { public:
    unsigned char _pad[0xc];
    float         Duration;                              // +0x0c
%s};
'''
wr('006f9130','''// NAnimationEvents::CManager::GetEmbeddedEventTime(unsigned long animation, const CCharString& event) const -- the time of an event that the animation itself carries, as a part of its duration; 0 for an animation of next to no duration
// Leaf: ?GetEmbeddedEventTime@CManager@NAnimationEvents@@ABEMKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9130, 169 bytes.
// Name: private in Ego_r.pdb 0x0071E7B0 and FableWin.pdb.
// Callees: CMeshDataBank::PeekAnimation 0x00A242C0, C3DAnimationInfo::GetAnimationStats 0x00A269C0, C3DAnimationStats::GetEventTime 0x00A4EAE0, operator delete 0x00BFE9BC. Data: DELTA_NOTIONAL_ZERO 0x0129BA3C (1e-4f).
// Classes: the shared headers. C3DAnimationStats is written here: in engine/C3DAnimationStats.h Duration is private without a getter and GetEventTime is not declared.
'''+N%'    float GetEventTime(const CCharString& name) const;   // 0x00A4EAE0\n'+'''extern const float DELTA_NOTIONAL_ZERO;                  // 0x0129BA3C

float NAnimationEvents::CManager::GetEmbeddedEventTime(unsigned long animation, const CCharString& event) const
{
    CCountedPointer<const C3DAnimationStats> stats = MeshDataBank->PeekAnimation(animation)->GetAnimationStats();
    if (stats->Duration > DELTA_NOTIONAL_ZERO) {
        float duration = stats->Duration;
        return stats->GetEventTime(event) / duration;
    }
    return 0.0f;
}''')
t=ro('006f9790'); a=t.index('#define FABLE_RETAIL_CCHARSTRING'); b=t.index('float NAnimationEvents::CManager::GetEventTimeInSeconds(')
wr('006f9790',t[:a]+'// Classes: the shared headers. C3DAnimationStats is written here: in engine/C3DAnimationStats.h Duration is private without a getter.\n'+N%''+t[b:])
