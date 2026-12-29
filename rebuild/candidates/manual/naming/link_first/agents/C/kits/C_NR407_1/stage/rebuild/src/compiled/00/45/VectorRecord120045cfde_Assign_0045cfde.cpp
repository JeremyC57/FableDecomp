// std::vector<std::pair<unsigned long, CSoundPair> >::operator=(const vector&) -- the assignment of a vector
// Leaf: ??4?$vector@U?$pair@KVCSoundPair@@@std@@V?$allocator@U?$pair@KVCSoundPair@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045CFDE.
// Flags: /O1 /Oy-
// Identity: CSoundMap::operator= 0x0045CFAD calls it (0x0045CFB7) for SoundMap, a CVectorMap<unsigned long, CSoundPair>; the element has 12 bytes (key, FirstSound, LastSound).
// Name: FableWin.pdb (one PDB).
// Callees: _M_allocate_and_copy 0x0045D125, _M_clear 0x0045D175.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL   // 0x0045D125
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL   // 0x0045D175
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundPair.h"
typedef std::pair<unsigned long, CSoundPair> TValue;
template std::vector<TValue>& std::vector<TValue>::operator=(const std::vector<TValue>&);
