// std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_allocate_and_copy(unsigned int n, const CDialogueLayerDef* first, const CDialogueLayerDef* last) -- STLport: malloc n 64-byte dialogue layer defs (none for zero), copy-construct [first, last) into them, return the new block
// Leaf: ??$_M_allocate_and_copy@PBVCDialogueLayerDef@NSpeechGainManager@@@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@IAEPAVCDialogueLayerDef@NSpeechGainManager@@IPBV23@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046656F, length 71 bytes, `ret 0Ch` (thiscall: n, first, last).
// Callees: malloc @ 0x00BFEA0E, NSpeechGainManager::CDialogueLayerDef::CDialogueLayerDef(const CDialogueLayerDef&) @ 0x004663E7
// (landed).
// Label: the catalog "CDialogueLayerDef_AllocateAndConstruct" is behavioural. The single caller is
// vector<CDialogueLayerDef>::operator= (landed 0x00466281, which names this callee as _M_allocate_and_copy).
// Body: STLport 4.6 _M_allocate_and_copy = allocate(n) + __uninitialized_copy(first, last, result) with _Construct expanded
// (`new (p) T(value)`: the null test, then the out-of-line copy ctor). Size-optimised TU (#pragma optimize("s", on)).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#include <new>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager_CDialogueLayerDef.h"
// The deleting destructors of the base classes, defined in the headers, are optimised for speed in Fable.exe, this function for size.
#pragma optimize("s", on)

template NSpeechGainManager::CDialogueLayerDef* std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_allocate_and_copy(unsigned int, const NSpeechGainManager::CDialogueLayerDef*, const NSpeechGainManager::CDialogueLayerDef*);
