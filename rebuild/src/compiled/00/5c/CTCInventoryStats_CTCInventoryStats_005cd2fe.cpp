// CTCInventoryStats::~CTCInventoryStats() -- kills the stats-screen mannequin if one exists; then CreaturesKilled's tree, the
//   NHeroInformationScreens::CBase subobject (its table restored) and NInventory::CTCInventoryBase (tail jump to its destructor)
// Leaf: ??1CTCInventoryStats@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CD2FE, 65 bytes; size TU. Stores the two vftables 0x01254ADC / 0x01254AC4, null-tests pMannequin
//   (+0x140) for CThing::Kill(false) 0x004C9B80, calls ~_Rb_tree 0x004518E1 (CreaturesKilled +0x134), restores CBase's table 0x0123A3E0 and
//   tail-jumps to ~CTCInventoryBase 0x005C00A0.
// Port (agent DEF45, 2026-12-07, T3 nf303 line 709 (R44-1) / nf334): onto engine/CTCInventoryStats.h, the ~CTCInventoryBase 0x005C00A0
//   complete-method set (NInventory_CTCInventoryBase.h PASS22: the 86-slot base table, OnInitialActivate / IsComponentSerialisable
//   overrides), NHeroInformationScreens_CBase.h _PASS22_DTOR (the inline FableWin ~CBase) and the map's out-of-line ~_Rb_tree
//   (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY; the self of 0x004518E1, respelt in this run). Size TU: the emitted ??_GCTCInventoryStats is
//   then 28 bytes and equal to retail 0x005D88FA (calls this destructor out of line; under /O2 it inlines it, 86 bytes). Was a row-local
//   model binding the made-up ??1CTCInventoryBase_Retail@@ / ??1CCreatureKillMap@@.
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
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"
CTCInventoryStats::~CTCInventoryStats()
{
    if (pMannequin)
        pMannequin->Kill(false);
}
