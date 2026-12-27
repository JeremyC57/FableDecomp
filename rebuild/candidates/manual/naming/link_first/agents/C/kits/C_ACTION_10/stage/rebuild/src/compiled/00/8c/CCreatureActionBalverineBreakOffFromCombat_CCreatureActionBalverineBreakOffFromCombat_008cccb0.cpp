// Leaf: ??0CCreatureAction_BalverineBreakOffFromCombat@@QAE@XZ
// CCreatureAction_BalverineBreakOffFromCombat::CCreatureAction_BalverineBreakOffFromCombat() -- base CCombatActionBase(50) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CCCB0, oracle length 20 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x32 ; mov esi,ecx ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset CCreatureAction_BalverineBreakOffFromCombat::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor that passes the constant 50 (0x32) to the base constructor @ 0x00857E40
// (an identifier/type code of this class in the base's scheme) and installs this class's vtable
// (0x01283BA4, named through rtti-vtables.tsv). One of 12 bodies of this shape.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBAT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BalverineBreakOffFromCombat.h"
CCreatureAction_BalverineBreakOffFromCombat::CCreatureAction_BalverineBreakOffFromCombat()
    : CCombatActionBase(50)
{
}
