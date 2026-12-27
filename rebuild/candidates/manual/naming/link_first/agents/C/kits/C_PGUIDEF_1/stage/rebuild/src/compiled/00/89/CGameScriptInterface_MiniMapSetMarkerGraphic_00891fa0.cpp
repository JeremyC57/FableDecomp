// CGameScriptInterface::MiniMapSetMarkerGraphic(const CScriptThing& thing, const CCharString& symbol) const -- when the script thing is valid and the symbol has a positive id (0x006E77F0), set the mini-map marker graphic of its thing to that id (CMiniMapDisplay::SetMarkerGraphic @ 0x0082A340 on the player GUI's mini-map, 0x00437CE0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00891FA0, length 70 bytes.
// Callees: the script thing validated through its virtual slot 75 (+0x12c), the thing fetched through slot 11 (+0x2c), the symbol id lookup @ 0x006E77F0 (labelled LTextSystem::GetIDFromSymbol; `this` unused), CPlayerGui::GetMiniMap @ 0x00437CE0 on the singleton @ 0x013B8790, CMiniMapDisplay::SetMarkerGraphic @ 0x0082A340. Shape: the script thing in esi, the interface in edi reused for the id (`jle` on it), the thing fetched into a local before the id is pushed, `ret 8`.
// Leaf: ?MiniMapSetMarkerGraphic@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z
// C_PGUIDEF_1: on the shared headers; CPlayerGui is reached through its singleton (PClass 0x013B8790), the row-local thing, mini-map and GUI models are gone. Bytes unchanged.
#define FABLE_RETAIL_CPLAYERGUI_HPORT_00437CE0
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
#define FABLE_RETAIL_CPLAYERGUI_ISOPEN_PASS26
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_SETMARKERGRAPHIC
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CMiniMapDisplay.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::MiniMapSetMarkerGraphic(const CScriptThing& thing, const CCharString& symbol) const
{
    if (thing.IsAlive()) {
        long id = GetScriptSpriteBySymbol(symbol);
        if (id > 0) {
            CThing* marked = thing.GetPThing();
            CPlayerGui::Get().GetMiniMap().SetMarkerGraphic(*marked, id);
        }
    }
}
