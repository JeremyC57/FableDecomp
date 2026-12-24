// CTCInventoryMap::CUIMiniMapMarker::CUIMiniMapMarker(const CUIMiniMapMarker&) -- copy constructor: region, the UI def name (CCharString copy), position, name length, graphic index and angle
// Leaf: ??0CUIMiniMapMarker@CTCInventoryMap@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00612980, length 61 bytes (`ret 4`, returns this). Caller: 0x0061889F.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// The constructor is compiler generated in Ego_r.pdb and FableWin.pdb. Shape: a memberwise copy; the region load precedes the string's address
// set-up and its store follows the push; the five trailing words are copied one register each with integer moves (floats included).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#include <new>
#include "engine/CTCInventoryMap.h"

// Emission helper, not a retail function: the smallest use that makes the compiler write the constructor. With an inline depth of 1 CopyMarker expands
// CopyInto, whose constructor call stays a call; the constructor itself still expands C2DVector's copy constructor, as in retail.
#pragma inline_depth(1)
namespace {
inline void CopyInto(CTCInventoryMap::CUIMiniMapMarker* storage, const CTCInventoryMap::CUIMiniMapMarker& other) { new (storage) CTCInventoryMap::CUIMiniMapMarker(other); }
void CopyMarker(CTCInventoryMap::CUIMiniMapMarker* storage, const CTCInventoryMap::CUIMiniMapMarker& other) { CopyInto(storage, other); }
void (*g_emitMarkerCopyConstructor)(CTCInventoryMap::CUIMiniMapMarker*, const CTCInventoryMap::CUIMiniMapMarker&) = CopyMarker;
}
