// CPlayerGui::SetAbilityButton(long index, long button) -- bind an ability to an ability-button slot (ignored for a slot outside the GUI definition's button table)
// Leaf: ?SetAbilityButton@CPlayerGui@@QAEXJJ@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438A20, length 126 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CGameDefinitionManager::Get @ 0x0044C6B0,
// CDefinitionManager::GetDef<T>(const CCharString&, CDefPointer<T>*) @ 0x0043FF30 (manifest instantiation label
// propagated), ~CCharString @ 0x0099EAE0. Global: the GUI def pointer @ 0x013B878C; string 0x0123173C "PLAYER_GUI_PC".
// Layout: AbilityButtons (vector<long>) is retail +0x254 (engine/CPlayerGui.h +0x25C less the 8-byte narrower subtitle
// renderer); the def's 0x5c-byte ability table vector is AbilityButtons (+0x7fc, Ego_r.pdb).
// Shape: a lazily loaded def (PeekGuiDef, expanded), the bound `(unsigned long)index < size()` after a signed `index >= 0`
// test, the size as a pointer difference divided by 0x5c (`imul 0B21642C9h`), the element as `*(begin() + n)`.
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
