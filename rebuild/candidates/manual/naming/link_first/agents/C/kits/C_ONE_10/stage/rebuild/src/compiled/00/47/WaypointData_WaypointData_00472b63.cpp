// std::vector<NSpeechGainManager::CDialogueLayerDef>::resize(size_type new_size) -- resize with a default-constructed layer
// Leaf: ?resize@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472B63, thiscall `ret 4`; size-optimised TU with a frame pointer.
// Identity: STLport 4.6 one-argument resize: the temporary stores the vftable 0x0123543C (RTTI NSpeechGainManager::CDialogueLayerDef) and goes to
//   resize(n, const T&) 0x00472B9D; called by CPersistContext::TransferVectorOfSubComponents<CDialogueLayerDef> 0x00472A8D.
// Shape: the temporary's constructor and destructor are expanded over a view of the def base, so the body is written out; an explicit
//   specialization (one body).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CDefPointeeBase.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager_CDialogueLayerDef.h"
template void std::vector<NSpeechGainManager::CDialogueLayerDef>::resize(unsigned int);
#ifdef _MSC_VER
#pragma optimize("y", on)   // the copies at the end of the unit have no frame, as their homes
#endif
