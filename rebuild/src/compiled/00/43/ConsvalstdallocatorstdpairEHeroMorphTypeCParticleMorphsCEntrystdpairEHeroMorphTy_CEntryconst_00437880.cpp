// CPlayerGui::GetMiniMapRingAlpha() const -- the minimap drawer's GetRingAlpha (the forward through PDrawMiniMap +0x160)
// Leaf: ?GetMiniMapRingAlpha@CPlayerGui@@QBEEXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437880. Names: Ego_r.pdb / FableWin.pdb ?GetMiniMapRingAlpha@CPlayerGui@@QBEEXZ (bound by 0x0064CA15;
//   declared under engine/CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_HP13_DECLS) and the callee 0x00643E52 ?GetRingAlpha@CDrawMiniMap@NPlayerGui@@QBEEXZ
//   (engine/CDrawMiniMap.h FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP13_DECLS).
// HP13 (2026-11-29, RHP12-3): was the flat stand-in T::Run -> Sub::Run_00643e52; the class from engine/CPlayerGui.h (_MEMBERS: PDrawMiniMap +0x160).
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
#define FABLE_RETAIL_CPLAYERGUI_HP13_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CDrawMiniMap.h"

unsigned char CPlayerGui::GetMiniMapRingAlpha() const
{
    return PDrawMiniMap->GetRingAlpha();
}
