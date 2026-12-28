// std::vector<CCountedPointer<CEngineSceneGrid> >::resize(size_type n, const value_type& x) -- shorter: erase the tail and destroy it; longer: insert copies of x at the end
// Leaf: ?resize@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@QAEXIABV?$CCountedPointer@VCEngineSceneGrid@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98170, 88 bytes, thiscall, `ret 8`. STLport 4.6 stl/_vector.h.
// The element: CEngineSceneMap::Initialise 0x00B949A0 calls this resize; reserve 0x00B97AF0 has the same element.
// Callees: __copy 0x00B967C0 and __destroy_aux 0x00B96920 (both __fastcall; from the expanded erase) and _M_fill_insert 0x00B97E90, all out of line.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSceneGrid;

template void std::vector<CCountedPointer<CEngineSceneGrid> >::resize(unsigned int, const CCountedPointer<CEngineSceneGrid>&);
