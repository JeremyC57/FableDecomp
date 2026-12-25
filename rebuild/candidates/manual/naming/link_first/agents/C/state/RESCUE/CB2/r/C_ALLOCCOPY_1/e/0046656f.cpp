// std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_allocate_and_copy(unsigned int n, const CDialogueLayerDef* first, const CDialogueLayerDef* last) -- STLport: malloc n 64-byte dialogue layer defs (none for zero), copy-construct [first, last) into them, return the new block
// Leaf: _M_allocate_and_copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046656F, length 71 bytes, `ret 0Ch` (thiscall: n, first, last).
// Callees: malloc @ 0x00BFEA0E, NSpeechGainManager::CDialogueLayerDef::CDialogueLayerDef(const CDialogueLayerDef&) @ 0x004663E7
// (landed).
// Label: the catalog "CDialogueLayerDef_AllocateAndConstruct" is behavioural. The single caller is
// vector<CDialogueLayerDef>::operator= (landed 0x00466281, which names this callee as _M_allocate_and_copy).
// Model: STLport 4.x _M_allocate_and_copy = allocate(n) + __uninitialized_copy(first, last, result, __false_type) with
// _Construct inlined (`new (p) T(value)`: the null test, then the out-of-line copy ctor). CDialogueLayerDef is the
// polymorphic 64-byte def (vptr + CDefClassBase + six floats) of the landed copy ctor.
// Shape: `shl eax,6`, `pop ecx` after malloc = size TU (#pragma optimize("s", on)); the result rides in ebx.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_NSPEECHGAINMANAGER_CDIALOGUELAYERDEF_COPY_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NSpeechGainManager.h"
template NSpeechGainManager::CDialogueLayerDef* std::vector<NSpeechGainManager::CDialogueLayerDef >::_M_allocate_and_copy<const NSpeechGainManager::CDialogueLayerDef*>(unsigned int, const NSpeechGainManager::CDialogueLayerDef*, const NSpeechGainManager::CDialogueLayerDef*);
