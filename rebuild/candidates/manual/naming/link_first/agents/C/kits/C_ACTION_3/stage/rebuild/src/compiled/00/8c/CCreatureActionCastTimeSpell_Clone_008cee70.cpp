// CCreatureAction_CastTimeSpell::Clone() -- new CCreatureAction_CastTimeSpell(*this) with the implicit copy constructor inlined (base copy + one member at +0x114)
// Leaf: ?Clone@CCreatureAction_CastTimeSpell@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CEE70, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x118 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; mov dword ptr [esi],offset CCreatureAction_CastTimeSpell::`vftable' ; mov al,[edi+0x114] ; mov [esi+0x114],al ; pop edi ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds one byte member at +0x114 to its base: the implicit
// copy constructor is inlined as the base copy constructor @ 0x0062F3B0, this class's vtable
// store (0x01283E4C, named through rtti-vtables.tsv) and the member copy. sizeof = 0x118.
// The member's exact type is not recoverable from the body; `unsigned char` models its size. One of 35 bodies.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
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
#define FABLE_RETAIL_CCREATUREACTION_CASTTIMESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CASTTIMESPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastTimeSpell.h"
CCreatureActionBase* CCreatureAction_CastTimeSpell::Clone() const
{
    return new CCreatureAction_CastTimeSpell(*this);
}
