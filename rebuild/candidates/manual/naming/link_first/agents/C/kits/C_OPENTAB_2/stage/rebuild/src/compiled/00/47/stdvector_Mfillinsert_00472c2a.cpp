// std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_fill_insert -- STLport 4.6 _vector.c: puts n copies of a layer definition at the position
// Leaf: ?_M_fill_insert@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEXPAVCDialogueLayerDef@NSpeechGainManager@@IABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472C2A, thiscall, `ret 0Ch`; one call, at 0x00472BD3 in resize 0x00472B9D. A unit compiled for size, with a frame pointer.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#define FABLE_RETAIL_STLP_FILL_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/NSpeechGainManager_CDialogueLayerDef.h"

namespace {
// Fidelity: scaffolding, not retail. Never called; it stands before the pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// base with the setting of their homes.
void FirstUse(CSubDefClassBase* object, const CSubDefClassBase& other) { object->CSubDefClassBase::CSubDefClassBase(other); }
}
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail. The copy constructor and the assignment of the element belong to a unit without a frame pointer.
void ElementUse(NSpeechGainManager::CDialogueLayerDef* object, const NSpeechGainManager::CDialogueLayerDef& other)
{
    object->NSpeechGainManager::CDialogueLayerDef::CDialogueLayerDef(other);
    *object = other;
}
}
#pragma optimize("y", off)
template void std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_fill_insert(NSpeechGainManager::CDialogueLayerDef*, unsigned int, const NSpeechGainManager::CDialogueLayerDef&);
