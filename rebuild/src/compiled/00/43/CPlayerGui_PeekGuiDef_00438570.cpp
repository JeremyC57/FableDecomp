// CPlayerGui::PeekGuiDef() -- the player GUI definition; loaded by name on first use
// Leaf: ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ
// Name: Ego_r.pdb and FableWin.pdb, public static.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00438570.
// Callees: CCharString(const char*, long) 0x0099EBF0, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDef<CPlayerGuiDef>(name, out)
//   0x0043FF30, ~CCharString 0x0099EAE0. Static: CPlayerGui::PGuiDef 0x013B878C.
// Unit: Ego_r.pdb and FableWin.pdb have PeekGuiDef in player_gui.obj as an ordinary function, and Fable.exe holds it expanded in the three functions below; so they stand in
//   one file with it, and their rows 0x00438770, 0x00438990 and 0x00438A20 are thin rows of this one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CPLAYERGUI_ABILITYBUTTONS_DRAW
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSUBTITLERENDERER_DTOR
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CGameDefinitionManager.h"

const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    if (PGuiDef.IsNull())
        CGameDefinitionManager::Get().GetDef("PLAYER_GUI_PC", &PGuiDef);
    return *PGuiDef;
}

// 0x00438770
namespace NPlayerGui { 
class CScreenMessage {
public:
    void Update();
private:
    CWideString Text;                                       // +0x00
    long        FramesToShowFor;                            // +0x04
    long        NumberOfCharactersShowing;                  // +0x08
    long        LinesInText;                                // +0x0C
};
}
using NPlayerGui::CScreenMessage;

void NPlayerGui::CScreenMessage::Update()
{
    --FramesToShowFor;
    NumberOfCharactersShowing += CPlayerGui::PeekGuiDef().NumberOfCharactersScreenMessageAddsPerFrame;
    long length = Text.GetLength();
    if (NumberOfCharactersShowing < 0)
        NumberOfCharactersShowing = 0;
    else if (NumberOfCharactersShowing > length)
        NumberOfCharactersShowing = length;
}

// 0x00438990
long CPlayerGui::GetAbilityButton(long index)
{
    if (index >= 0 && (unsigned long)index < PeekGuiDef().AbilityButtons.size())
        return AbilityButtons[index];
    return 0;
}

// 0x00438A20
void CPlayerGui::SetAbilityButton(long index, long button)
{
    if (index >= 0 && (unsigned long)index < PeekGuiDef().AbilityButtons.size())
        AbilityButtons[index] = button;
}
