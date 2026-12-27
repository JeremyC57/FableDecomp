// Leaf: ?InitialActivate@CPlayerGui@@QAEXXZ
// CPlayerGui::InitialActivate() -- first activation of the player GUI: clear the subtitle renderer and the quest-info illustrator, hide the five stat bars, size the ability- and quick-access-button alpha arrays to the GUI definition's ability-button table (all fully opaque), clear the stat-update illustrator's flag and mark the GUI as drawn
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043A380, length 332 bytes (+ int3 padding), plain `ret`.
// Callees: CSubtitleRenderer::Clear(bool) 0x00492BAB, NPlayerGui::CDrawQuestInfo::Clear 0x00647319, CCharString(const
// char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::
// GetDef<T> 0x0043FF30, vector<float>::resize(n, const float&) 0x00442770. Global: the GUI def pointer 0x013B878C
// ("PLAYER_GUI_PC", 0x0123173C), as the landed CPlayerGui::GetAbilityButton 0x00438990.
// Layout (retail offsets, local view): engine/CPlayerGui.h is the PDB layout and retail sits 8 bytes lower after the
// subtitle renderer (+0x18) and 0x14 lower after the three button vectors (12-byte STLport vectors; the landed
// GetAbilityButton puts AbilityButtons at +0x254): PDrawStatUpdates +0x1A8, PDrawQuestInfo +0x1C8, AbilityButtonsAlpha
// +0x260, QuickAccessButtonsAlpha +0x26C, OldDrawGui +0x291, the stat bars PMoney/PRenown/PMorality/PExperience/PCrime
// +0x2CC/+0x2D4/+0x2DC/+0x2E4/+0x2EC (each bar's Active flag at +8; UpdateMorality/UpdateCrime read +0x2DC/+0x2EC).
// Shape: the lazily loaded def through the landed inline helper; each resize's `1.0f` reference temporary is stored
// before the def test (right-to-left argument evaluation) and the count is the signed `/0x5c` of the def's table.
// CPlayerGui::PeekGuiDef (home 0x00438570) as Fable.exe holds it expanded here; without linkage, so that this object defines no second PeekGuiDef.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
