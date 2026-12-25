// NPlayerGui::CStatBase::CStatBase(const CPlayerGuiDef&) -- stat-bar base constructor: stores the GUI def, clears the value/max/fade state, sets the GUI
//   mode to 1 and constructs the two empty handle/effect vectors.
// Leaf: ??0CStatBase@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064CC11, 84 bytes. No callees. Vtable 0x0125A4E4 (NPlayerGui::CStatBase).
// Layout: PDB CStatBase (Ego_r 0x50) with retail's 12-byte vectors (retail 0x48): GuiDef +0x4, ValueInitialised +0x8, CurrentValue..OldRecentMaxValue
//   +0xC..+0x1C (floats), FrameCurrentValueLastMoved +0x20, FrameFullyOpenedOn +0x24, GuiMode +0x28, FadeInTimer +0x2C, PrimitiveHandles +0x30, Effects
//   +0x3C.
// Shape: an odd-address /Os constructor (the derived CStatBar constructor 0x0065431D calls it): under #pragma optimize("s", on) every float zero is
//   `fldz ; fstp` while the integer zeros share ecx; the vectors are member objects with inline constructors zeroing their three words.
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#include "engine/CPlayerGuiDef.h"
#include "engine/CFontManager.h"
#include "engine/NPlayerGui_CStatBar.h"
#pragma optimize("s", on)
#pragma auto_inline(off)
namespace NPlayerGui {
CStatBase::CStatBase(const CPlayerGuiDef& def)
    : GuiDef(def), ValueInitialised(false), CurrentValue(0.0f), OldValue(0.0f), LastOldValue(0.0f),
      RecentMaxValue(0.0f), OldRecentMaxValue(0.0f), FrameCurrentValueLastMoved(0), FrameFullyOpenedOn(0),
      GuiMode((EPlayerGuiMode)1), FadeInTimer(0.0f)
{
}
#pragma auto_inline(on)

// 0x0065431D, the constructor of CStatBar; it stands in this file because VC7.1 keeps the argument in edx over the call above only
// when it knows the base constructor's code
CStatBar::CStatBar(const CPlayerGuiDef& def)
    : CStatBase(def), GraphicFrame(0), OldGraphicFrame(0), GraphicIndex(0), BorderGraphicIndex(0), EffectIndex(0), OldEffectIndex(0),
      FontBank(*PFontManager->GetFont(def.StatBarsFontName))
{
    PrimitiveHandles.resize(5);
    Effects.resize(1);
}
}
