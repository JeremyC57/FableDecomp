// NUISystem::CManager::GetDescriptionScrollingToMax -- LF1 link-first respell (unresolved alias)
// Leaf: ?GetDescriptionScrollingToMax@CManager@NUISystem@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041CF2C: `mov al,[ecx+0C8h] ; ret` (DescriptionScrollingToMax).
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x0042D7E2 + FableWin.pdb 0x01B10935 ?GetDescriptionScrollingToMax@CManager@NUISystem@@QAE_NXZ (public);
//   Ego_r order and spacing match retail (Ego_r 0x0042D7D5 / E2 / E9 / F6 = retail 0x0041CF1F / 2C / 33 / 40, the landed setter/getter rows).
//   The landed caller 0x0053EDA0 NUISystem::CScrollingViewport::ScrollChildren is respelt to this name in the same kit (it bound the
//   descriptive IsScrollUnclamped). Was the stand-in CTCInventoryBase_GetCanItemBeQuickAssigned (a byte-identical manifest label).
#define FABLE_RETAIL_CMANAGER_DESCRIPTIONSCROLLING
#include "engine/NUISystem_CManager.h"
bool NUISystem::CManager::GetDescriptionScrollingToMax()
{
    return DescriptionScrollingToMax;
}
