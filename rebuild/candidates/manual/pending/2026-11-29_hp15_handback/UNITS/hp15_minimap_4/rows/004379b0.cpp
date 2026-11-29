// CPlayerGui::OnEventAttack() -- the target-info drawer's OnEventAttack (the forward through PDrawTargetInfo +0x1e8)
// Leaf: ?OnEventAttack@CPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004379B0, 11 bytes (`mov ecx,[ecx+d] ; jmp`). Names: Ego_r.pdb / FableWin.pdb ?OnEventAttack@CPlayerGui@@QAEXXZ
//   (engine/CPlayerGui.h) and the callee 0x00644587 ?OnEventAttack@CDrawTargetInfo@NPlayerGui@@QAEXXZ (engine/NPlayerGui_CDrawTargetInfo.h).
// HP15 (2026-11-29, HP14 item 3 sub-shapes, RHP12-3): was the flat stand-in T::Run; the class from engine/CPlayerGui.h (_MEMBERS: PDrawTargetInfo +0x1e8).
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
#define FABLE_RETAIL_CPLAYERGUI_HP13_DECLS
#define FABLE_RETAIL_TARGET_INFO_PASS30
#define FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_HP15_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawTargetInfo.h"

void CPlayerGui::OnEventAttack()
{
    PDrawTargetInfo->OnEventAttack();
}
