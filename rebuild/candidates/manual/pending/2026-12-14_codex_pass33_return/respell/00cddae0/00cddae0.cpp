// Leaf: ?Clone@CIsThingConscious@NScript@@UBEPAVCPredicateBase@2@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingConscious.h"

inline bool NScript::CIsThingConscious::operator()() const
{
    return Thing.IsAlive() && !Thing.IsUnconscious();
}

inline NScript::CPredicateBase* NScript::CIsThingConscious::Clone() const
{
    return new CIsThingConscious(*this);
}
inline NScript::CIsThingConscious::~CIsThingConscious() {}

// Fidelity: scaffolding, not retail. This qualified reference keeps the
// virtual method in a selectable section without introducing a vcall thunk.
namespace {
NScript::CPredicateBase* ReferenceClone(const NScript::CIsThingConscious& predicate)
{
    return predicate.NScript::CIsThingConscious::Clone();
}
}
