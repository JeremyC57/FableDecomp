#define FABLE_RETAIL_SKELETAL_INLINE_RELEASE_Q2
#define FABLE_RETAIL_SKELETAL_POINTER_RELEASE_PASS33
#define FABLE_RETAIL_CONST_SKELETAL_POINTER_RELEASE_PASS33
#define FABLE_RETAIL_SKELETAL_POINTER_DTOR_PASS33
#define FABLE_RETAIL_CONST_SKELETAL_POINTER_DTOR_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#ifndef FABLE_MODEL_0070E2A0
// Flags: /O2 /Oy /W3
// Leaf: ?CalcCachedAnims@CAnimateThing@@ABEXXZ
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
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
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

extern float g_primitiveDrawDistanceScale;                          // 0x013B8774
extern bool g_AnimationLOD;                                         // 0x01380BDA (name descriptive)
namespace NGlobalConsole { extern bool EnableCombinationAnimations; } // 0x013756F7 (name from ONE source: Ego_d.pdb publics
                                                                    //   ?EnableCombinationAnimations@NGlobalConsole@@3_NA, no address; placed by its neighbours 0x013756F4 / F5,
                                                                    //   bound NGlobalConsole::DrawProximityFadeOutMeshes / CombatParticleEffects -- an open doubt, see NOTES)
namespace NGlobalConsole { extern bool EnableAnimationLoadingStallReductionTechnique; }

typedef std::list<CAnimSet>::const_iterator CAnimSetIt;

