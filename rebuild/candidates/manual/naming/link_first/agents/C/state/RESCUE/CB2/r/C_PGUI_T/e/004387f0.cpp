// CPlayerGui::RenderUpdateGuiTimers(float dt) -- advance the open/close fade timers of the GUI itself, of the seven stat bars (money, renown, morality, experience, crime, stat updates, auto pickups) and of the quest-info illustrator (plus its secondary fade, forced open while it is showing)
// Leaf: ?RenderUpdateGuiTimers@CPlayerGui@@QAEXM@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Ptr->Data, Count->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004387F0, 406 bytes + padding (`ret 4`). Callees: CPlayerGui::UpdateGuiTimer @ 0x00437500,
// CCharString(const char*, long) @ 0x0099EBF0 / dtor @ 0x0099EAE0, CGameDefinitionManager::Get @ 0x0044C6B0, GetDef<T> @ 0x0043FF30.
// Data: the GUI def pointer @ 0x013B878C, "PLAYER_GUI_PC" @ 0x0123173C. The def's three fade times are Ego_r.pdb members; the
// quest-info illustrator's secondary timer/flag (+0x30/+0x34) are named descriptively, EPlayerGuiMode values other than 1/2 unnamed.
// Layout: retail CPlayerGui view as the landed GetAbilityButton 0x00438990 / UpdateMorality 0x00439F20 (PDB - 8 before the subtitle
// renderer's tail, - 0x14 after it): PDrawQuestInfo +0x1c8, GuiMode +0x294, FadeInTimer +0x298, the stat bars +0x2cc..+0x2fc.
// Shape: the lazily loaded def via CPlayerGui::PeekGuiDef (home 0x00438570) expanded; the two stat-bar times are float locals; the
// quest-info secondary fade passes the address of a local mode forced to 2.
// CPlayerGui::PeekGuiDef (home 0x00438570) as Fable.exe holds it expanded here; without linkage, so that this object defines no second PeekGuiDef.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
