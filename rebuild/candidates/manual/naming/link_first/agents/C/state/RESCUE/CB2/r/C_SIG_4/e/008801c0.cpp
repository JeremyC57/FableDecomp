// CCombatAction_StabThing::CCombatAction_StabThing(const CCombatAction_StabThing&) -- copy constructor: CCombatActionBase copy @ 0x0062F3B0, own vtable, the three floats of StabPos copied
// Leaf: ??0CCombatAction_StabThing@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008801C0, oracle length 63 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,[other] ; push edi ; mov esi,ecx ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; mov dword ptr [esi],offset CCombatAction_StabThing::`vftable' ; mov eax,[edi+0x114] ; mov [esi+0x114],eax ; mov eax,[edi+0x118] ; mov [esi+0x118],eax ; mov eax,[edi+0x11c] ; mov [esi+0x11c],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Copy constructor of a CCombatActionBase-derived class: the base copy constructor @ 0x0062F3B0 runs,
// this class's vtable (0x01277E84, rtti-vtables.tsv) is installed and the three words of
// StabPos (C3DVector, +0x114) are copied in declaration order; `this` is returned. One of 11 bodies of this shape.
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 83 slots.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTION_STABTHING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTION_STABTHING_COPY_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_StabThing.h"
CCombatAction_StabThing::CCombatAction_StabThing(const CCombatAction_StabThing& other)
    : CCombatActionBase(other)
    , StabPos_X(other.StabPos_X)
    , StabPos_Y(other.StabPos_Y)
    , StabPos_Z(other.StabPos_Z)
{
}
