// CAnimateThing::PreloadAnims(const CCompleteAnimation&) -- touch every animation the complete animation (and the delayed combination anims) will need
// Leaf: ?PreloadAnims@CAnimateThing@@AAEXABVCCompleteAnimation@1@@Z
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?PreloadAnims@CAnimateThing@@AAEXABVCCompleteAnimation@1@@Z (private; the argument is the nested class
//   CAnimateThing::CCompleteAnimation), the spelling the landed 0x0070E8B0 binds here; engine/CAnimateThing.h declares it so (mangles to the
//   new self; NF533-1). The row-local CCompleteAnimation moves into CAnimateThing as a nested class (no layout change). Was
//   ?PreloadAnims@CAnimateThing@@QAEXABUCCompleteAnimation@@@Z.
// Naming wave 18: the global stand-in g_PMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Layout: no engine/CAnimSet.h / CCompleteAnimation.h; retail STLport vector is 12 bytes and list 4 bytes, so CAnimSet is 0x54,
// CCompleteAnimation keeps TransitionAnimSets at +0x54 / CombinationAnims at +0x58, CAnimateThing::DelayedAnim at +0x64 (ctor 0x0070E710).
#include "fable_compiler.h"
class C3DAnimationInfo { public: public:
    void BeginLoading(bool) const;   // 0x00A26730
};                    // 0xA26730
class CMeshDataBank { public: public:
    const C3DAnimationInfo* PeekAnimation(unsigned long) const;   // 0x00A242C0
};   // 0xA242C0
class CWorld { public: char _pad[0x3c]; CMeshDataBank* PMainMeshBank; };
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public: char _pad[0x24]; CWorld* PWorld; };

class CIVCountedPointeeBase { public:
    virtual void Destroy(int flags);
    virtual void Delete();
    unsigned long IVRefCount;
    void DecRef() { --IVRefCount; }
    unsigned long GetRefCount() const { return IVRefCount; }
    void Release()
    {
        DecRef();
        if (GetRefCount() == 0)
            Delete();
    }
};
struct CIVCountedPointer {
    CIVCountedPointeeBase* Object;
    CIVCountedPointer() : Object(0) { }
    ~CIVCountedPointer()
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
    }
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class C3DAnimationBlendState : public CBaseClass { public:       // vtable 0x01239838
    CIVCountedPointer Animation;
    C3DAnimationBlendState() { }
};

struct CShortVector {
    short* _M_start; short* _M_finish; short* _M_end_of_storage;
    unsigned int size() const { return _M_finish - _M_start; }
    const short& operator[](unsigned int i) const { return _M_start[i]; }
};
class CTransitionBlendAlpha { public: float CurrentAlpha; float LastAlpha; };
struct CAlphaVector {
    CTransitionBlendAlpha* _M_start; CTransitionBlendAlpha* _M_finish; CTransitionBlendAlpha* _M_end_of_storage;
    unsigned int size() const { return _M_finish - _M_start; }
};

inline void PreloadAnimation(long anim)
{
    CMeshDataBank* bank = CMainGameComponent::Get()->PWorld->PMainMeshBank;
    bank->PeekAnimation(anim)->BeginLoading(false);
}

class CAnimSet
{
public:
    long UpdateMode;
    CShortVector Anims;
    CAlphaVector InternalAlphas;
    char _pad1c[0x54 - 0x1c];
    FABLE_FORCEINLINE void Preload() const
    {
        for (unsigned int i = 0; i < (unsigned int)(Anims._M_finish - Anims._M_start); i++)
            PreloadAnimation(Anims._M_start[i]);
    }
};

struct CAnimSetNode { CAnimSetNode* _M_next; CAnimSetNode* _M_prev; CAnimSet _M_data; };
struct CAnimSetList { CAnimSetNode* _M_node; };

class CAnimateThing
{
public:
    class CCompleteAnimation {
    public:
        CAnimSet MainAnimSet;                  // +0x00
        CAnimSetList TransitionAnimSets;       // +0x54
        CAnimSetList CombinationAnims;         // +0x58
    };
    char _pad0[0x64];
    CAnimSetList DelayedCombinationAnims;  // +0x64 (DelayedAnim.CombinationAnims)
private:
    void PreloadAnims(const CCompleteAnimation& animation);
};

void CAnimateThing::PreloadAnims(const CCompleteAnimation& animation)
{
    C3DAnimationBlendState state;
    const CAnimSet& main = animation.MainAnimSet;
    long count = main.Anims.size();
    if ((count == 1 || (count == 2 && main.Anims[1] > 0)) && main.Anims[0] > 0 && count == (long)main.InternalAlphas.size()) {
        for (CAnimSetNode* node = animation.TransitionAnimSets._M_node->_M_next; node != animation.TransitionAnimSets._M_node; node = node->_M_next)
            node->_M_data.Preload();
        main.Preload();
    }
    for (CAnimSetNode* node = animation.CombinationAnims._M_node->_M_next; node != animation.CombinationAnims._M_node; node = node->_M_next)
        node->_M_data.Preload();
    for (CAnimSetNode* node = DelayedCombinationAnims._M_node->_M_next; node != DelayedCombinationAnims._M_node; node = node->_M_next)
        node->_M_data.Preload();
}