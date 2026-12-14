// CGameScriptInterface::MiniMapAddMarker(const CScriptThing& thing, const CCharString& symbol) const -- when the script thing is valid and the symbol has a positive id (0x006E77F0), add a mini-map marker for its thing with that id (CMiniMapDisplay::AddMarker @ 0x0082A890 on the game UI's display @ 0x00437CE0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00891F50, length 70 bytes.
// Callees: the script thing validated through its virtual slot 75 (+0x12c), the thing fetched through slot 11 (+0x2c), the symbol id lookup @ 0x006E77F0 (labelled LTextSystem::GetIDFromSymbol; `this` unused), CGameUI::GetMiniMap @ 0x00437CE0 (label propagated) on the singleton @ 0x013B8790, CMiniMapDisplay::AddMarker @ 0x0082A890. Shape: the script thing in esi, the interface in edi reused for the id (`jle` on it), the thing fetched into a local before the id is pushed, `ret 8`.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0082A890 ?AddMarker@CMiniMapDisplay@@QAEXABVCThing@@J@Z (was ?AddMarker@CMiniMapDisplay_Retail@@QAEXPAUCThing_Retail@@J@Z)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00891f50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MiniMapAddMarker@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CMINIMAPDISPLAY_ADDMARKER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GETMINIMAP
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CPlayerGui.h"
#include "engine/CMiniMapDisplay.h"

void CGameScriptInterface::MiniMapAddMarker(const CScriptThing& thing, const CCharString& symbol) const
{
    if (thing.IsAlive()) {
        long id = GetScriptSpriteBySymbol(symbol);
        if (id > 0) {
            CThing* target = thing.GetPThing();
            CPlayerGui::Get().GetMiniMap().AddMarker(*target, id);
        }
    }
}
