// CTCCupboard::StartGetItemFromAnimation(long anim) -- start the cupboard's animation through the private StartAnimation (a same-signature tail call)
// Leaf: ?StartGetItemFromAnimation@CTCCupboard@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00749C80, 5 bytes: `jmp 0x00749BF0` (?StartAnimation@CTCCupboard@@AAEXJ@Z, landed).
// Identity: Ego_r.pdb / FableWin.pdb ?StartGetItemFromAnimation@CTCCupboard@@QAEXJ@Z (public, non-virtual), in tc_cupboard.obj only: Ego_r proc 4 (5 bytes)
//   and FableWin proc 5, among the unit's own functions in the order StartAnimation, StartGetItemFromAnimation, StartPutItemInAnimation,
//   FrameUpdate; retail runs 0x00749BF0, 0x00749C80, 0x00749C90, then FrameUpdate 0x00749CA0 (`jmp` UpdateAnimation 0x00749B40). The one
//   reference is a call at 0x008484EA, inside an unlanded function; no landed row binds this address.
// Naming kit N1_FWD1 (N1 round 12; EXTRA_RULES forwarder checks 1-2 in the README): was the free stand-in extern "C" Forward (self _Forward, a
//   name shared by 47 gap-scan rows) calling _ForwardTarget_00749bf0. CTCCupboard has no shared header: the model below declares only the two
//   members this row needs (StartAnimation private, as both PDBs spell it AAE).
class CTCCupboard { public:
    void StartGetItemFromAnimation(long anim);
private:
    void StartAnimation(long anim);                  // 0x00749BF0
};

void CTCCupboard::StartGetItemFromAnimation(long anim)
{
    StartAnimation(anim);
}
