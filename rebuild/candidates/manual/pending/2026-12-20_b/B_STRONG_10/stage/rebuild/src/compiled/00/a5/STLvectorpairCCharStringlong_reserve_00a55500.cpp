// std::vector<std::pair<CCharString,float> >::reserve -- STLport 4.6: grow the capacity to n and move the elements
// Leaf: ?reserve@?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A55500, length 151 bytes (+9 int3 pad), `ret 4`.
// Caller: 0x00A50BFE (0x00A50BF0, which reserves the output vector to the size of the CCharString-keyed map at +0x20 /
//   count +0x24 and then copies the map's entries into it). Callees: malloc 0x00BFEA0E, 0x006FB1C0
//   __uninitialized_copy over 8-byte {CCharString, word} elements (an ICF-shared COMDAT, labelled for CFeatDef), 0x006FBE60
//   the vector's out-of-line `_M_clear()` (destroys each string, frees the block).
// Identity: catalogued as `CDefendingCombatantInfo_CCombatWheel_Reallocate` (propagated; CCombatRing is 32 bytes). The
//   element is pair<CCharString, float>: the one caller, 0x00A50BF0, binds this function under that type.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString,float> >::reserve(unsigned int);
