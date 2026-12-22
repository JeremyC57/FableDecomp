// CTCInventoryMap::CUIMiniMapMarker::CUIMiniMapMarker() -- default marker: region 0, empty UI def name, everything else zero
// Leaf: ??0CUIMiniMapMarker@CTCInventoryMap@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA530.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv): FableWin.pdb tc_inventory_map.obj lists the name once, unplaced; the body sits before the
//   CUIRegionInfo-shaped constructors and the CTCInventoryMap methods. 0x00613510 is byte-identical. Ego_r.pdb: the 28-byte layout.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0 with "" 0x0122D70E and -1.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#include <new>
#include "engine/CTCInventoryMap.h"

// The header has the constructor inline (landed rows expand it), so every unit that uses it emits a pick-any copy; retail kept one of them here.
// Emission helper, not a retail function: the smallest use.
namespace {
void ConstructMarker(CTCInventoryMap::CUIMiniMapMarker* storage) { new (storage) CTCInventoryMap::CUIMiniMapMarker; }
void (*g_emitMarkerConstructor)(CTCInventoryMap::CUIMiniMapMarker*) = ConstructMarker;
}
