// NEntityEvents::CEventHitBy::CEventHitBy(const CHitParameters&) -- base CEventHitBase(hit_params) then this class's vtable
// Leaf: ??0CEventHitBy@NEntityEvents@@QAE@ABVCHitParameters@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083AF30, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; push esi ; push eax ; mov esi,ecx ; call CEventHitBase::CEventHitBase ; mov dword ptr [esi],offset CEventHitBy::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x00811760; the compiler then stores this class's vtable (0x01272FA8, named
// through rtti-vtables.tsv) and returns `this`. One of 12 bodies of this shape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_CTOR
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBy.h"

NEntityEvents::CEventHitBy::CEventHitBy(const CHitParameters& hit_params)
    : CEventHitBase(hit_params)
{
}
