// CTCActivationTrigger::OnHitByMelee() -- does nothing
// Leaf: ?OnHitByMelee@CTCActivationTrigger@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D43F3, thiscall, `ret`.
// Identity: slot 29 of CTCActivationTrigger's vtable 0x0123BBAC (defined here: the slot holds this body in 1 vtable(s), all of CTCActivationTrigger or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 15 TLC-named slots of that vtable puts OnHitByMelee(void) at this slot; Ego_r/FableWin name set: ?OnHitByMelee@CTCActivationTrigger@@UAEXXZ; `ret` matches the signature.
// Size mode: 0x004D43F3 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CTCActivationTrigger {
public:
    virtual void OnHitByMelee();
};
void CTCActivationTrigger::OnHitByMelee()
{
}
