// C3DAnimationBlendState::SetBaseAnimation(const C3DAnimationState&) -- unshare the data, then replace its base animation with a heap copy of the state
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3C260, 112 bytes. Callees: C3DAnimationBlendState::MakeOwnCopyOfData
// 0x00A3C1A0, operator new 0x00BFEA1A, the old state's virtual Delete (slot 1, +4) when its count drops to zero.
// Vtables: CIVCountedPointeeBase 0x012354D0, C3DAnimationState 0x01249F50.
// Model as the landed SetSkeletalMorph (0x00A3C350): Data +4, CSharedData::BaseAnimation +8 is an intrusive
// CIVCountedPointer. `new C3DAnimationState(state)` is the IMPLICIT copy constructor: the base copies the
// reference count word (+4) between its vtable store and the derived one, then AnimationIndex/AnimationTime
// (+8/+0xC) as dwords. The pointer assignment releases the old pointee (`dec [p+4] ; jne ; call [vt+4]`),
// clears the member, then stores the new pointer (no add-ref: the copy carried the count). The release is an
// inline member of the pointee so the pointer stays in ecx (`if (--m_p->count == 0)` re-reads the member).
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#include <stddef.h>
#include "engine/C3DAnimationState.h"
class C3DAnimationState;




template <class T>
class CIVCountedPointer { public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    CIVCountedPointer& operator=(T* object)
    {
        if (m_pObject) {
            m_pObject->Release();
            m_pObject = 0;
        }
        m_pObject = object;
        return *this;
    }
};

class C3DAnimationStateAlpha;
#include "engine/CArray.h"

struct CSharedData {
    virtual void Destroy(int flags);
    virtual void Delete();
    unsigned long IVRefCount;                                 // +4
    CIVCountedPointer<C3DAnimationStateBase> BaseAnimation;   // +8
    CArray<C3DAnimationStateAlpha> CombinationBlends;         // +0xc
};

class C3DAnimationBlendState { public:
    virtual void v00();
    CSharedData* Data;                     // +4 CIVCountedPointer<CSharedData>
private:
    void MakeOwnCopyOfData();              // 0x00A3C1A0
public:
    void SetBaseAnimation(const C3DAnimationState& state);
};

void C3DAnimationBlendState::SetBaseAnimation(const C3DAnimationState& state)
{
    MakeOwnCopyOfData();
    Data->BaseAnimation = new C3DAnimationState(state);
}