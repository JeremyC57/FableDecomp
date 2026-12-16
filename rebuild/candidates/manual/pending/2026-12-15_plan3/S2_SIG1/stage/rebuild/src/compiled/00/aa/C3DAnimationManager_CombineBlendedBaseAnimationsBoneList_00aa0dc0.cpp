// C3DAnimationManager::CombineBlendedBaseAnimationsBoneList(const C3DAnimationStateBase& stateA, const C3DAnimationStateBase& stateB, float blend, C3DKeyframe* out, unsigned long count, unsigned long depth, const C3DMesh2& mesh, const CArray<unsigned long>& bones) -- evaluate two parallel animation state trees blended by a factor for a list of bones
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the call to 0x00A4D330: ?CalcLocalBoneTransformation@C3DAnimation2@@QBEXPAVC3DKeyframe@@KM@Z -> ?CalcLocalBoneTransformation@C3DAnimation2@@QBEXAAVC3DKeyframe@@KM@Z (Ego_r + FableWin)
// Leaf: ?CombineBlendedBaseAnimationsBoneList@C3DAnimationManager@@AAEXABVC3DAnimationStateBase@@0MPAVC3DKeyframe@@KKABVC3DMesh2@@ABV?$CArray@K@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail @ 0x00AA0DC0, 413 bytes (`ret 20h`). Merge of the landed siblings CombineBlendedBaseAnimations 0x00A9F2F0 (state
//   pair + InterpolateFloat time/progress) and CombineBaseAnimationsBoneList 0x00AA0C50 (per-bone loops through
//   CalcLocalBoneTransformationRelative 0x00A4D920 / CalcLocalBoneTransformation 0x00A4D330); same callees otherwise
//   (CMeshDataBank::PeekAnimation 0x00A242C0 -- manifest "CTCInventoryAbilities::GetAbilityLevel" is propagated -- GetAnimation
//   0x00A26C60, BlendAnimations 0x00A9EB90). Matched first try with the siblings' shapes verbatim.
// Layout: as the siblings (C3DAnimationState / C3DAnimationTransitionState modelled locally for the polymorphic base).
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"

class C3DKeyframe { public: float Rotation[4]; float Position[4]; float Scaling[4]; };   // 0x30
class C3DMesh2;
class C3DAnimation2 { public:
    void* __vftable;
    long _04;
    unsigned long AnimType;                 // +0x08 (C3DAnimationStats)
    void CalcLocalBoneTransformationRelative(C3DKeyframe& out, unsigned long bone, float time, const C3DMesh2& mesh) const;   // 0x00A4D920
    void CalcLocalBoneTransformation(C3DKeyframe& out, unsigned long bone, float time) const;   // 0x00A4D330
    bool IsRelative() const { return (AnimType & 4) != 0; }
};
class C3DAnimationInfo { public:
    CCountedPointer<const C3DAnimation2> GetAnimation(const C3DMesh2& mesh) const;   // 0x00A26C60
};
class CMeshDataBank { public:
    const C3DAnimationInfo* PeekAnimation(unsigned long index) const;   // 0x00A242C0 (Ego_r.pdb ?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z)
};

class C3DAnimationStateBase { public:
    virtual void v0();
    virtual void v1();
    virtual long GetStateType() const;      // slot 2 (+8)
    long m_refCount;                        // +4
};
class C3DAnimationState : public C3DAnimationStateBase { public:
    long  AnimationIndex;                   // +0x08
    float AnimationTime;                    // +0x0c
};
class C3DAnimationTransitionState : public C3DAnimationStateBase { public:
    C3DAnimationStateBase* StartState;      // +0x08 CIVCountedPointer<C3DAnimationStateBase>
    C3DAnimationStateBase* EndState;        // +0x0c
    float Progress;                         // +0x10
};

inline float InterpolateFloat(float from, float to, float t) { return from + (to - from) * t; }

class C3DAnimationManager { public:
    void* __vftable;
    CMeshDataBank* MeshBank;                // +0x04
private:
    void BlendAnimations(C3DKeyframe* a, const C3DKeyframe* b, unsigned long count, float weight);   // 0x00A9EB90 (Ego_r.pdb, private)
    void CombineBlendedBaseAnimationsBoneList(const C3DAnimationStateBase& stateA, const C3DAnimationStateBase& stateB, float blend,
                                              C3DKeyframe* out, unsigned long count, unsigned long depth, const C3DMesh2& mesh,
                                              const CArray<unsigned long>& bones);
};

void C3DAnimationManager::CombineBlendedBaseAnimationsBoneList(const C3DAnimationStateBase& stateA, const C3DAnimationStateBase& stateB, float blend,
                                                               C3DKeyframe* out, unsigned long count, unsigned long depth, const C3DMesh2& mesh,
                                                               const CArray<unsigned long>& bones)
{
    long type = stateA.GetStateType();
    if (type == 0) {
        const C3DAnimationState& singleA = static_cast<const C3DAnimationState&>(stateA);
        const C3DAnimationState& singleB = static_cast<const C3DAnimationState&>(stateB);
        long index = singleA.AnimationIndex;
        float time = InterpolateFloat(singleA.AnimationTime, singleB.AnimationTime, blend);
        const C3DAnimationInfo* info = MeshBank->PeekAnimation(index);
        CCountedPointer<const C3DAnimation2> animation = info->GetAnimation(mesh);
        if (animation->IsRelative()) {
            for (unsigned long i = 0; i < count; ++i)
                animation->CalcLocalBoneTransformationRelative(out[i], bones[i], time, mesh);
        }
        else {
            for (unsigned long i = 0; i < count; ++i)
                animation->CalcLocalBoneTransformation(out[i], bones[i], time);
        }
    }
    else if (type == 2) {
        const C3DAnimationTransitionState& transitionA = static_cast<const C3DAnimationTransitionState&>(stateA);
        const C3DAnimationTransitionState& transitionB = static_cast<const C3DAnimationTransitionState&>(stateB);
        unsigned long childDepth = depth + 1;
        CombineBlendedBaseAnimationsBoneList(*transitionA.StartState, *transitionB.StartState, blend, out, count, childDepth, mesh, bones);
        if (childDepth < 5) {
            C3DKeyframe* scratch = out + count;
            CombineBlendedBaseAnimationsBoneList(*transitionA.EndState, *transitionB.EndState, blend, scratch, count, childDepth, mesh, bones);
            BlendAnimations(out, scratch, count, InterpolateFloat(transitionA.Progress, transitionB.Progress, blend));
        }
    }
}