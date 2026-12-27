// CPlayerGui::Update(bool paused) -- per-frame GUI tick: react to a DrawGui toggle (open/close the GUI mode, clearing the GUI on close), update the hero-information screens and subtitles, and when not paused the stat bars and per-frame illustrators; then drop expired script screen texts and age the screen messages, discarding finished ones and stopping once the def's line budget is filled
// Leaf: ?Update@CPlayerGui@@QAEX_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043A080, length 544 bytes, `ret 4`.
// Callees: CPlayerGui::ClearGui 0x00438230, NHeroInformationScreens::CManager::Update 0x0066E8EE, CSubtitleRenderer::Update
// 0x004930D7, CPlayerGui::UpdateMoney 0x00439BB0 / UpdateRenown 0x00439E00 / UpdateMorality 0x00439F20 / UpdateCrime
// 0x004385F0, CPlayerManager::GetMainPlayer 0x00449970, CBaseIntelligentPointer::GetPItem 0x00A01B50 (the player's
// character pointer +0x34), NPlayerGui::CDrawQuestInfo / CDrawMeleeActionButtonEffects / CDrawPerceivers / CDrawDamage /
// CDrawStatUpdates / CDrawAutoPickups / CDrawGuildSeal / CDrawQuickAccessIcons ::Update (0x0064A32E, 0x0064BE45, 0x0064A1AE,
// 0x00644CE2, 0x0064A060, 0x00643EB1, 0x0065196C, 0x0064D6A8), CWorld::GetFrame 0x0049D870, ~CCharString 0x0099EAE0,
// ~CWideString 0x0099B510, free 0x00BFEA14 (STLport list node release), CScreenMessage::Update 0x00438770, the lazily
// loaded "PLAYER_GUI_PC" def (0x0099EBF0 / 0x0044C6B0 / 0x0043FF30; global 0x013B878C).
// Layout (retail; engine/CPlayerGui.h is the PDB view): the illustrator counted pointers sit 8 below the PDB (narrower
// CSubtitleRenderer, as the landed UpdateRenown 0x00439E00), DrawGui/OldDrawGui/GuiMode/FadeInTimer/ForcedClosed 0x14 below
// (+0x290/+0x291/+0x294/+0x298/+0x29c: three 12-byte vectors before them), ScriptScreenText +0x324, ScreenMessages +0x328
// and PHeroInfoScreensManager +0x32c (4-byte STLport lists, as the landed AddScreenMessage 0x00438AA0). The def's screen
// message budget +0x904 is MaximumNumberOfScreenMessages (Ego_r.pdb); retail compares the number of lines with it.
// Shape: STLport list loops over the sentinel's _M_next with an inline erase (next/prev locals, implicit element dtor,
// free(node)); the player's character is an inline GetPItem accessor on the CPlayer intelligent pointer +0x34.
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
// CPlayerGui::PeekGuiDef (home 0x00438570) as Fable.exe holds it expanded here; without linkage, so that this object defines no second PeekGuiDef.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
