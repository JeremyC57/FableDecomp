// CKeyRedefiner::GetSubTypeForAction(const CActionInputControl& control) -- the sub-type of an action input: a fresh counter value for kinds 0x37 / 0x38, sub-types 10..13 for the four directions of a kind-0x3c (directional) input, else 0
// Leaf: ?GetSubTypeForAction@CKeyRedefiner@@QAEJABVCActionInputControl@@@Z
// Binder edit (PB1, kit PB1_HDRHOME_1): the call to 0x0040ED10 now binds ?GetDirection@CActionInputControl@@QBE?AW4EActionDirection@1@XZ
//   through engine/CActionInputControl.h (was the made-up global-enum spelling
//   ?GetDirection@CActionInputControl@@QBE?AW4EActionDirection@@XZ). Leaf bytes unchanged (RELOCATION_MATCH); the inner switch tests the
//   enum values 1..4 (enumerators not modelled in the header).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00557CA0, length 120 bytes (including the four-entry jump table).
// Callees: CActionInputControl::GetDirection() @ 0x0040ED10 (EActionDirection 1..4). Globals 0x013B8ACC / 0x013B8AD0: the
// running sub-type counters handed out for kinds 0x38 / 0x37 (pre-incremented).
// Model: `this` is never read (the control reference replaces ecx; thiscall, `ret 4`); the control's first word is its
// input kind. Shape: the outer switch compiles to the `sub ; je ; dec ; je ; sub ; jne` chain, the inner dense
// switch to the `dec ; cmp 3 ; ja ; jmp [table]` form.
#include "engine/CActionInputControl.h"
extern long g_nextSubType38;                       // 0x013B8ACC
extern long g_nextSubType37;                       // 0x013B8AD0
class CKeyRedefiner {
public:
    long GetSubTypeForAction(const CActionInputControl& control);
};

long CKeyRedefiner::GetSubTypeForAction(const CActionInputControl& control)
{
    switch (control.GameAction) {
    case 0x37:
        return ++g_nextSubType37;
    case 0x38:
        return ++g_nextSubType38;
    case 0x3c:
        switch (control.GetDirection()) {      // CActionInputControl::EActionDirection 1..4 (enumerators not modelled)
        case 1: return 10;
        case 2: return 11;
        case 3: return 12;
        case 4: return 13;
        }
        break;
    }
    return 0;
}