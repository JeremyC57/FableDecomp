// CScreenMessage::Update() -- per-frame tick: one frame less to show, reveal the GUI def's characters-per-frame more characters, clamped to [0, text length]
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438770, length 117 bytes (+11 int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("PLAYER_GUI_PC" @ 0x0123173C),
// CGameDefinitionManager::Get @ 0x0044C6B0, CDefinitionManager::GetDef<T> @ 0x0043FF30, ~CCharString @ 0x0099EAE0,
// CWideString::GetLength @ 0x0099B220. Global: the GUI def pointer @ 0x013B878C (lazily loaded), whose +0x90C is the
// number of characters revealed per frame (Ego_r.pdb CPlayerGuiDef::NumberOfCharactersScreenMessageAddsPerFrame).
// Shape: the lazy def load is the same inline helper as CPlayerGui::GetAbilityButton (agent153 0x00438990); the
// sum is stored before the length call; the clamp is `if (n < 0) n = 0; else if (n > len) n = len;`.
// Leaf: ?Update@CScreenMessage@NPlayerGui@@QAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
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

// ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ (home 0x00438570), expanded here: load the "PLAYER_GUI_PC" definition on the first use.
FABLE_FORCEINLINE const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    if (PGuiDef.IsNull())
        CGameDefinitionManager::Get().GetDef("PLAYER_GUI_PC", &PGuiDef);
    return *PGuiDef;
}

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
// Naming (NF502 scope route, R499-5): CScreenMessage moved into NPlayerGui from the PDB spelling (was ?Update@CScreenMessage@@QAEXXZ); body unchanged
