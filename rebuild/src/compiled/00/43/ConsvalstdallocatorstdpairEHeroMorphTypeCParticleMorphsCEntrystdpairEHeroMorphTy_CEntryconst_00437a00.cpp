// CPlayerGui::IsShowingScreenshotMessage() -- the NPC-name drawer's IsShowingScreenshotMessage (the forward through PDrawNPCName +0x248)
// Leaf: ?IsShowingScreenshotMessage@CPlayerGui@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437A00, 11 bytes (`mov ecx,[ecx+d] ; jmp`). Names: Ego_r.pdb / FableWin.pdb ?IsShowingScreenshotMessage@CPlayerGui@@QAE_NXZ
//   (engine/CPlayerGui.h) and the callee 0x00657240 ?IsShowingScreenshotMessage@CDrawNPCName@NPlayerGui@@QAE_NXZ (engine/NPlayerGui_CDrawNPCName.h).
// HP15 (2026-11-29, HP14 item 3 sub-shapes, RHP12-3): was the flat stand-in Forward_IsShowingScreenshotMessage_via0x248; the class from engine/CPlayerGui.h (_MEMBERS: PDrawNPCName +0x248).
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
#define FABLE_RETAIL_CPLAYERGUI_SCREENSHOTMESSAGE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_HP15_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawNPCName.h"

bool CPlayerGui::IsShowingScreenshotMessage()
{
    return PDrawNPCName->IsShowingScreenshotMessage();
}
