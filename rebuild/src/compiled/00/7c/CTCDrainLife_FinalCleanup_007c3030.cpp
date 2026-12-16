// CTCDrainLife::OnRemove() -- does nothing (the body is `ret`)
// Leaf: ?OnRemove@CTCDrainLife@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C3030, thiscall, `ret`.
// Identity (P4A_R11B4; rulings R11b, R11d item e): CTCDrainLife vftable 0x0126E284 slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove and a private FinalCleanup in CTCDrainLife; retail has no direct call to this address.
//   OnKill (slot 14, 0x007C3020) is a separate `ret` body with no tail call, so neither slot reaches an out-of-line FinalCleanup.
// Was: ?FinalCleanup@CTCDrainLife@@AAEXXZ, a name correction (the old self named the inlined callee; the file keeps its name, ruling NAME-R1).
// Model: the row's own minimal local class (as the landed sibling OnKill rows of these spells), the override only.
class CTCDrainLife {
public:
    virtual void OnRemove();
};
void CTCDrainLife::OnRemove()
{
}
