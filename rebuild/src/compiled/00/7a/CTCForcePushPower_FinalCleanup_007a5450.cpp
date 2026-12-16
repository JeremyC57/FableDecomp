// CTCForcePushPower::OnRemove() -- does nothing (the body is `ret`)
// Leaf: ?OnRemove@CTCForcePushPower@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A5450, thiscall, `ret`.
// Identity (P4A_R11B4; rulings R11b, R11d item e): CTCForcePushPower vftable 0x0126C9BC slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove and a private FinalCleanup in CTCForcePushPower; retail has no direct call to this address.
//   OnKill (slot 14, 0x007A5440) is a separate `ret` body with no tail call, so neither slot reaches an out-of-line FinalCleanup.
// Was: ?FinalCleanup@CTCForcePushPower@@AAEXXZ, a name correction (the old self named the inlined callee; the file keeps its name, ruling NAME-R1).
// Model: the row's own minimal local class (as the landed sibling OnKill rows of these spells), the override only.
class CTCForcePushPower {
public:
    virtual void OnRemove();
};
void CTCForcePushPower::OnRemove()
{
}
