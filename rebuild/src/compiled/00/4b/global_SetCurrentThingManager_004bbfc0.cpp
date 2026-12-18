// Leaf: ?SetGraphicBank@CTCGraphicAppearance@NGraphicAppearance@@SIXAAVCGraphicDataBank@@@Z
// NGraphicAppearance::CTCGraphicAppearance::SetGraphicBank(CGraphicDataBank& bank) -- static: stores the graphic bank (PGraphicBank, 0x013B8A08).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BBFC0, 7 bytes, static __fastcall (bank in ecx): `mov [013B8A08h],ecx ; ret`.
// Name: Ego_r.pdb ?SetGraphicBank@CTCGraphicAppearance@NGraphicAppearance@@SIXAAVCGraphicDataBank@@@Z (engine/NGraphicAppearance_CTCGraphicAppearance.h,
//   opt-in FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BANKS); was the descriptive SetCurrentThingManager storing g_CurrentThingManager.
// Globals: PGraphicBank 0x013B8A08 (?PGraphicBank@CTCGraphicAppearance@NGraphicAppearance@@1PAVCGraphicDataBank@@A: Ego_d name set only, one PDB;
//   the class's other bank, PMeshBank 0x013B8A04, sits 4 bytes below and is stored the same way by SetMeshBank 0x004BBFD0).
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BANKS
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

void FABLE_FASTCALL NGraphicAppearance::CTCGraphicAppearance::SetGraphicBank(CGraphicDataBank& bank)
{
    PGraphicBank = &bank;
}
