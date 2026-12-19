// NUISystem::CManager::SetDescriptionScrollingToMax -- LF1 link-first respell (group 1)
// Leaf: ?SetDescriptionScrollingToMax@CManager@NUISystem@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041CF1F
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb NUISystem::CManager accessor; Ego_r order and spacing match retail 0x0041CD89 / 0x0041CF1F..0x0041CF40 (setter/getter pairs on m_pDefinitionManager +0x64 and the description-scrolling members); landed callers bind these spellings.
//   Was the stand-in `Set` (made-up T view).
#define FABLE_RETAIL_CMANAGER_DESCRIPTIONSCROLLING
#include "engine/NUISystem_CManager.h"
void NUISystem::CManager::SetDescriptionScrollingToMax(bool b)
{
    DescriptionScrollingToMax = b;
}
