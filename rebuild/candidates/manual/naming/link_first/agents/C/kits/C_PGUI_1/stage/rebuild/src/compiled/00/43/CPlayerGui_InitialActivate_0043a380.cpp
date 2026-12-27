// Leaf: ?InitialActivate@CPlayerGui@@QAEXXZ
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, public.
// CPlayerGui::InitialActivate() -- first activation of the player GUI: clear the subtitle renderer and the quest-info illustrator, mark the values of the five stat bars as not initialised, size the ability- and quick-access-button alpha arrays to the GUI definition's ability-button table (all fully opaque), clear the stat-update illustrator's flag and mark the GUI as drawn
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043A380, length 332 bytes (+ int3 padding), plain `ret`.
// Callees: CSubtitleRenderer::Clear(bool) 0x00492BAB, NPlayerGui::CDrawQuestInfo::Clear 0x00647319, CCharString(const
// char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::
// GetDef<T> 0x0043FF30, vector<float>::resize(n, const float&) 0x00442770. Global: the GUI def pointer 0x013B878C
// ("PLAYER_GUI_PC", 0x0123173C), as the landed CPlayerGui::GetAbilityButton 0x00438990.
// Layout: engine/CPlayerGui.h (Fable.exe offsets under FABLE_RETAIL_CPLAYERGUI); the flag at +8 of each stat bar is CStatBase::ValueInitialised (Ego_r.pdb).
// Shape: the lazily loaded def through PeekGuiDef, expanded; each resize's `1.0f` reference temporary is stored
// before the def test (right-to-left argument evaluation) and the count is the signed `/0x5c` of the def's table.
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
