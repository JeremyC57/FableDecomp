// CPersistContext::TransferVector<CTCInventoryMap::CUIMiniMapMarker>(const char* name, std::vector<CTCInventoryMap::CUIMiniMapMarker>& value) -- persist one vector member ("MiniMapMarkers"): CRC-check the key, then by mode text load / text save / binary load / binary save / reset to empty
// Leaf: ??$TransferVector@VCUIMiniMapMarker@CTCInventoryMap@@@CPersistContext@@QAEXPBDAAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619710 (the switch table follows the code), `ret 8`. Called from CTCInventoryMap serialise (0x00606300) with the key "MiniMapMarkers".
// Callees: CPersistContext::CheckCRC 0x00404500, CPersistContext::TransferVectorLoadText 0x009BB110 and TransferVectorSaveText
//   0x009BAC80 (both take the CPersistContext_TransferableVector<T> wrapper, vtable 0x01257164), GFSerialiseVectorBinaryIn<T>
//   0x006194A0 and GFSerialiseVectorBinaryOut<T> 0x00614620 (both `__fastcall` stream, vector), and for the reset mode
//   the inline `clear()` calling the out-of-line `erase(begin(), end())` (0x00616D50, result dropped).
// Shape: the persist mode (CPersistContext +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset) is a
//   closed enum, so the switch ends in `default: __assume(0)` and VC7.1 emits the bare `jmp [eax*4+table]` with no range
//   check; VC7.1 lays the case bodies out in source order, and retail has them 4,3,2,1,0, so the source lists them in that
//   order. The 8-byte frame is the {vtable, vector*} wrapper shared by the two text arms; the key stays in edi from the
//   CheckCRC push. CPersistContext layout from Ego_r.pdb (0x2C bytes): UseDefaults +0x14, Mode +0x18, PLoadStream +0x24,
//   PSaveStream +0x28. The element type comes from the PDB member that owns the key where one exists.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONINFO_CTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
#include "engine/CTCInventoryMap.h"

template <> CTCInventoryMap::CUIMiniMapMarker* std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::erase(CTCInventoryMap::CUIMiniMapMarker* first, CTCInventoryMap::CUIMiniMapMarker* last);   // 0x00616D50: out of line (declared, not defined)
template void CPersistContext::TransferVector<CTCInventoryMap::CUIMiniMapMarker>(const char* name, std::vector<CTCInventoryMap::CUIMiniMapMarker>& value);
