// `return (char*)this->sub + 0x28;` — address arithmetic on a sub-object pointer.
// __fastcall this=ecx, no args.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00605ce0/respell/00437ce0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetMiniMap@CPlayerGui@@QAEAAVCMiniMapDisplay@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_GETMINIMAP_PASS33
#define FABLE_RETAIL_CPLAYERGUI_GETMINIMAP
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPlayerGui.h"
#include "engine/CDrawMiniMap.h"

CMiniMapDisplay& CPlayerGui::GetMiniMap()
{
    return PDrawMiniMap->GetMiniMap();
}
