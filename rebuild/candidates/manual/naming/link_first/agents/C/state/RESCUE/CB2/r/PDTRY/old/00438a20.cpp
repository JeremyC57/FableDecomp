// CPlayerGui::SetAbilityButton(long index, long button) -- bind an ability to an ability-button slot (ignored for a slot outside the GUI definition's button table)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438A20, length 126 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CGameDefinitionManager::Get @ 0x0044C6B0,
// CDefinitionManager::GetDef<T>(const CCharString&, CDefPointer<T>*) @ 0x0043FF30 (manifest instantiation label
// propagated), ~CCharString @ 0x0099EAE0. Global: the GUI def pointer @ 0x013B878C; string 0x0123173C "PLAYER_GUI_PC".
// Layout: AbilityButtons (vector<long>) is retail +0x254 (engine/CPlayerGui.h +0x25C less the 8-byte narrower subtitle
// renderer); the def's 0x5c-byte ability table vector is AbilityButtons (+0x7fc, Ego_r.pdb).
// Shape: a lazily loaded def (inline helper), the bound `(unsigned long)index < size()` after a signed `index >= 0`
// test, the size as a pointer difference divided by 0x5c (`imul 0B21642C9h`), the element as `*(begin() + n)`.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CCHARSTRING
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

void CPlayerGui::SetAbilityButton(long index, long button)
{
    if (index >= 0 && (unsigned long)index < PeekGuiDef().AbilityButtons.size())
        AbilityButtons[index] = button;
}