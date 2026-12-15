// CCombatAction_GenericStrikeResponseKnockdownRecoverBase::IsToEvadeAllHits() const -- evade every hit while the action cannot be hit (CanBeHit clear)
// Leaf: ?IsToEvadeAllHits@CCombatAction_GenericStrikeResponseKnockdownRecoverBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00865B30, thiscall, plain `ret`, bool in al.
// Identity: Ego_r / FableWin ?IsToEvadeAllHits@CCombatAction_GenericStrikeResponseKnockdownRecoverBase@@UBE_NXZ, a virtual of the class
//   (RTTI; plan 3 kit S2_03: was a __fastcall stand-in with a dummy argument, the same code).
// Layout: Ego_r.pdb CanBeHit at PDB +0x12C = retail +0x114 (retail CCombatActionBase is 0x114 bytes, PDB 0x12C), the member the
//   landed FrameUpdate 0x00866D80 sets after the recovery percentage.
// Shape: `mov al,[ecx+114h] ; test al,al ; sete al ; ret` is the conditional form; `!CanBeHit` / `== 0` zero eax first (xor) and
//   test through dl.
class CCombatAction_GenericStrikeResponseKnockdownRecoverBase
{
public:
    unsigned char _base[0x114 - 4];         // CCombatActionBase after the vptr (retail 0x114 bytes)
    bool CanBeHit;                          // +0x114

    virtual bool IsToEvadeAllHits() const;
};

bool CCombatAction_GenericStrikeResponseKnockdownRecoverBase::IsToEvadeAllHits() const
{
    return CanBeHit ? false : true;
}
