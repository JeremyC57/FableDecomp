// public: std::vector<std::pair<unsigned long, CSoundPair>, std::allocator<std::pair<unsigned long, CSoundPair>>> & __thiscall std::vector<std::pair<unsigned long, CSoundPair>, std::allocator<std::pair<unsigned long, CSoundPair>>>::operator=(std::vector<std::pair<unsigned long, CSoundPair>, std::alloc
// Leaf: ??4?$vector@U?$pair@KVCSoundPair@@@std@@V?$allocator@U?$pair@KVCSoundPair@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045CFDE.
// Flags: /O1 /Oy-
// Layout: retail 0045cfde reads vector pointers at +0,+4,+8; signed pointer differences divide by 12. Element identity remains uncertain.
// Name: as in the PDB name sets; the class is the one of the shared header.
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
