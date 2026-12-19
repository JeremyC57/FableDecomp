// CTCBuyableHouse::GetIsInitiallyEmpty() const -- whether the house's definition marks it as initially empty (PDef->InitiallyEmpty)
// Leaf: ?GetIsInitiallyEmpty@CTCBuyableHouse@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF890, 7 bytes (`mov eax,[ecx+0Ch] ; mov al,[eax+26h] ; ret`).
// Name (CX1 link-first, 2026-12-19): Ego_r.pdb 0x006F7A30 + FableWin.pdb 0x024B30A0 ?GetIsInitiallyEmpty@CTCBuyableHouse@@QBE_NXZ; the
//   only CTCBuyableHouse member in either PDB that reads CBuyableHouseDef::InitiallyEmpty (+0x26, engine/CBuyableHouseDef.h) through
//   PDef (+0x0C). Its caller 0x0072F9E0 calls it on the buyable-house component of the home and the work building.
//   Now the member on the shared engine/CTCBuyableHouse.h (FABLE_RETAIL_CTCBUYABLEHOUSE_GETISINITIALLYEMPTY, declaration only).
//   Was a row-local virtual of a made-up shot-definition view (a propagated label), a spelling two other rows also defined.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_GETISINITIALLYEMPTY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CBuyableHouseDef.h"
#include "engine/CTCBuyableHouse.h"

bool CTCBuyableHouse::GetIsInitiallyEmpty() const
{
    return PDef->InitiallyEmpty;
}
