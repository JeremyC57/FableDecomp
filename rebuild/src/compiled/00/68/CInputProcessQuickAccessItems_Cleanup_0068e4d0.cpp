// CInputProcessQuickAccessItems::Cleanup() -- when the player (MyPlayer +0x18) is charging a quick-access item (PLAYER_MODE_CHARGE_QUICK_ACCESS,
//   CPlayer::HasMode @ 0x00634160) and a charge is pending (ItemIndex != -1), cancel it (0x0068E3C0) and reset both indices
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0068E4D0, length 64 bytes.
// Leaf: ?Cleanup@CInputProcessQuickAccessItems@@UAEXXZ
// Shape: `this` in esi, `cmp dword ptr [g],-1`, two global stores.
// Port (agent DEF39, 2026-12-07, landing def38 skipped adds): onto engine/CInputProcessQuickAccessItems.h (_INPUTPROCESS_VTABLE: Cleanup slot 3;
//   _UPDATE: the private CancelQuickAccessCharge, AAE; _PROCESS_PASS26: the private statics) and engine/CInputProcessGameBase.h / CPlayer.h
//   (MyPlayer, HasMode); was a row-local CInputProcessQuickAccessItems model with the made-up globals ?g_quickAccessChargeItem_0137ee78@@3JA /
//   ?g_quickAccessChargeSlot_0137ee7c@@3JA. The globals 0x0137EE78 / 0x0137EE7C are ?ItemIndex@CInputProcessQuickAccessItems@@0JA /
//   ?ButtonIndex@CInputProcessQuickAccessItems@@0JA (Ego_d PUB32 data names, one PDB; the landed ProcessInput 0x0068E510 binds the same two).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_CINPUTPROCESSQUICKACCESSITEMS_UPDATE
#define FABLE_RETAIL_CINPUTPROCESSQUICKACCESSITEMS_PROCESS_PASS26
#include "fable_compiler.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessGameBase.h"
class CInputEvent;
#include "engine/CInputProcessQuickAccessItems.h"

void CInputProcessQuickAccessItems::Cleanup()
{
    if (MyPlayer->HasMode(PLAYER_MODE_CHARGE_QUICK_ACCESS) && ItemIndex != -1) {
        CancelQuickAccessCharge();
        ItemIndex = -1;
        ButtonIndex = -1;
    }
}
