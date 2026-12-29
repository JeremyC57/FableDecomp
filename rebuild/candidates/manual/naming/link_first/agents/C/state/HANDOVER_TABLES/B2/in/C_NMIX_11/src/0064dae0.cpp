// NPlayerGui::CStatBar::AddChangeText(const CRGBColour&, const CWideString&, long, bool) -- pushes a new floating change text onto the bar's list, starting at one of the GUI's two change-text anchor positions chosen by the flag
// Leaf: ?AddChangeText@CStatBar@NPlayerGui@@QAEXABVCRGBColour@@ABVCWideString@@J_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064DAE0, 75 bytes. Callees: CChangeText::CChangeText(const C2DVector&,
// const CRGBColour&, const CWideString&, long, bool) @ 0x00654F80 (0x24-byte record: two copies of the start position,
// the text at +0x10, the value, the colour, the flag, a zeroed float), the list's push_back(const CChangeText&) @
// 0x006567EC (landed), and CWideString::~CWideString @ 0x0099B510 (the temporary's only non-trivial member).
// Layout: CStatBar's owner pointer at +0x4 (its two C2DVector anchors at +0x4CC and +0x4D4) and the change-text list
// at +0x64.
// Shape: frame pointer + `leave` with pass-through argument pushes = #pragma optimize("y", off) + ("s", on). The anchor
// choice is an if/else of two whole push_back statements: the size optimiser cross-jumps their identical tails, so
// only `push flag ; add eax,anchor` stays in each arm and the false arm's flag folds to `push 0` (a ternary anchor
// argument pushes the flag once after the join, 73 v 75).
// The CChangeText temporary lives in the 0x24-byte frame and dies through its inline destructor (~CWideString only).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXTS
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
namespace NPlayerGui {
void CStatBar::AddChangeText(const CRGBColour& colour, const CWideString& text, long value, bool start_to_end)
{
    if (start_to_end)
        ChangeTexts.push_back(CChangeText(GuiDef.MoneyChangeStartOffset, colour, text, value, start_to_end));
    else
        ChangeTexts.push_back(CChangeText(GuiDef.MoneyChangeEndOffset, colour, text, value, start_to_end));
}
}
