// FullRange(long, long, long, long) -- the source-range callback CPhysicalPlayer::Play installs: every source is always in full range (returns 1.0f)
// Leaf: ?FullRange@@YGMJJJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C271B0, 9 bytes, `fld dword ptr [0x0122DED8]` (1.0f) ; `ret 10h`, `__stdcall`.
// New manifest row (missing-code inventory, kit MC3_CALLBACK_1): no manifest line held it; the landed CPhysicalPlayer::Play 0x00C271F0 passes it to
//   CODA_SetSourceRangeCallback. Name: the spelling the landed caller binds (descriptive: no PDB names it).
float __stdcall FullRange(long, long, long, long)
{
    return 1.0f;
}
