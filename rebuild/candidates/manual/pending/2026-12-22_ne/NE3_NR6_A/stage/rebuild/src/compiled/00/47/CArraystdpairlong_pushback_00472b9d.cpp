// std::vector<NSpeechGainManager::CDialogueLayerDef>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEXIABVCDialogueLayerDef@NSpeechGainManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472B9D, thiscall `ret 8`; size-optimised TU.
// Identity: STLport 4.6 vector<T>::resize(n, const T&), form of the landed 0x0046ACCE. Its caller is resize(n) 0x00472B63 of the same vector.
// Callees: erase(first, last) 0x00472BDD and _M_fill_insert 0x00472C2A, out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<NSpeechGainManager::CDialogueLayerDef>::resize(std::vector<NSpeechGainManager::CDialogueLayerDef>::size_type, const NSpeechGainManager::CDialogueLayerDef&);
