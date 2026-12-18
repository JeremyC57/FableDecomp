// CPlayerGui::Draw2DText(const CEnginePrimitivePrepareInfo&) -- the queued 2D text drawer's Draw (the forward through PDraw2DText +0x238)
// Leaf: ?Draw2DText@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00438000, 11 bytes (`mov ecx,[ecx+238h] ; jmp 0x006541D1`). Names: Ego_r.pdb 0x0044AAC0 / FableWin.pdb
//   0x01A83DC0 ?Draw2DText@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (engine/CPlayerGui.h, P2_PG_1 opt-in; the overload right before
//   the landed Draw2DText(const C2DVector&, ...) 0x00438010 in both PDBs; the landed caller 0x0069E980 binds the spelling) and the callee
//   0x006541D1 ?Draw@CDraw2DText@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (engine/NPlayerGui_CDraw2DText.h).
// P2_PG_1 (2026-12-18): was the flat stand-in ?Run@T@@QAEXXZ (a row-local T with a pad to +0x238); the class from engine/CPlayerGui.h
//   (_MEMBERS: PDraw2DText +0x238), the HP15 0x00437D00 DrawBettingHUD form.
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
#define FABLE_RETAIL_CPLAYERGUI_SELFROWS_P2_PG_1
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"

void CPlayerGui::Draw2DText(const CEnginePrimitivePrepareInfo& info)
{
    PDraw2DText->Draw(info);
}
