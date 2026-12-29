// void DisableVTuneCollection(void)
// Leaf: ?DisableVTuneCollection@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D81E0, length 17 bytes.
// Callees: none. The flag is the global byte at 0x013964A8. The chunk label "CDrawMouseCursor::Draw" is propagated over three unrelated bodies
// (this one, 0x006571D0 and 0x00CB2EE0); this body takes no arguments (`ret`), reads and clears a global, and sits in the 0x009Dxxxx engine
// module between two static-initialiser destructors. Shape: `mov al,[flag] ; test al,al ; je ; mov byte ptr [flag],0`.
// Name: descriptive, the one that the landed caller 0x00402510 uses; no PDB name set holds this function (see descriptive_names.tsv).
extern bool g_pendingFlag_013964a8;                // 0x013964A8

void __fastcall DisableVTuneCollection()
{
    if (g_pendingFlag_013964a8)
        g_pendingFlag_013964a8 = false;
}
