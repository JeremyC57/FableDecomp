// C3DMeshObject::GetEventTime(const CCharString& name, const C3DAnimationBlendState& blend_state, const C3DAnimationManager& manager) const -- the time of the event in the first animation of the blend state's base animation
// Leaf: ?GetEventTime@C3DMeshObject@@QBEMABVCCharString@@ABVC3DAnimationBlendState@@ABVC3DAnimationManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A36DF0, 113 bytes. No caller in Fable.exe.
// Callees: the base animation's FindFirstAnimation (virtual slot 3), CMeshDataBank::PeekAnimation 0x00A242C0, C3DAnimationInfo::GetAnimationStats 0x00A269C0, C3DAnimationStats::GetEventTime 0x00A4EAE0, operator delete 0x00BFE9BC.
// Classes: the shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONMANAGER_PEEKMESHBANK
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
#define FABLE_RETAIL_C3DMESHOBJECT_GETEVENTTIME
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimationStats.h"
#include "engine/C3DMeshObject.h"
#include "engine/C3DAnimationState.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/C3DAnimationManager.h"
#include "engine/CMeshDataBank.h"
float C3DMeshObject::GetEventTime(const CCharString& name, const C3DAnimationBlendState& blend_state, const C3DAnimationManager& manager) const
{
    const C3DAnimationState& first = blend_state.PeekBaseAnimation().FindFirstAnimation();
    const C3DAnimationInfo* info = manager.PeekMeshBank()->PeekAnimation(first.GetAnimationIndex());
    return info->GetAnimationStats()->GetEventTime(name);
}
