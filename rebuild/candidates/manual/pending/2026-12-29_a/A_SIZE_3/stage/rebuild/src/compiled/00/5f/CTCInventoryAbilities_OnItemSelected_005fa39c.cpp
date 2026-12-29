// CTCInventoryAbilities::OnItemSelected(long, bool&) -- the abilities screen's empty override of NInventory::CTCInventoryBase slot 33
// Leaf: ?OnItemSelected@CTCInventoryAbilities@@UAEXJAA_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FA39C, 3 bytes: `ret 8`. Vtable 0x01256AD4 slot 33 (the base slot is _purecall).
// Port (agent DEF38, 2026-12-07, R37-1): onto engine/CTCInventoryAbilities.h (FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS declares the
//   override), with the opt-in set of the landed ctor 0x005F3BCF; was a row-local class with the non-virtual stand-in
//   OnItemSelected(int, int). Name: FableWin.pdb (one PDB) ?OnItemSelected@CTCInventoryAbilities@@UAEXJAA_N@Z.
// Size mode: 0x005FA39C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCINVENTORYABILITIES_BUTTONS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ONSERIALISE
#define FABLE_RETAIL_CTCINVENTORYABILITIES_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_VSLOTS3
#define FABLE_RETAIL_CTCINVENTORYABILITIES_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS
#include "rebuild_abi.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"

void CTCInventoryAbilities::OnItemSelected(long itemDefIndex, bool& handled)
{
}
