// CPersistContext::TransferVectorOfSubComponents<NSpeechGainManager::CDialogueLayerDef>(std::vector<NSpeechGainManager::CDialogueLayerDef>& value) -- binary persist of the dialogue-layer sub-defs
// Leaf: ??$TransferVectorOfSubComponents@VCDialogueLayerDef@NSpeechGainManager@@@CPersistContext@@QAEXAAV?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472A8D, 214 bytes, `ret 4` (an /Os module: unaligned entry, ebp frame, `leave`).
// Identity: Ego_r.pdb / FableWin.pdb hold the template instance; retail drops the name argument (the body checks the pooled empty key 0x0122D70E).
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::WriteSLONG 0x00993EB0, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0,
//   vector<CDialogueLayerDef>::resize(n) 0x00472B63 (out of line), the element's Transfer (vtable slot 18, +0x48).
// Shape: the shared engine/CPersistContext.h body (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS) on the shared element; replaces the
//   local copies of the context, the streams and a short `vector`, whose resize was a made-up spelling. Bytes unchanged.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager.h"
#include "engine/CPersistContext.h"

template void CPersistContext::TransferVectorOfSubComponents<NSpeechGainManager::CDialogueLayerDef>(std::vector<NSpeechGainManager::CDialogueLayerDef>& value);
