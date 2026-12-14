// CCreatureAction_Die::Clone() -- new CCreatureAction_Die(*this) with the implicit copy constructor inlined (base copy + one member at +0xa8)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EDBD0, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0xac ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) ; mov dword ptr [esi],offset CCreatureAction_Die::`vftable' ; mov al,[edi+0xa8] ; mov [esi+0xa8],al ; pop edi ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds one byte member at +0xa8 to its base: the implicit
// copy constructor is inlined as the base copy constructor @ 0x0062EBC0, this class's vtable
// store (0x01287FC4, named through rtti-vtables.tsv) and the member copy. sizeof = 0xac.
// The member's exact type is not recoverable from the body; `unsigned char` models its size. One of 35 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008edbd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Clone@CCreatureAction_Die@@UBEPAVCCreatureActionBase@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_ACTION_DIE_CLONE_PASS33
#define FABLE_RETAIL_CCREATUREACTION_DIE_RTTI_DECLS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_DIE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_Die.h"

CCreatureActionBase* CCreatureAction_Die::Clone() const
{
    return new CCreatureAction_Die(*this);
}
