// Leaf: ??0CDialogueLayerDef@NSpeechGainManager@@QAE@ABV01@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "engine/NSpeechGainManager_CDialogueLayerDef.h"

namespace {
// Fidelity: scaffolding, not retail. Never called; it stands before the pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// base with the setting of their homes.
void FirstUse(CSubDefClassBase* object, const CSubDefClassBase& other) { object->CSubDefClassBase::CSubDefClassBase(other); }
}
#pragma optimize("s", on)

namespace {
void* ReferenceConstructor(const NSpeechGainManager::CDialogueLayerDef& other) { return new NSpeechGainManager::CDialogueLayerDef(other); }
}
