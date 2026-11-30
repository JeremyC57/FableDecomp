// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::GetThemeWeight(long themeID) -- the base weight for a negative theme ID, else
// the weight of the matching theme entry, else 0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00886160, 111 bytes (+ int3 padding).
// Callees: none. Float pool: 0x0122DEDC = 0.0f.
// Layout (engine/CEnvironmentThemePriorityStackEntry.h, Ego_r.pdb, 48 bytes asserted): BaseWeight +0, BaseWeightLocked +4, Themes
// (CArray<CThemeWeight>: begin +8, end +0xc) of 12-byte CThemeWeight { long ThemeID; float Weight; bool LockWeight; }.
// Shape: the theme count `(end - begin) / 12` is re-derived each pass (unsigned compare) while the compare walks a
//   strength-reduced pointer; the found arm returns through the begin pointer captured at loop entry
//   (`fld [ebx+ecx*4+4]`, ecx = 3*i): an indexed `Themes[i]` whose base VC keeps from the first load.
// Names (NF554, 2026-11-30): ported onto the engine header (Ego_r.pdb spelling, non-const); was a row-local const stand-in.
// Leaf: ?GetThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEMJ@Z
#include "engine/CEnvironmentThemePriorityStackEntry.h"

float NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::GetThemeWeight(long themeID)
{
    if (themeID < 0)
        return BaseWeight;
    for (unsigned long i = 0; i < Themes.size(); ++i)
        if (Themes[i].ThemeID == themeID)
            return Themes[i].Weight;
    return 0.0f;
}
