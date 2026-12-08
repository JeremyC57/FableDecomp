// CPlayerGui::OnEventUnsheatheWeapon() -- the target-info drawer's OnEventUnsheatheWeapon (the forward through PDrawTargetInfo +0x1e8)
// Leaf: ?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004379A0, 11 bytes (`mov ecx,[ecx+1e8h] ; jmp 0x00644526`). Names: Ego_r.pdb 0x0044A680 / FableWin.pdb
//   0x01A80740 ?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ (engine/CPlayerGui.h) and the callee 0x00644526
//   ?OnEventUnsheatheWeapon@CDrawTargetInfo@NPlayerGui@@QAEXXZ (Ego_r 0x006875D6 + FableWin 0x020FD5A7; engine/NPlayerGui_CDrawTargetInfo.h).
// T1B4 run p4379a0 (2026-12-08): was the flat stand-in T::Run / Sub::Run_00644526; the class from engine/CPlayerGui.h (_MEMBERS:
//   PDrawTargetInfo +0x1e8), the sibling OnEventAttack 0x004379B0 form.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_ONEVENTUNSHEATHEWEAPON_DECL
#define FABLE_RETAIL_TARGET_INFO_PASS30
#define FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_UNSHEATHE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawTargetInfo.h"

void CPlayerGui::OnEventUnsheatheWeapon()
{
    PDrawTargetInfo->OnEventUnsheatheWeapon();
}
