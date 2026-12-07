// CTCInventoryStats::CTCInventoryStats(CThing&) -- builds the NInventory::CTCInventoryBase and NHeroInformationScreens::CBase bases, stores
//   both vtables, constructs the CreaturesKilled map and zeroes the mannequin / category / cached-component members
// Leaf: ??0CTCInventoryStats@@QAE@AAVCThing@@@Z
// Port (agent DEF47, 2026-12-07, R45-4): onto engine/CTCInventoryStats.h (opt-in FABLE_RETAIL_CTCINVENTORYSTATS_CTOR) with the landed
//   ~CTCInventoryStats 0x005CD2FE's base set; was the row-local model with the made-up self ??0CTCInventoryStats@@QAE@PAVCThing@@@Z and the
//   made-up binders ??0CCreatureKillMap@@QAE@XZ (0x004533C5) and ??_7CTCInventoryStats@@6BCTCInventoryBase@@@ (0x01254ADC).
// Name: Ego_r.pdb 0x006316DD + FableWin.pdb 0x021A8820 ??0CTCInventoryStats@@QAE@AAVCThing@@@Z (debug\tc_inventory_stats.obj).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CD2A6, 88 bytes, `ret 4`; size-optimised TU.
// Callees: NInventory::CTCInventoryBase::CTCInventoryBase(CThing&) 0x005BFF07, NHeroInformationScreens::CBase::CBase 0x0066E734 (out of line
//   here), map<unsigned long, long>::map() 0x004533C5 (runs/mp; out of line: FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE) for CreaturesKilled +0x134.
// Vftables: 0x01254ADC (??_7CTCInventoryStats@@6BCTCInventoryBase@NInventory@@@, Ego_d carved) and 0x01254AC4 at +0x130.
// Shape: the bases in declaration order, the two vtable stores, the map's constructor, then the plain initialisers in declaration order
//   through one zero register.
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
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYSTATS_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"

CTCInventoryStats::CTCInventoryStats(CThing& thing)
    : NInventory::CTCInventoryBase(thing), pMannequin(0), UseMannequin(false), lastCategoryIdx(0), pTCHeroExperience(0), pTCHeroStats(0)
{
}
