// CTCMoneyReceiver::GetDefaultAmountOfMoneyWanted() -- the default asking amount, 50 gold
// Leaf: ?GetDefaultAmountOfMoneyWanted@CTCMoneyReceiver@@SIJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007898F0: `mov eax,32h ; ret` (static, __fastcall, no arguments).
// Name evidence: Ego_r.pdb 0x00790920 + FableWin.pdb 0x026726A0 ?GetDefaultAmountOfMoneyWanted@CTCMoneyReceiver@@SIJXZ; retail symbol map
//   tier P2. Was the made-up `?AddChildPrimitive@@YIHXZ` (2 definers: group-1 collision).
// Class: no shared header for CTCMoneyReceiver (RTTI base CTCBase); a local declaration of the static member this row defines (no layout).
#include "rebuild_abi.h"
class CTCMoneyReceiver {
public:
    static long FABLE_FASTCALL GetDefaultAmountOfMoneyWanted();
};

long FABLE_FASTCALL CTCMoneyReceiver::GetDefaultAmountOfMoneyWanted()
{
    return 50;
}
