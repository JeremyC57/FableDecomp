// 00466281 std::vector<NSpeechGainManager::CDialogueLayerDef>::operator=
// Leaf: ??4?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00466281, 266 bytes, `ret 4`. Caller: CGlobalDef::operator= 0x00465EB3.
// Callees: _M_allocate_and_copy @ 0x0046656F, _M_clear @ 0x0046638B, CDialogueLayerDef::operator= @ 0x004663AE (both copy loops),
// CDialogueLayerDef's copy ctor @ 0x004663E7, std::__destroy_aux @ 0x00450A14. The STLport 4.6 body; the copies are expanded.
// Size-optimised TU (#pragma optimize("s", on)); the frame pointer is the compiler's own choice.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include <new>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager_CDialogueLayerDef.h"
// The deleting destructors of the base classes, defined in the headers, are optimised for speed in Fable.exe, this function for size.
#pragma optimize("s", on)

template std::vector<NSpeechGainManager::CDialogueLayerDef>& std::vector<NSpeechGainManager::CDialogueLayerDef>::operator=(const std::vector<NSpeechGainManager::CDialogueLayerDef>&);
