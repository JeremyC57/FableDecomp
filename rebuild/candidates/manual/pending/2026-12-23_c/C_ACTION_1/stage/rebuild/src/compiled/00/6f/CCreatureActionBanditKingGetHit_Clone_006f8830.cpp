// CCreatureAction_BanditKingGetHit::Clone() -- new CCreatureAction_BanditKingGetHit(*this) with the implicit copy constructor inlined
// Leaf: ?Clone@CCreatureAction_BanditKingGetHit@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F8830, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x148 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_BanditKingGetHit::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x006F83C0 plus this class's vtable store
// (0x01263BAC, named through rtti-vtables.tsv). sizeof = 0x148. One of 196 bodies of this shape.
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGGETHIT_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGGETHIT
#define FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_COPYCTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BanditKingGetHit.h"
CCreatureActionBase* CCreatureAction_BanditKingGetHit::Clone() const
{
    return new CCreatureAction_BanditKingGetHit(*this);
}
