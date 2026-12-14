// Leaf: ?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"

inline bool NScript::CIsThingAlive::operator()() const
{
    return Thing.IsAlive();
}

inline NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const
{
    return new CIsThingAlive(*this);
}
inline NScript::CIsThingAlive::~CIsThingAlive() {}

// Fidelity: scaffolding, not retail. This qualified reference keeps the
// virtual method in a selectable section without introducing a vcall thunk.
namespace {
NScript::CPredicateBase* ReferenceClone(const NScript::CIsThingAlive& predicate)
{
    return predicate.NScript::CIsThingAlive::Clone();
}
}
