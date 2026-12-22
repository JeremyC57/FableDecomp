// std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, free the block
// Leaf: ?_M_clear@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046638B, size-optimised unit.
// Identity: called by _M_insert_overflow 0x00472D79 and operator= 0x00466281; its destroy loop is 0x00450A14.
// Was a function named OnReadFinished on a local struct of two pointers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager.h"
#pragma optimize("s", on)
typedef std::vector<NSpeechGainManager::CDialogueLayerDef> CLayerDefs;
template void CLayerDefs::_M_clear();
