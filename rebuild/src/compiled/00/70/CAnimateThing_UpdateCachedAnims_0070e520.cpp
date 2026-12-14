// CAnimateThing::UpdateCachedAnims() -- refresh animation states, retaining valid previous states while streaming.
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: 0x0070E520, 290 bytes. Leaf: UpdateCachedAnims
// CAnimateThing has no shared header; PDB donor puts StartAnimState at +90, retail +68.
// The four 8-byte blend states and refresh stamps are shifted by -28 from the donor.
// C3DAnimationBlendState has no shared header. Its +4 intrusive pointer is confirmed
// by landed assignment 00710600. CIVCountedPointeeBase.h is data-only: this shell
// adds the two verified virtual slots while preserving IVRefCount +4.
// Calls: CalcCachedAnims 0070E2A0, AnimationBank_ValidateAnimationStates 0070C770
// (__fastcall bank in ecx/state in edx), blend-state assignment 00710600.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CMeshDataBank.h has data only; this method-only view accesses no members.
//   0070E2A0
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/0070e520 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?UpdateCachedAnims@CAnimateThing@@ABEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CANIMATETHING_CACHE_UPDATE_PASS32
#define FABLE_RETAIL_ANIMATION_BONELIST_TRANSITION_PASS30
#define FABLE_RETAIL_CANIMATETHING_MESHANIMS
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SETINTERPOLATE
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_EARLY_RETURN
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA_INDEX_CTOR
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE_INTERPOLATE
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE_SETTERS
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_CTOR_BODY_PASS26
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ADDCOMBINATIONBLEND
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_ISLOADED
#define FABLE_RETAIL_CANIMSET_MESHANIM
#define FABLE_RETAIL_CANIMSET_GETMESHANIM_INLINE_BODY
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#define FABLE_RETAIL_CANIMATETHING_PROGRESSFROMALPHA
#define FABLE_RETAIL_CANIMATETHING_GETMESHBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_STABLE_SORT_AUX_DECL
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER_DECL
#define FABLE_RETAIL_CANIMSETITPRIORITYLESSTHAN
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SETSKELETALMORPH
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationTransitionState.h"
#include "engine/C3DAnimationStateAlpha.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CMeshDataBank.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_algorithm.h"
#include "engine/GFWorldDistance.h"
#include "engine/CAnimSetItPriorityLessThan.h"
#include "engine/CAnimateThing_GetMeshBank.h"

namespace NGlobalConsole { extern bool EnableAnimationLoadingStallReductionTechnique; }

namespace {
inline bool __fastcall IsAnimationStateBaseValid(const CMeshDataBank& mbank, const C3DAnimationStateBase& anim)
{
    if (anim.GetType() == C3DAnimationStateBase::TYPE_ANIMATION_STATE) {
        const C3DAnimationState* anim_conv = static_cast<const C3DAnimationState*>(&anim);
        if (!mbank.PeekAnimation(anim_conv->GetAnimationIndex())->IsLoaded())
            return false;
    } else if (anim.GetType() == C3DAnimationStateBase::TYPE_ANIMATION_STATE_ALPHA) {
        const C3DAnimationStateAlpha* anim_conv = static_cast<const C3DAnimationStateAlpha*>(&anim);
        if (!mbank.PeekAnimation(anim_conv->GetAnimationIndex())->IsLoaded())
            return false;
    } else if (anim.GetType() == C3DAnimationStateBase::TYPE_ANIMATION_TRANSITION_STATE) {
        const C3DAnimationTransitionState* anim_conv = static_cast<const C3DAnimationTransitionState*>(&anim);
        if (!IsAnimationStateBaseValid(mbank, anim_conv->PeekStartState()))
            return false;
        if (!IsAnimationStateBaseValid(mbank, anim_conv->PeekEndState()))
            return false;
    }
    return true;
}

inline bool __fastcall IsAnimStateBlendValid(const CMeshDataBank& mbank, const C3DAnimationBlendState& anim)
{
    if (!anim.IsInitialised())
        return false;
    if (!IsAnimationStateBaseValid(mbank, anim.PeekBaseAnimation()))
        return false;
    for (long c1=0; c1!=anim.GetCombinationBlendCount(); ++c1) {
        const C3DAnimationStateAlpha& anim_state = anim.PeekCombinationBlend(c1);
        if (!IsAnimationStateBaseValid(mbank, anim_state))
            return false;
    }
    return true;
}
}

typedef std::list<CAnimSet>::const_iterator CAnimSetIt;

void CAnimateThing::UpdateCachedAnims() const
{
    if (LastAnimRefreshStamp != CurrentAnimRefreshStamp) {
        CalcCachedAnims();
        if (NGlobalConsole::EnableAnimationLoadingStallReductionTechnique &&
            (!IsAnimStateBlendValid(GetMeshBank(), StartAnimState) ||
             !IsAnimStateBlendValid(GetMeshBank(), EndAnimState))) {
            if (IsAnimStateBlendValid(GetMeshBank(), LastStartAnimState) &&
                IsAnimStateBlendValid(GetMeshBank(), LastEndAnimState)) {
                StartAnimState = LastStartAnimState;
                EndAnimState = LastEndAnimState;
            }
        } else {
            LastStartAnimState = StartAnimState;
            LastEndAnimState = EndAnimState;
        }
        LastAnimRefreshStamp = CurrentAnimRefreshStamp;
    }
}

