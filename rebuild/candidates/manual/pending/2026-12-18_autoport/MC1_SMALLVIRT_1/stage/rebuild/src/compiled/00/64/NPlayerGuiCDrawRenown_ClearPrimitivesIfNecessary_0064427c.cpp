// NPlayerGui::CDrawRenown::ClearPrimitivesIfNecessary() -- when the renown display was not drawn this frame, clear the player GUI renown bar's primitive handles
// Leaf: ?ClearPrimitivesIfNecessary@CDrawRenown@NPlayerGui@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064427C, 25 bytes, thiscall, plain `ret` (the bar call is a tail jump).
// Identity: slot 0 of vtable 0x0125A550 (RTTI .?AVCDrawRenown@NPlayerGui@@, the only reference); Ego_r.pdb + FableWin.pdb name sets
//   ?ClearPrimitivesIfNecessary@CDrawRenown@NPlayerGui@@UAEXXZ. The bar is CPlayerGui::PRenown (CCountedPointer<NPlayerGui::CStatBar>, retail
//   +0x2D4), whose slot 1 is CStatBar::ClearPrimitiveHandles. Twin of the landed CDrawMoney row 0x00644263 (PMoney +0x2CC), whose
//   catalog extent ran on into this body (SPLITS.tsv); engine/CPlayerGui.h already names CDrawRenown a friend for this read.
// Shape: the landed sibling's text (size-mode TU, same opt-ins and shared headers).
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_FRIEND_STAT_DRAWERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSUBTITLERENDERER_DTOR
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/NPlayerGui_CStatBar.h"

namespace NPlayerGui {
class CDrawRenown : public CDrawBase {
public:
    virtual void ClearPrimitivesIfNecessary();                           // 0x0064427C
};
}

void NPlayerGui::CDrawRenown::ClearPrimitivesIfNecessary()
{
    if (!Drawing && !PlayerGui->PRenown.IsNull())
        PlayerGui->PRenown->ClearPrimitiveHandles();
}
