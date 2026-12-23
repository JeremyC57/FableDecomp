// C3DAnimationTransitionState::C3DAnimationTransitionState(const CIVCountedPointer& start, const CIVCountedPointer& end, float progress)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3BE70, length 57 bytes. No callees.
// Layout from engine/C3DAnimationTransitionState.h (0x14 bytes): vptr, +4 IVRefCount (the
// CIVCountedPointeeBase root, see engine/CIVCountedPointeeBase.h), StartState_Object +8,
// EndState_Object +0xc, Progress +0x10. The root constructor sets the count to 1 before the
// derived vtable store (its own vtable store is dead and dropped); the two counted pointers are
// copy-constructed (store + addref) and the float is copied as a dword. ret 0xc.

#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
class C3DAnimationState;
struct CIVCountedPointer {
    CIVCountedPointeeBase* Object;
    CIVCountedPointer(const CIVCountedPointer& other) : Object(other.Object)
    {
        if (Object)
            ++Object->IVRefCount;
    }
};

class C3DAnimationStateBase : public CIVCountedPointeeBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    enum EType;
    virtual ~C3DAnimationStateBase();
    virtual C3DAnimationStateBase::EType GetType() const = 0;
    virtual const C3DAnimationState &FindFirstAnimation() const = 0;
    virtual const C3DAnimationState &FindDominantAnimation() const = 0;
    virtual void Validate() = 0;
 public:
    C3DAnimationStateBase() { }
};

class C3DAnimationTransitionState : public C3DAnimationStateBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual C3DAnimationStateBase::EType GetType() const;
    virtual const C3DAnimationState &FindFirstAnimation() const;
    virtual const C3DAnimationState &FindDominantAnimation() const;
    virtual void Validate();
 public:   // vtable 0x01265144
    CIVCountedPointer StartState;          // +8
    CIVCountedPointer EndState;            // +0xc
    float Progress;                        // +0x10
    C3DAnimationTransitionState(const CIVCountedPointer& start, const CIVCountedPointer& end, float progress);
};

C3DAnimationTransitionState::C3DAnimationTransitionState(const CIVCountedPointer& start, const CIVCountedPointer& end, float progress)
    : StartState(start), EndState(end), Progress(progress)
{
}