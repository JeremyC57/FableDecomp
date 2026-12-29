// CPlayerGui::PrepareForLoad() -- before a load: let every illustrator prepare, reset the guild seal and quest info displays, deactivate the minimap, prepare the subtitles, leave live-GUI mode, and restore the default display flags
// Leaf: ?PrepareForLoad@CPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438460, length 136 bytes.
// Callees: for_each<CDrawBase**, mem_fun_t> @ 0x0043F310 with the CDrawBase::ClearPrimitives vcall thunk @ 0x0043E430,
// the guild seal reset @ 0x0064AE66, CDrawQuestInfo::Clear @ 0x00647319, CDrawMiniMap::SetAsActive(bool) @ 0x00643E2E,
// the subtitle renderer's load preparation @ 0x004933E6, CPlayerGui::ToggleLiveGui @ 0x00438310.
// Layout: engine/CPlayerGui.h (retail offsets under FABLE_RETAIL_CPLAYERGUI_MEMBERS).
// Shape: straight-line; the six flag stores are in declaration order of the source (ForcedClosed, ShowTime,
// ShowMoneyBag, ScreenMessagingEnabled, ForceAllowSubtitleToRender, DisplayBottomHalfGUI).
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_PLAYER_GUI_UNIT
#define FABLE_RETAIL_CPLAYERGUI_TOGGLE_LIVE_PASS26
#define FABLE_RETAIL_CPLAYERGUI_PREPAREFORLOAD_DECL
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_PREPAREFORLOAD_DECL
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_SETASACTIVE_DECL
#include "engine/NPlayerGui_CCrimeStatBar.h"
#include "engine/CEnginePrimitive2DSprite.h"
class CEnginePrimitivePrepareInfo;
#include "engine/NPlayerGui_CDrawGuildSeal.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CDrawMiniMap.h"
#include "stlport/fable_algorithm.h"

void CPlayerGui::PrepareForLoad()
{
    std::for_each(Illustrators.begin(), Illustrators.end(), std::mem_fun(&NPlayerGui::CDrawBase::ClearPrimitives));
    PDrawGuildSeal->ClearMessages();
    PDrawQuestInfo->Clear();
    PDrawMiniMap->SetAsActive(true);
    SubtitleRenderer.PrepareForLoad();
    if (LiveGuiMode)
        ToggleLiveGui();
    ForcedClosed = false;
    ShowTime = true;
    ShowMoneyBag = false;
    ScreenMessagingEnabled = true;
    ForceAllowSubtitleToRender = false;
    DisplayBottomHalfGUI = true;
}
