// Leaf: ?SetMeshBank@CTCGraphicAppearance@NGraphicAppearance@@SIXAAVCMeshDataBank@@@Z
// NGraphicAppearance::CTCGraphicAppearance::SetMeshBank(CMeshDataBank& bank) -- static: stores the mesh bank every appearance reads
//   (PMeshBank, 0x013B8A04; read by GetDummyObject 0x004C08C0).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BBFD0, 7 bytes, static __fastcall (bank in ecx): `mov [013B8A04h],ecx ; ret`.
// Name: Ego_r.pdb ?SetMeshBank@CTCGraphicAppearance@NGraphicAppearance@@SIXAAVCMeshDataBank@@@Z (engine/NGraphicAppearance_CTCGraphicAppearance.h,
//   opt-in FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BANKS); was the free stand-in fn_004bbfd0 storing g_thingmgr.
// Globals: PMeshBank 0x013B8A04 (?PMeshBank@CTCGraphicAppearance@NGraphicAppearance@@1PAVCMeshDataBank@@A, Ego_r.pdb).
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BANKS
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

void FABLE_FASTCALL NGraphicAppearance::CTCGraphicAppearance::SetMeshBank(CMeshDataBank& bank)
{
    PMeshBank = &bank;
}
