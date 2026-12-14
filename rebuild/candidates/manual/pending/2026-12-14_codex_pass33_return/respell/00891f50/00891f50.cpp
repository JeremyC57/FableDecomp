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
