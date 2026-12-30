// Leaf: ??0CFileLargeThemePalette@@QAE@XZ
// CFileLargeThemePalette::CFileLargeThemePalette() (Ego_r.pdb, FableWin.pdb): 256 entries, each with index 0 and an empty name.
// Naming (R1, 2026-12-24): the self was ?SetAllPolys@CLayer@@QAEPAU1@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0050EE40, length 52 bytes.
#include <string.h>
#pragma intrinsic(memset)
class CFileLargeThemePaletteEntry { public:        // Ego_r.pdb, 132 bytes
    CFileLargeThemePaletteEntry() { ThemePaletteThemeDefIndex = 0; memset(ThemePaletteEntryName, 0, sizeof(ThemePaletteEntryName)); }
    char ThemePaletteEntryName[128];
    long ThemePaletteThemeDefIndex;
};
class CFileLargeThemePalette {
    CFileLargeThemePaletteEntry FileThemePaletteEntry[256];
public:
    CFileLargeThemePalette();
};
CFileLargeThemePalette::CFileLargeThemePalette()
{
}
