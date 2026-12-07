// CTCInventoryStats::Alloc(CThing&) -- the registered TC factory: new CTCInventoryStats(thing), or null when the allocation fails
// Leaf: ?Alloc@CTCInventoryStats@@SIPAVCTCBase@@AAVCThing@@@Z
// Port (agent DEF47, 2026-12-07, with the ctor 0x005CD2A6): onto engine/CTCInventoryStats.h (opt-in FABLE_RETAIL_CTCINVENTORYSTATS_CTOR);
//   was the generated row-local factory with the made-up self ?CTCInventoryStats_Alloc@@YIPAVCTCInventoryStats@@PAVCThing@@@Z and the
//   made-up ctor binder ??0CTCInventoryStats@@QAE@PAVCThing@@@Z.
// Name: Ego_r.pdb 0x004F13A3 + FableWin.pdb 0x01B9C23A ?Alloc@CTCInventoryStats@@SIPAVCTCBase@@AAVCThing@@@Z (debug\tc_register.obj);
//   the landed CTCBase::RegisterTCs 0x004EE23F already binds it here.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D2FDC, 32 bytes, __fastcall (thing in ecx); size-optimised TU: operator new 0x00BFEA1A of
//   sizeof 0x158, the null test, then the out-of-line constructor.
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
#define FABLE_RETAIL_CTCINVENTORYSTATS_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"

CTCBase* __fastcall CTCInventoryStats::Alloc(CThing& thing)
{
    return new CTCInventoryStats(thing);
}
