// Leaf: ?HasEvent@C3DMeshObject@@QBE_NABVCCharString@@ABVC3DAnimationBlendState@@ABVC3DAnimationManager@@@Z
// Flags: /O2 /Oy /W3
// Ego_r 00B8CD40. FindFirstAnimation is slot 3. The returned counted
// stats handle remains alive through the event query.
#define FABLE_RETAIL_MESH_HAS_EVENT_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DMESHOBJECT_INLINE
#define FABLE_RETAIL_C3DMESHSTATS_ISANIMATED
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
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimationStats.h"
#include "engine/C3DAnimationState.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/C3DAnimationManager.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshObject.h"

bool C3DMeshObject::HasEvent(const CCharString& name, const C3DAnimationBlendState& blend,
                            const C3DAnimationManager& manager) const
{
    if (!IsAnimated())
        return false;
    const C3DAnimationState& first = blend.PeekBaseAnimation().FindFirstAnimation();
    const C3DAnimationInfo* info = manager.PeekMeshBank()->PeekAnimation(first.GetAnimationIndex());
    return info->GetAnimationStats()->HasEvent(name);
}
