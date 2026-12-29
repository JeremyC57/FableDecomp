// CTCInventoryStats::OnItemSelected(long, bool& handled) -- the stats screen takes no item selection: clears the caller's flag
// Leaf: ?OnItemSelected@CTCInventoryStats@@UAEXJAA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8797, 10 bytes: `mov eax,[esp+8] ; mov byte [eax],0 ; ret 8` (thiscall, slot 33 of the
//   CTCInventoryStats table 0x01254ADC).
// Port (agent DEF45, 2026-12-07, the 0x005CD2FE destructor's vftable): FableWin.pdb ?OnItemSelected@CTCInventoryStats@@UAEXJAA_N@Z (one PDB;
//   declared in engine/CTCInventoryStats.h); was the made-up free __stdcall _Clear@8.
// Size mode: 0x005D8797 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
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
#include "fable_string.h"
#include "engine/CTCInventoryStats.h"
void CTCInventoryStats::OnItemSelected(long, bool& handled)
{
    handled = false;
}
