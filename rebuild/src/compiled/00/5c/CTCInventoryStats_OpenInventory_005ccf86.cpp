// CTCInventoryStats::OpenInventory() -- opens the base inventory, then sets the animation render box from the inventory def's mesh-area corners
// Leaf: ?OpenInventory@CTCInventoryStats@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CCF86, 118 bytes; frame-pointer size TU. Calls NInventory::CTCInventoryBase::OpenInventory 0x005BD4EA
//   qualified, copies GetPDef() twice (two inline counted copies, `inc [def+4]`), builds the C2DBoxF from +0xA4 / +0xAC in the frame and
//   calls SetInventoryAnimRenderBox 0x005BC58F; releases both copies.
// Port (agent DEF45, 2026-12-07, the 0x005CD2FE destructor's vftable, slot 30): onto engine/CTCInventoryStats.h (the complete-method
//   NInventory_CTCInventoryBase.h set with GetPDef inline) and the 0x0058578B corners form (C2DBoxF _CORNERS_FORCEINLINE; CInventoryDef
//   MeshAreaTLPos / MeshAreaBRPos). Was the row-local model ?OpenInventory@CTCInventoryStats@@QAEXXZ calling the stand-in base
//   ?OpenInventory@CTCInventoryBase_Stats@@QAEXXZ (T3 nf302's 0x005CCF86 binder).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_CORNERS_FORCEINLINE
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CInventoryDef.h"
#include "engine/CTCInventoryStats.h"
void CTCInventoryStats::OpenInventory()
{
    NInventory::CTCInventoryBase::OpenInventory();
    SetInventoryAnimRenderBox(C2DBoxF(GetPDef()->MeshAreaTLPos, GetPDef()->MeshAreaBRPos));
}
