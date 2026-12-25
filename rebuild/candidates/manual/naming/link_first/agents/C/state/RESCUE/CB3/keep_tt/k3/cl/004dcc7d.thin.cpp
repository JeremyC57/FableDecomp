#define FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESPADE
#define FABLE_RETAIL_CTCCARRIEDACTIONUSESPADE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCCarriedActionUseBase.h"
class CThingCreatureBase;
#include "engine/CTCCarriedActionUseSpade.h"
class CCharString; class CThing;
#pragma optimize("s",on)
// CTCCarriedActionUseSpade::CTCCarriedActionUseSpade(CThing&) -- base CTCCarriedActionUseBase(argument) then this class's vtable
// Leaf: ??0CTCCarriedActionUseSpade@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCCarriedActionUseBase(CThing&) (0x004DAC61, as FableWin.pdb spells it); this constructor too (FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB28D, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCCarriedActionUseBase::CTCCarriedActionUseBase ; mov dword ptr [esi],offset CTCCarriedActionUseSpade::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004DAC61; the compiler then stores this class's vtable (0x012406BC, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.

class CThing;


CTCCarriedActionUseSpade::CTCCarriedActionUseSpade(CThing& argument)
    : CTCCarriedActionUseBase(argument)
{
}