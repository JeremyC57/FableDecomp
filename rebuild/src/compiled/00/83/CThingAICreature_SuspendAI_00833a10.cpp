// CThingAICreature::SuspendAI(bool suspend, void* suspender) -- add or remove a suspender from the creature's suspender set, then mark the AI suspended while the set is non-empty
// Leaf: ?SuspendAI@CThingAICreature@@QAEX_NPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00833A10, 89 bytes. Callees: the Suspenders set's insert_unique @ 0x00835560 and erase(const key&) @ 0x00835960. 90 call sites.
// Name: Ego_r.pdb and FableWin.pdb. The members (AISuspended bit 1 of +0x1c8, Suspenders +0x1cc) and the body are the shared engine/CThingAICreature.h's.
// Shape: the key is the `suspender` argument slot itself, the unused pair result sits in the 8-byte frame; the bit is rewritten from `size != 0`.
// Pick-any: OnCreate 0x00833A70 and other creature rows need the body in view and hold equal copies.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "engine/CThingAICreature.h"

// Fidelity: scaffolding, not retail: takes the address of the shared inline body, so that this object emits it as a pick-any COMDAT. Nothing calls it.
namespace {
typedef void (CThingAICreature::*SuspendAIFn)(bool, void*);
SuspendAIFn AddressOfSuspendAI() { return &CThingAICreature::SuspendAI; }
}
