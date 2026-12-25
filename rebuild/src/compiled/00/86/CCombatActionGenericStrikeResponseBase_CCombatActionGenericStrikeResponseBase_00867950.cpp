// Leaf: ??0CCombatAction_GenericStrikeResponseBase@@QAE@XZ
// CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase() -- base CCombatActionBase(250), PThingThatHit (CIntelligentPointer<const CThing>) at +0x114, CreateDustEffect at +0x135 = true
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00867950, length 51 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(long) @ 0x00857E40 (the one-argument base constructor, 250),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (the inlined CIntelligentPointer default
// constructor: base call + vtable 0x01237F1C store, no SetPItem).
// Vtable 0x01264734 = CCombatAction_GenericStrikeResponseBase (rtti-vtables.tsv). The member at +0x114 is the
// intelligent pointer that IsOverrideableByActionOfSamePriority (0x00865E70) reads as the attacking thing;
// the byte at +0x135 is CreateDustEffect (Ego_r.pdb member) and is set true.
// Shape: `push esi ; push edi ; push 0FAh ; mov esi,ecx ; call base ; lea edi,[esi+114h] ; mov ecx,edi ;
// mov [esi],vtable ; call CBaseIntelligentPointer ; mov [edi],ptr-vtable ; pop edi ; mov byte [esi+135h],1`.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has Fable.exe's whole list of functions.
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
#define FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase()
    : CCombatActionBase(250)
    , CreateDustEffect(true)
{
}
