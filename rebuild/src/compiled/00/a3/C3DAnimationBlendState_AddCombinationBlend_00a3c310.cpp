// C3DAnimationBlendState::AddCombinationBlend  (retail 0x00a3c310)
// Leaf: ?AddCombinationBlend@C3DAnimationBlendState@@QAEXABVC3DAnimationStateAlpha@@@Z
// Naming (NF540, 2026-11-30; NF533-1, R489-3): Ego_r.pdb / FableWin.pdb ?AddCombinationBlend@C3DAnimationBlendState@@QAEXABVC3DAnimationStateAlpha@@@Z (a const
//   reference), the spelling the landed 0x0070D940 binds here; engine/C3DAnimationBlendState.h declares it so (`void
//   AddCombinationBlend(const C3DAnimationStateAlpha& blend);`). The row-local model is respelled (pointer -> const reference); the body
//   only forwards the address, never null-tests, reassigns or indexes it. The other binder 0x00A9F0D0 is respelled in the same unit.
//   Was ?AddCombinationBlend@C3DAnimationBlendState@@QAEXPAVC3DAnimationStateAlpha@@@Z.
// agentNF20 (2026-11-11): the first call is the private Ego_r.pdb / FableWin.pdb ?MakeOwnCopyOfData@C3DAnimationBlendState@@AAEXXZ
//   0x00A3C1A0 (copy-on-write of the shared data, as every setter here; was the placeholder Foo).
class C3DAnimationStateAlpha;

// Subobject living at offset +0xc inside the member-4 object.
struct BlendSub {
    void Bar(C3DAnimationStateAlpha* a);   // declared only -> real call rel32
};

struct MemberFour {
    char pad[0xc];
    BlendSub sub;   // at +0xc
};

class C3DAnimationBlendState { public:
    void* m_pad0;         // at +0
    MemberFour* m_four;   // at +4
private:
    void MakeOwnCopyOfData();   // 0x00A3C1A0
public:
    void AddCombinationBlend(const C3DAnimationStateAlpha& alpha);
};

void C3DAnimationBlendState::AddCombinationBlend(const C3DAnimationStateAlpha& alpha)
{
    this->MakeOwnCopyOfData();
    this->m_four->sub.Bar(const_cast<C3DAnimationStateAlpha*>(&alpha));
}