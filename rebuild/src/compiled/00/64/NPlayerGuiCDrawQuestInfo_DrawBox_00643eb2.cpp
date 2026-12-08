// NPlayerGui::CDrawQuestInfo::DrawBox(const CEnginePrimitivePrepareInfo&, const C2DBoxF&) -- mark the drawer as drawing and draw the quest box's background, grown by a fixed border, on layer 0x4b
// Leaf: ?DrawBox@CDrawQuestInfo@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@@Z
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?DrawBox@CDrawQuestInfo@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@@Z (the prepare info
//   by const reference), the spelling the landed 0x00654438 binds here; engine/NPlayerGui_CDrawQuestInfo.h declares it (FABLE_RETAIL_CDRAWQUESTINFO_DRAWMINIGAMEINFO).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00643EB2, length 97 bytes, `ret 8`, frame-pointer size TU (`leave`).
// Callee (NFB8, 2026-12-08, acctB_b12b8): 0x0048E0A2 is CSubtitleRenderer::DrawBox, FableWin.pdb 0x01A652F6 + Ego_r.pdb name set 0x0049713F
//   ?DrawBox@CSubtitleRenderer@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z
//   (public static __fastcall: info in ecx, the drawer's PrimitiveHandles (+0x1c) in edx, the box and the layer on the stack), declared by
//   engine/CSubtitleRenderer.h (SUBTITLE_DRAW_TEXT_BOX_PASS30). Was a made-up free ?DrawBox@@YIX...PAUCRetailHandleVector@@... over a local
//   handle-vector stand-in.
// Layout: CDrawBase Drawing +0x18 (SetAsDrawing, FableWin.pdb, inline in retail: `mov byte ptr [ecx+18h],1`), PrimitiveHandles +0x1c
//   (engine/NPlayerGui_CDrawBase.h FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES); C2DBoxF TLX/TLY/BRX/BRY (engine/C2DBoxF.h, Ego_r TPI).
// Layer: 0x4b = ENGINE_2D_LAYER_7 (EEngine2DLayer, both PDB enumerator sets).
// Constants: 8.0f @ 0x0125916C, 2.0f @ 0x0122DCDC (float pool).
// Shape: the box is copied into a frame local and grown statement by statement (left -= 8, top -= 8, right += 2, bottom += 8): VC
//   forwards the copied left/bottom words straight into the x87 and copies the other two through edx, keeping the 8.0f on the FPU stack.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBTITLERENDERER_DRAWPREPAREPRIMITIVES
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_INITIALISE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SETASDRAWING
#define FABLE_RETAIL_CDRAWQUESTINFO_DRAWMINIGAMEINFO
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29
#define FABLE_RETAIL_SUBTITLE_DRAW_PREPARE_PASS30
#define FABLE_RETAIL_SUBTITLE_DRAW_TEXT_BOX_PASS30
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

void NPlayerGui::CDrawQuestInfo::DrawBox(const CEnginePrimitivePrepareInfo& info, const C2DBoxF& box)
{
    SetAsDrawing(true);
    C2DBoxF border;
    border.Initialise(box);
    border.TLX -= 8.0f;
    border.TLY -= 8.0f;
    border.BRX += 2.0f;
    border.BRY += 8.0f;
    CSubtitleRenderer::DrawBox(info, PrimitiveHandles, border, ENGINE_2D_LAYER_7);
}
