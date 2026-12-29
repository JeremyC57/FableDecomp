// CPlayerGui::PrepareForLoad() -- before a load: let every illustrator prepare, reset the guild seal and quest info displays, deactivate the minimap, prepare the subtitles, leave live-GUI mode, and restore the default display flags
// Leaf: ?PrepareForLoad@CPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438460, length 136 bytes.
// Callees: for_each<CDrawBase**, mem_fun_t> @ 0x0043F310 with the CDrawBase::ClearPrimitives vcall thunk @ 0x0043E430,
// the guild seal reset @ 0x0064AE66, CDrawQuestInfo::Clear @ 0x00647319, CDrawMiniMap::SetAsActive(bool) @ 0x00643E2E,
// the subtitle renderer's load preparation @ 0x004933E6, CPlayerGui::ToggleLiveGui @ 0x00438310.
// Layout: engine/CPlayerGui.h declares no PrepareForLoad, nor does engine/CSubtitleRenderer.h; the CPlayerGui model below has the retail offsets.
// Shape: straight-line; the six flag stores are in declaration order of the source (ForcedClosed, ShowTime,
// ShowMoneyBag, ScreenMessagingEnabled, ForceAllowSubtitleToRender, DisplayBottomHalfGUI).
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
#define FABLE_RETAIL_PLAYER_GUI_UNIT
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "fable_string.h"
class CEnginePrimitivePrepareInfo;
#include "engine/NPlayerGui_CDrawGuildSeal.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
namespace NPlayerGui {
class CDrawHealth; class CDrawStamina; class CDrawAbilityButtons; class CDrawQuickAccessIcons; class CDrawMeleeActionButtonEffects;
class CDrawMiniMap { public: void SetAsActive(bool active); };     // 0x00643E2E
}

class CSubtitleRenderer { public:
    void Clear(bool flag);                                  // 0x00492BAB
    void PrepareForLoad();                                  // 0x004933E6 (manifest label propagated)
};

// CPlayerGui in retail layout: the counted draw pointers sit 8 below the Ego_r.pdb offsets (engine/CPlayerGui.h),
// the three ability vectors are 12 bytes, so the flags from DrawGui on sit 0x14 lower, and 0x10 lower from
// HeroCentreUID (8-aligned) on.
class CPlayerGui { public:
    void*                       __vftable;                  // +0x000
    unsigned char               _pad004[0x18 - 0x04];       // World, PlayerManager, InputInterface, Component, Graphics
    CSubtitleRenderer           SubtitleRenderer;           // +0x018
    unsigned char               _pad019[0x140 - 0x19];
    NPlayerGui::CDrawHealth*    PDrawHealth;                // +0x140 (PDB +0x148)
    void*                       PDrawHealth_Info;
    NPlayerGui::CDrawStamina*   PDrawStamina;               // +0x148
    unsigned char               _pad14c[0x160 - 0x14c];
    NPlayerGui::CDrawMiniMap*   PDrawMiniMap;               // +0x160
    unsigned char               _pad164[0x1c8 - 0x164];
    NPlayerGui::CDrawQuestInfo* PDrawQuestInfo;             // +0x1c8
    void*                       PDrawQuestInfo_Info;
    NPlayerGui::CDrawGuildSeal* PDrawGuildSeal;             // +0x1d0
    void*                       PDrawGuildSeal_Info;
    NPlayerGui::CDrawQuickAccessIcons* PDrawQuickAccessIcons;   // +0x1d8
    unsigned char               _pad1dc[0x200 - 0x1dc];
    NPlayerGui::CDrawAbilityButtons* PDrawAbilityButtons;   // +0x200
    unsigned char               _pad204[0x220 - 0x204];
    NPlayerGui::CDrawMeleeActionButtonEffects* PDrawMeleeActionButtonEffects;   // +0x220
    unsigned char               _pad224[0x29c - 0x224];
    bool                        ForcedClosed;               // +0x29c
    bool                        ShowTime;                   // +0x29d
    bool                        ShowMoneyBag;               // +0x29e
    bool                        ShowStatBars;               // +0x29f
    float                       Alpha;                      // +0x2a0
    unsigned char               _pad2a4[4];
    unsigned __int64            HeroCentreUID;              // +0x2a8
    bool                        DrawingSafeAreas;           // +0x2b0
    bool                        DrawingDebugTGA;            // +0x2b1
    unsigned char               _pad2b2[0x2bc - 0x2b2];     // DebugTGATexture
    bool                        ScreenMessagingEnabled;     // +0x2bc
    bool                        ForceAllowSubtitleToRender; // +0x2bd
    bool                        LiveGuiMode;                // +0x2be
    std::vector<NPlayerGui::CDrawBase*> Illustrators;               // +0x2c0
    unsigned char               _pad2cc[0x330 - 0x2cc];     // stat bars, primitive handles, lists, info screens
    bool                        DisplayBottomHalfGUI;       // +0x330
    void ToggleLiveGui();                                   // 0x00438310
    void ClearGui();
    void PrepareForLoad();
};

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
