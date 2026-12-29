// Leaf: ?ForceToBeNotCentered@CDrawMiniMap@NPlayerGui@@QAEXXZ
// NPlayerGui::CDrawMiniMap::ForceToBeNotCentered() -- close the screen-position fade (the mini-map slides back to its corner).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00643EA2, 15 bytes: `mov byte [ecx+145h],0 ; mov byte [ecx+144h],1 ; ret` =
//   ScreenPosFadeInOut (+0x138, CFadeInFadeOutBase) .Close(): Opening (+0x0D) = false, Closing (+0x0C) = true.
// Name (CX1, link-first group 1): Ego_r.pdb 0x00686D8C + FableWin.pdb 0x020E0BB0 ?ForceToBeNotCentered@CDrawMiniMap@NPlayerGui@@QAEXXZ; the
//   retail run GetRingAlpha 0x00643E52, UpdateMarkers 0x00643E9A, this row, CDrawAutoPickups::Update 0x00643EB1, CDrawQuestInfo::DrawBox
//   0x00643EB2 is the Ego_r run 0x00686D3C, 0x00686D84, 0x00686D8C, 0x00686D96, 0x00686D97. Defines of the same-class row 0x00643DE5.
// Size mode: 0x00643EA2 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_HP26_DECLS
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP26_VIRTUALS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_FORCETOBENOTCENTERED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CDrawMiniMap.h"
namespace NPlayerGui {
void CDrawMiniMap::ForceToBeNotCentered()
{
    ScreenPosFadeInOut.Opening = false;   // CFadeInFadeOutBase::Close(), written out (an inline call leaves an out-of-line copy in this object)
    ScreenPosFadeInOut.Closing = true;
}
}
