// std::vector<NSpeechGainManager::CDialogueLayerDef>::erase(first, last) -- STLport 4.6: copy the tail down, destroy the rest
// Leaf: ?erase@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEPAVCDialogueLayerDef@NSpeechGainManager@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472BDD, size-optimised unit.
// Identity: called by resize 0x00472B9D. Was a local vector without its allocator argument.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_NSPEECHGAINMANAGER_CDIALOGUELAYERDEF_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager.h"
#pragma optimize("y", off)
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

typedef std::vector<NSpeechGainManager::CDialogueLayerDef> CLayerDefs;
template CLayerDefs::iterator CLayerDefs::erase(CLayerDefs::iterator, CLayerDefs::iterator);
