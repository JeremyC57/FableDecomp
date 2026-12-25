// CCreatureAction_NymphGetHit::CCreatureAction_NymphGetHit(const CCreatureAction_NymphGetHit&) -- copy constructor: CCombatAction_GenericStrikeResponseBase copy @ 0x006F83C0, own vtable, 3 dword members copied
// Leaf: ??0CCreatureAction_NymphGetHit@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F8940, oracle length 63 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,[other] ; push edi ; mov esi,ecx ; call CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase&) ; mov dword ptr [esi],offset CCreatureAction_NymphGetHit::`vftable' ; mov eax,[edi+0x148] ; mov [esi+0x148],eax ; mov eax,[edi+0x14c] ; mov [esi+0x14c],eax ; mov eax,[edi+0x150] ; mov [esi+0x150],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Copy constructor of a CCombatAction_GenericStrikeResponseBase-derived class: the base copy constructor @ 0x006F83C0 runs,
// this class's vtable (0x01263F84, rtti-vtables.tsv) is installed and the 3 trailing dword
// members are copied in declaration order; `this` is returned. Member types are not
// recoverable beyond their size (`long`). One of 11 bodies of this shape.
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
#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHIT_COPY_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHIT_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_NYMPHGETHIT
#define FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_COPYCTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_NymphGetHit.h"
CCreatureAction_NymphGetHit::CCreatureAction_NymphGetHit(const CCreatureAction_NymphGetHit& other)
    : CCombatAction_GenericStrikeResponseBase(other)
    , InitDummyPos(other.InitDummyPos)
{
}
