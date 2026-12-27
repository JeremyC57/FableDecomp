// CPlayerGui::RenderUpdateGuiTimers(float dt) -- advance the open/close fade timers of the GUI itself, of the seven stat bars (money, renown, morality, experience, crime, stat updates, auto pickups) and of the quest-info illustrator (plus its secondary fade, forced open while it is showing)
// Leaf: ?RenderUpdateGuiTimers@CPlayerGui@
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Ptr->Data, Count->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004387F0, 406 bytes + padding (`ret 4`). Callees: CPlayerGui::UpdateGuiTimer @ 0x00437500,
// CCharString(const char*, long) @ 0x0099EBF0 / dtor @ 0x0099EAE0, CGameDefinitionManager::Get @ 0x0044C6B0, GetDef<T> @ 0x0043FF30.
// Data: the GUI def pointer @ 0x013B878C, "PLAYER_GUI_PC" @ 0x0123173C. The def's three fade times are Ego_r.pdb members; the
// quest-info illustrator's secondary timer/flag (+0x30/+0x34) are named descriptively, EPlayerGuiMode values other than 1/2 unnamed.
// Layout: retail CPlayerGui view as the landed GetAbilityButton 0x00438990 / UpdateMorality 0x00439F20 (PDB - 8 before the subtitle
// renderer's tail, - 0x14 after it): PDrawQuestInfo +0x1c8, GuiMode +0x294, FadeInTimer +0x298, the stat bars +0x2cc..+0x2fc.
// Shape: the lazily loaded def via CPlayerGui::PeekGuiDef (home 0x00438570) expanded; the two stat-bar times are float locals; the
// quest-info secondary fade passes the address of a local mode forced to 2.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#include "stlport/fable_containers.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CGameDefinitionManager.h"
enum EPlayerGuiMode { GUI_MODE_CLOSED, GUI_MODE_1, GUI_MODE_OPENING, GUI_MODE_CLOSING };
namespace NPlayerGui {
class CStatBase { public:                                          // CStatBase (Ego_r.pdb offsets)
    unsigned char  _pad00[0x28];
    EPlayerGuiMode GuiMode;                                 // +0x28
    float          FadeInTimer;                             // +0x2c
};
class CDrawQuestInfo { public:
    unsigned char  _pad00[0x28];
    EPlayerGuiMode GuiMode;                                 // +0x28
    float          FadeInTimer;                             // +0x2c
    float          SecondaryFadeTimer;                      // +0x30 (descriptive)
    bool           ShowingSecondary;                        // +0x34 (descriptive)
};
}
#include "engine/CCountedPointer.h"
class CPlayerGui { public:                                         // retail-offset view (PDB - 8 / - 0x14)
private:
    static CDefPointer<const CPlayerGuiDef> PGuiDef;       // 0x013B878C
public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef();    // home 0x00438570
    unsigned char _pad000[0x1c8];
    CCountedPointer<NPlayerGui::CDrawQuestInfo> PDrawQuestInfo;   // +0x1c8 (PDB +0x1d0)
    unsigned char _pad1d0[0x294 - 0x1d0];
    EPlayerGuiMode GuiMode;                                 // +0x294 (PDB +0x2a8)
    float          FadeInTimer;                             // +0x298
    unsigned char _pad29c[0x2cc - 0x29c];
    CCountedPointer<NPlayerGui::CStatBase> PMoney;          // +0x2cc
    CCountedPointer<NPlayerGui::CStatBase> PRenown;         // +0x2d4
    CCountedPointer<NPlayerGui::CStatBase> PMorality;       // +0x2dc
    CCountedPointer<NPlayerGui::CStatBase> PExperience;     // +0x2e4
    CCountedPointer<NPlayerGui::CStatBase> PCrime;          // +0x2ec
    CCountedPointer<NPlayerGui::CStatBase> PStatUpdates;    // +0x2f4
    CCountedPointer<NPlayerGui::CStatBase> PAutoPickups;    // +0x2fc
    void UpdateGuiTimer(float dt, float openTime, float closeTime, EPlayerGuiMode* mode, float* timer);   // 0x00437500
    void RenderUpdateGuiTimers(float dt);
};

// ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ (home 0x00438570), expanded here: load the "PLAYER_GUI_PC" definition on the first use.
FABLE_FORCEINLINE const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    if (PGuiDef.IsNull())
        CGameDefinitionManager::Get().GetDef("PLAYER_GUI_PC", &PGuiDef);
    return *PGuiDef;
}

void CPlayerGui::RenderUpdateGuiTimers(float dt)
{
    UpdateGuiTimer(dt, 0.5f, 0.5f, &GuiMode, &FadeInTimer);
    const CPlayerGuiDef& def = PeekGuiDef();
    float openTime = def.SecondsForStatsBarsToAppear;
    float closeTime = def.SecondsForStatsBarsToDisappear;
    UpdateGuiTimer(dt, openTime, closeTime, &PMoney->GuiMode, &PMoney->FadeInTimer);
    UpdateGuiTimer(dt, openTime, closeTime, &PRenown->GuiMode, &PRenown->FadeInTimer);
    UpdateGuiTimer(dt, openTime, closeTime, &PMorality->GuiMode, &PMorality->FadeInTimer);
    UpdateGuiTimer(dt, openTime, closeTime, &PExperience->GuiMode, &PExperience->FadeInTimer);
    UpdateGuiTimer(dt, openTime, closeTime, &PCrime->GuiMode, &PCrime->FadeInTimer);
    UpdateGuiTimer(dt, openTime, closeTime, &PStatUpdates->GuiMode, &PStatUpdates->FadeInTimer);
    UpdateGuiTimer(dt, openTime, closeTime, &PAutoPickups->GuiMode, &PAutoPickups->FadeInTimer);
    if (PDrawQuestInfo->GuiMode != GUI_MODE_1) {
        UpdateGuiTimer(dt, def.QuestInfoSecondsToScroll, def.QuestInfoSecondsToScroll, &PDrawQuestInfo->GuiMode, &PDrawQuestInfo->FadeInTimer);
        if (PDrawQuestInfo->ShowingSecondary) {
            EPlayerGuiMode mode = GUI_MODE_OPENING;
            UpdateGuiTimer(dt, def.QuestInfoSecondsToScroll, def.QuestInfoSecondsToScroll, &mode, &PDrawQuestInfo->SecondaryFadeTimer);
        }
    }
}