// CCreatureAction_HobbeSpellcasterFire::CCreatureAction_HobbeSpellcasterFire() -- base C3DAnimFileHelpersChunk() then this class's vtable
// Leaf: ??0CCreatureAction_HobbeSpellcasterFire@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F5AC0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call C3DAnimFileHelpersChunk::C3DAnimFileHelpersChunk ; mov dword ptr [esi],offset CCreatureAction_HobbeSpellcasterFire::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008BFA40 runs, then the compiler stores this class's vtable (0x01263E3C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON
#define FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERFIRE_INLINE_CTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_HobbeSpellcasterFire.h"
namespace {
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CCreatureAction_HobbeSpellcasterFire(); }   // the constructor is inline in the class: this makes the compiler write its copy
#pragma inline_depth()
}
