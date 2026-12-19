// NullAssertHook(const char* message) -- the do-nothing assert hook CSoundSystem installs: ignores the message
// Leaf: ?NullAssertHook@@YIXPBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C089E0, 1 byte, `ret` (`__fastcall`, the message in ecx is unused).
// New manifest row (missing-code inventory, kit MC3_CALLBACK_1): no manifest line held it; the landed CSoundSystem::CSoundSystem 0x00C094A0 stores
//   it in g_pfnAssertHook. Name: the spelling the landed caller binds (descriptive: no PDB names it).
void __fastcall NullAssertHook(const char* message)
{
}
