// CVectorMap<long, C3DMeshVolume>::Insert(const long& key, const C3DMeshVolume& value) -- append the pair (key, value) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@JVC3DMeshVolume@@V?$CKeyPairCompareLess@JVC3DMeshVolume@@@@@@QAEXABJABVC3DMeshVolume@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A737B0, 144 bytes, thiscall, `ret 8`.
// Identity: FableWin.pdb ?Insert@?$CVectorMap@JVC3DMeshVolume@@V?$CKeyPairCompareLess@JVC3DMeshVolume@@@@@@QAEXABJABVC3DMeshVolume@@@Z; it
//   builds the 16-byte pair, calls the push_back 0x00A734D0 of the vector at +0 and sets the byte at +0x0D, the map's Dirty.
// Callees: CCharString's copy constructor 0x0099EC30 and destructor 0x0099EAE0, push_back 0x00A734D0, operator delete 0x00BFE9BC.
// Text: the shared CVectorMap and C3DMeshVolume headers; /Gr as the vector's members.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/C3DMeshVolume.h"

template void CVectorMap<long, C3DMeshVolume, CKeyPairCompareLess<long, C3DMeshVolume> >::Insert(const long& key, const C3DMeshVolume& value);
