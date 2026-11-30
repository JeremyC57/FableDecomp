// C3DAnimationManager::AddLipSyncAnimation(C3DAnimationBlendState& blend, const CLipSyncFrameData& frame, const CCharString& set) -- add one combination blend per lip-sync phoneme of the frame
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9F0D0, 243 bytes (`ret 0Ch`).
// Ego_r.pdb: ?AddLipSyncAnimation@C3DAnimationManager@@QAEXAAVC3DAnimationBlendState@@ABVCLipSyncFrameData@@ABVCCharString@@@Z.
// Callees: CCharString copy ctor 0x0099EC30 / ~CCharString 0x0099EAE0, the phoneme animation lookup 0x00A26530
// (thiscall on the manager's +4 bank, (set, phoneme) -> animation index; manifest "animation_entry_search", its only
// caller is this function), C3DAnimationBlendState::AddCombinationBlend(const C3DAnimationStateAlpha&) 0x00A3C310;
// vtables C3DAnimationStateAlpha 0x01265128 / CIVCountedPointeeBase 0x012354D0; 0.5 double pool 0x012316F0.
// Shape: `for (i < size())` over the 12-byte CLipSyncPhoneme array (/12 by `imul 2AAAAAABh`), each phoneme copied
// into a local (implicit copy ctor: Symbol by call, ID and Weight by dword), the symbol copied again into a
// named local in its own block (it lands in the dead `frame` argument slot; `lea ecx` re-addresses it -- an
// unnamed temporary pushes the ctor's eax) for the lookup; a found animation is added as a stack
// C3DAnimationStateAlpha(index, 0.0f, Weight * 0.5) whose implicit dtor leaves only the base's vtable store.
// Layout: Ego_r.pdb CLipSyncPhoneme {Symbol, ID, Weight}; C3DAnimationStateAlpha (0x14): CIVCountedPointeeBase
// {vptr, IVRefCount +4}, AnimationIndex +8, AnimationTime +0xc, AlphaWeight +0x10; retail CArray is 12 bytes.
// Leaf: ?AddLipSyncAnimation@C3DAnimationManager@@QAEXAAVC3DAnimationBlendState@@ABVCLipSyncFrameData@@ABVCCharString@@@Z
// Naming (NF540, 2026-11-30): the AddCombinationBlend callee is respelled to its Ego_r.pdb const-reference form (unit 00a3c310).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
class CCharString { public:
    void* m_pData;
    CCharString(const CCharString& other);         // 0x0099EC30
    ~CCharString();                                // 0x0099EAE0
};

class CLipSyncPhoneme { public:
    CCharString Symbol;                            // +0
    unsigned long ID;                              // +4
    float Weight;                                  // +8
};

#include "engine/CArray.h"

class CLipSyncFrameData { public:
    CArray<CLipSyncPhoneme> Phonemes;              // +0
};

class CIVCountedPointeeBase { public:
    unsigned long IVRefCount;                      // +0x04
    CIVCountedPointeeBase() : IVRefCount(1) {}
    virtual ~CIVCountedPointeeBase() {}
};
class C3DAnimationStateBase : public CIVCountedPointeeBase { public:
    virtual long GetType() const;
};
class C3DAnimationState : public C3DAnimationStateBase { public:
    long AnimationIndex;                           // +0x08
    float AnimationTime;                           // +0x0c
    C3DAnimationState(long index, float time) : AnimationIndex(index), AnimationTime(time) {}
};
class C3DAnimationStateAlpha : public C3DAnimationState { public:
    float AlphaWeight;                             // +0x10
    C3DAnimationStateAlpha(long index, float time, float alpha) : C3DAnimationState(index, time), AlphaWeight(alpha) {}
    virtual long GetType() const;
};

class C3DAnimationBlendState { public:
    void AddCombinationBlend(const C3DAnimationStateAlpha& state);   // 0x00A3C310 (Ego_r.pdb: const reference; NF540)
};

struct CAnimationBank {
};

class C3DAnimationManager { public:
    virtual ~C3DAnimationManager();
    CAnimationBank* Bank;                          // +0x04
    void AddLipSyncAnimation(C3DAnimationBlendState& blend, const CLipSyncFrameData& frame, const CCharString& set);
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00A26530 ?FindLipSyncAnimation@CMeshDataBank@@QBEKABVCCharString@@0@Z (was ?GetLipSyncAnimationIndex@CAnimationBank@@QAEJABVCCharString@@0@Z)
class CMeshDataBank { public: unsigned long FindLipSyncAnimation(CCharString const&, CCharString const&) const; };
void C3DAnimationManager::AddLipSyncAnimation(C3DAnimationBlendState& blend, const CLipSyncFrameData& frame, const CCharString& set)
{
    for (unsigned long i = 0; i < frame.Phonemes.size(); ++i) {
        CLipSyncPhoneme phoneme = frame.Phonemes[i];
        long index;
        {
            CCharString symbol(phoneme.Symbol);
            index = reinterpret_cast<const CMeshDataBank*>(Bank)->FindLipSyncAnimation(set, symbol);
        }
        if (index) {
            C3DAnimationStateAlpha state(index, 0.0f, phoneme.Weight * 0.5);
            blend.AddCombinationBlend(state);
        }
    }
}