inline C3DAnimationBlendState CAnimateThing::CalcInterpolatedMeshAnim(const CCompleteAnimation& anim, const CDelayedAnimation& delayed, float alpha) const
{
    bool beyond_lod = false;
    if (ParentThing.HasTC(TCI_PHYSICS)) {
        float distance = (g_primitiveDrawDistanceScale + 1.0f) * 24.0f;
        beyond_lod = g_AnimationLOD && !GFWorld3DDistanceSmallerThan(CMainGameComponent::Get()->GetWorld().GetGameLODCentre(), ParentThing.GetPos(), distance);
    }
    C3DAnimationBlendState state;
    if (anim.MainAnimSet.IsValid()) {
        if (!beyond_lod && !anim.TransitionAnimSets.empty()) {
            CIVCountedPointer<C3DAnimationStateBase> transition;
            if (anim.TransitionAnimSets.size() > 1) {
                CIVCountedPointer<C3DAnimationTransitionState> first(new C3DAnimationTransitionState);
                std::list<CAnimSet>::const_iterator it = anim.TransitionAnimSets.begin();
                CIVCountedPointer<C3DAnimationStateBase> start = it->GetMeshAnim(alpha);
                float total_alpha = it->GetInterpolatedAlpha(alpha);
                ++it;
                CIVCountedPointer<C3DAnimationStateBase> end = it->GetMeshAnim(alpha);
                total_alpha += it->GetInterpolatedAlpha(alpha);
                first->SetStartState(start);
                first->SetEndState(end);
                first->SetProgress(GetProgressFromAlpha(it->GetInterpolatedAlpha(alpha), total_alpha));
                std::vector<CIVCountedPointer<C3DAnimationTransitionState> > transitions;
                transitions.push_back(first);
                ++it;
                while (it != anim.TransitionAnimSets.end()) {
                    CIVCountedPointer<C3DAnimationTransitionState> next(new C3DAnimationTransitionState);
                    end = it->GetMeshAnim(alpha);
                    next->SetStartState(transitions.back());
                    next->SetEndState(end);
                    total_alpha += it->GetInterpolatedAlpha(alpha);
                    next->SetProgress(GetProgressFromAlpha(it->GetInterpolatedAlpha(alpha), total_alpha));
                    transitions.push_back(next);
                    ++it;
                }
                transition = transitions.back();
            } else {
                transition = anim.TransitionAnimSets.begin()->GetMeshAnim(alpha);
            }
            CIVCountedPointer<C3DAnimationTransitionState> main(new C3DAnimationTransitionState);
            main->SetStartState(transition);
            main->SetEndState(anim.MainAnimSet.GetMeshAnim(alpha));
            main->SetProgress(anim.MainAnimSet.GetInterpolatedAlpha(alpha));
            state.SetBaseAnimation(main);
        } else {
            state.SetBaseAnimation(anim.MainAnimSet.GetMeshAnim(alpha));
        }
    }
    if (NGlobalConsole::EnableCombinationAnimations && true) {
        static std::vector<CAnimSetIt> sorted_combination_anims;
        sorted_combination_anims.clear();
        if (anim.CombinationAnims.size() > delayed.CombinationAnims.size())
            sorted_combination_anims.reserve(anim.CombinationAnims.size());
        else
            sorted_combination_anims.reserve(delayed.CombinationAnims.size());
        for (CAnimSetIt it = anim.CombinationAnims.begin(); it != anim.CombinationAnims.end(); ++it)
            sorted_combination_anims.push_back(it);
        std::stable_sort(sorted_combination_anims.begin(), sorted_combination_anims.end(), CAnimSetItPriorityLessThan());
        const CAnimSetIt* set = sorted_combination_anims.begin();
        if (!sorted_combination_anims.empty()) do {
            const CAnimSet& combination = **set;
            if (GetMeshBank().PeekAnimation(combination.Anims[0])->IsLoaded()) {
                GetMeshBank().PeekAnimation(combination.Anims[0])->TouchAnimation();
                state.AddCombinationBlend(combination.GetFirstMeshAnim(alpha));
            }
        } while (++set != sorted_combination_anims.end());
        sorted_combination_anims.clear();
        for (CAnimSetIt it2 = delayed.CombinationAnims.begin(); it2 != delayed.CombinationAnims.end(); ++it2)
            sorted_combination_anims.push_back(it2);
        std::stable_sort(sorted_combination_anims.begin(), sorted_combination_anims.end(), CAnimSetItPriorityLessThan());
        for (const CAnimSetIt* set2 = sorted_combination_anims.begin(); set2 != sorted_combination_anims.end(); ++set2) {
            const CAnimSet& combination = **set2;
            if (GetMeshBank().PeekAnimation(combination.Anims[0])->IsLoaded()) {
                GetMeshBank().PeekAnimation(combination.Anims[0])->TouchAnimation();
                state.AddCombinationBlend(combination.GetFirstMeshAnim(alpha));
            }
        }
    }
    return state;
}
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/CAnimateThing.h"
#include "engine/CThing.h"
#include "engine/CTCSkeletalMorph.h"
#endif
void CAnimateThing::CalcCachedAnims() const
{
    StartAnimState = CalcInterpolatedMeshAnim(CurrentAnim, DelayedAnimQueue.front(), 0.0f);
    EndAnimState = CalcInterpolatedMeshAnim(CurrentAnim, DelayedAnimQueue.front(), 1.0f);
#ifdef _DEBUG
    FABLE_RETAIL_ASSERT(StartAnimState.GetCombinationBlendCount() == EndAnimState.GetCombinationBlendCount());
    for (long c1=0; c1<StartAnimState.GetCombinationBlendCount(); ++c1) {
        FABLE_RETAIL_ASSERT(StartAnimState.PeekCombinationBlend(c1).GetAnimationIndex()
                            == EndAnimState.PeekCombinationBlend(c1).GetAnimationIndex());
    }
#endif
    const CTCSkeletalMorph* ptc_appearance_morph;
    if (ParentThing.PeekTC(&ptc_appearance_morph)) {
        if (!ptc_appearance_morph->GetPSkeletalMorph().IsNull()) {
            StartAnimState.SetSkeletalMorph(ptc_appearance_morph->GetPSkeletalMorph());
            EndAnimState.SetSkeletalMorph(ptc_appearance_morph->GetPSkeletalMorph());
        }
    }
}

