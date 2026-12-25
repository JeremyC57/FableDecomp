// CCreatureAction_DragonFireBlastLeft::Clone() -- new CCreatureAction_DragonFireBlastLeft(*this) with the implicit copy constructor inlined
// Leaf: ?Clone@CCreatureAction_DragonFireBlastLeft@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953D30, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x124 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCreatureAction_DragonFireBlastBase::CCreatureAction_DragonFireBlastBase(const CCreatureAction_DragonFireBlastBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_DragonFireBlastLeft::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x00953D60 plus this class's vtable store
// (0x0129422C, named through rtti-vtables.tsv). sizeof = 0x124. One of 196 bodies of this shape.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTLEFT
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTBASE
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
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTBASE
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTBASE_CONSTRUCTORS
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTLEFT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFireBlastLeft.h"
CCreatureActionBase* CCreatureAction_DragonFireBlastLeft::Clone() const
{
    return new CCreatureAction_DragonFireBlastLeft(*this);
}
