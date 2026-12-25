// NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::~CQuestInfoElementMiniGameBar() -- remove every extra element this mini-game bar added to
//   the quest-info display, free the extra-element vector, then destroy the base element's primitive-handle vector.
// Leaf: ??1CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A515, length 83 bytes.
// Callees: NPlayerGui::CDrawQuestInfo::RemoveElement(long) @ 0x00647357 on the player GUI's quest-info display (global @ 0x013B8790, +0x1c8), free @
//   0x00BFEA14 (null-checked, `pop ecx`), the out-of-line vector<CEnginePrimitiveHandle> destructor @ 0x00440C40 (tail jump on +0x10). Vtable 0x0125A46C =
//   NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar (rtti-vtables.tsv).
// Shape: a size-optimised TU (unaligned entry, `pop ecx`); the loop compares an unsigned index against `(last - first) >> 2` re-read after every call;
//   the retail vector destructor frees the block when non-null (no clearing stores); the base destructor is inline and its only work is the member
//   vector's destructor -- retail stores no base vtable there.
#define FABLE_RETAIL_QUEST_BAR_DTOR_PASS33
#define FABLE_RETAIL_QUEST_HANDLE_DTOR_PASS33
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CPlayerGui.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementMiniGameBar::~CQuestInfoElementMiniGameBar()
{
    for (unsigned long i = 0; i < ExtraElements.size(); ++i)
        CPlayerGui::Get().GetQuestInfo().RemoveElement(ExtraElements[i]);
}
}
