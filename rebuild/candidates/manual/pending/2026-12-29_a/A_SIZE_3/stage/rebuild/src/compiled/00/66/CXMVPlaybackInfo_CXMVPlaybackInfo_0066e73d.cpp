// NHeroInformationScreens::CManager::Close() -- close the hero information screens: clear the open flag (+0x34)
// Leaf: ?Close@CManager@NHeroInformationScreens@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066E73D, 5 bytes: `mov byte ptr [ecx+34h],0 ; ret`.
// Identity: Ego_r.pdb S_GPROC32 NHeroInformationScreens::CManager::Close (hero_information_screens_manager.obj, 5 bytes) + FableWin.pdb name
//   set (0x02114280) ?Close@CManager@NHeroInformationScreens@@QAEXXZ (public). Landed callers bind that spelling here: CWorld::PrepareForLoad
//   0x004A0220 (reloc_bindings.tsv) and CWorld::UpdateRegionLoad 0x004A3740 (engine/NHeroInformationScreens_CManager.h _REGIONLOAD). The
//   byte it clears is the one FableWin.pdb's inline IsOpen reads (`mov cl,[eax+34h]`, 0x004A48F3 / 0x006D1032). Was the stand-in
//   C0066e73d::M (catalog label _global::SetMemberConst_0066e73d, propagated across byte-identical setters).
// Header: engine/NHeroInformationScreens_CManager.h with _LAYOUT + _REGIONLOAD (Close declared; Open at +0x34, the member name descriptive:
//   neither PDB gives the layout).
// Size mode: 0x0066E73D is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGIONLOAD
#include "engine/NHeroInformationScreens_CManager.h"

void NHeroInformationScreens::CManager::Close()
{
    Open = false;
}
