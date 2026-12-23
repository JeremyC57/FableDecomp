// Leaf: ??0CCreatureAction_ScreamerBackOff@@QAE@XZ
// CCreatureAction_ScreamerBackOff::CCreatureAction_ScreamerBackOff() -- base CCreatureAction_StrafeBackward() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F5650, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CCreatureAction_StrafeBackward::CCreatureAction_StrafeBackward ; mov dword ptr [esi],offset CCreatureAction_ScreamerBackOff::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008BFD40 runs, then the compiler stores this class's vtable (0x0126249C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// The class comes from its shared header; the constructor is the implicit one.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_SCREAMERBACKOFF_VIRTUAL_MODEL
#include "engine/CCreatureAction_ScreamerBackOff.h"

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the constructor above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceConstructor()
{
#pragma inline_depth(0)
    void* object = new CCreatureAction_ScreamerBackOff();
#pragma inline_depth()
    return object;
}
}
