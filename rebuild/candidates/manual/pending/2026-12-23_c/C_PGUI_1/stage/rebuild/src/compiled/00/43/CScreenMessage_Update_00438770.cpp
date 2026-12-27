// CScreenMessage::Update() -- per-frame tick: one frame less to show, reveal the GUI def's characters-per-frame more characters, clamped to [0, text length]
// Leaf: ?Update@CScreenMessage@NPlayerGui@@QAEXXZ
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438770, length 117 bytes (+11 int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("PLAYER_GUI_PC" @ 0x0123173C),
// CGameDefinitionManager::Get @ 0x0044C6B0, CDefinitionManager::GetDef<T> @ 0x0043FF30, ~CCharString @ 0x0099EAE0,
// CWideString::GetLength @ 0x0099B220. Global: the GUI def pointer @ 0x013B878C (lazily loaded), whose +0x90C is the
// number of characters revealed per frame (Ego_r.pdb CPlayerGuiDef::NumberOfCharactersScreenMessageAddsPerFrame).
// Shape: the lazy def load is CPlayerGui::PeekGuiDef expanded, as in CPlayerGui::GetAbilityButton (0x00438990); the
// sum is stored before the length call; the clamp is `if (n < 0) n = 0; else if (n > len) n = len;`.
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
