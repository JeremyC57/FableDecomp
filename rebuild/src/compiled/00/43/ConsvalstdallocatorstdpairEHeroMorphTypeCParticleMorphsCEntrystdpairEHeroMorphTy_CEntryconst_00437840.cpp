// CPlayerGui::IsMiniMapFinishedClosing() const -- the minimap drawer's IsFinishedClosing (the forward through PDrawMiniMap +0x160)
// Leaf: ?IsMiniMapFinishedClosing@CPlayerGui@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437840. Names: Ego_r.pdb / FableWin.pdb ?IsMiniMapFinishedClosing@CPlayerGui@@QBE_NXZ (declared under
//   engine/CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_MINIMAPREGIONLOAD) and the callee 0x006441BE ?IsFinishedClosing@CDrawMiniMap@NPlayerGui@@QBE_NXZ (engine/CDrawMiniMap.h HP13_DECLS).
// HP14 (2026-11-29, item 3, RHP12-3): was the flat stand-in T::Run -> Sub::Run_006441be; the class from engine/CPlayerGui.h (_MEMBERS: PDrawMiniMap +0x160).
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP13_DECLS
#define FABLE_RETAIL_CPLAYERGUI_MINIMAPREGIONLOAD
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CDrawMiniMap.h"

bool CPlayerGui::IsMiniMapFinishedClosing() const
{
    return PDrawMiniMap->IsFinishedClosing();
}
