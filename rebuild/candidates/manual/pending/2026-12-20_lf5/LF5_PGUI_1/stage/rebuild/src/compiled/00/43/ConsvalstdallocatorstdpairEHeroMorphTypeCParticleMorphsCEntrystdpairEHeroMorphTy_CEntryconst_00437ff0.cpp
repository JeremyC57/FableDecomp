// CPlayerGui::ClearTargetingHighlight() -- forwards to the highlighting / targeting cursor drawer (PDrawHighlightingTargetingCursor +0x1f0)
// Leaf: ?ClearTargetingHighlight@CPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437FF0: `mov ecx,[ecx+1F0h] ; jmp 0x00646709` (NPlayerGui::CDrawHighlightingTargetingCursor::Clear).
// Name evidence: Ego_r.pdb 0x0044AAB0 + FableWin.pdb 0x01A83D90 ?ClearTargetingHighlight@CPlayerGui@@QAEXXZ; retail symbol map tier P1 (ref).
//   Was the shared made-up stand-in `?Run@T@@QAEXXZ` (group-1 collision). Form: the landed sibling forward 0x004378C0.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_LF5_FORWARDS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHIGHLIGHTINGTARGETINGCURSOR_CLEAR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CThing.h"                      // CIntelligentPointer<CThing> members of the cursor drawer need the complete CThing
#include "engine/NPlayerGui_CDrawHighlightingTargetingCursor.h"

void CPlayerGui::ClearTargetingHighlight()
{
    PDrawHighlightingTargetingCursor->Clear();
}
