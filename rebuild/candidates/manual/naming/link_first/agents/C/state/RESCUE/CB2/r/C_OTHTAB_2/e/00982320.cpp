// NEntityEvents::CEventVillagerInteraction::CEventVillagerInteraction(CThingAICreature*, const CDefPointer<const CVillagerInteractionsDef>&, long)
// Leaf: ??0CEventVillagerInteraction@NEntityEvents@@QAE@PAVCThingAICreature@@ABV?$CDefPointer@$$CBVCVillagerInteractionsDef@@@@J@Z
// Name: FableWin.pdb (one PDB).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00982320, 90 bytes, thiscall, `ret 0Ch`.
// Identity: stores the class table 0x012995A8 of NEntityEvents::CEventVillagerInteraction (rtti-vtables.tsv).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90.
// Model: engine/NEntityEvents_CEventVillagerInteraction.h, whose constructor stands in the class. The object also holds the class table with its deleting destructor
// 0x009825A0 and the compiler's destructor 0x009825C0; the rows of both include this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR
#define FABLE_RETAIL_CEVENTVILLAGERINTERACTION_IMPLICIT_DTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/CHitParameters.h"
#pragma optimize("s", on)   // the deleting destructor 0x0057A502 of CEventBase ends in `pop ecx`
#include "engine/NEntityEvents_CEventHitBase.h"
#pragma optimize("", on)
#include "engine/CVillagerInteractionsDef.h"
#pragma auto_inline(off)   // the deleting destructor 0x009825A0 calls the destructor 0x009825C0 in Fable.exe
#include "engine/NEntityEvents_CEventVillagerInteraction.h"
#pragma auto_inline(on)
// Not retail: two functions that are never called. They make VC7.1 write the constructor and the destructor out of line.
namespace {
#pragma inline_depth(0)
void* ReferenceConstructor(CThingAICreature* other, const CDefPointer<const CVillagerInteractionsDef>& def, long frame) { return new NEntityEvents::CEventVillagerInteraction(other, def, frame); }   // Fidelity: scaffolding, not retail; makes the compiler write the function
void DestroyOne(NEntityEvents::CEventVillagerInteraction& event) { event.NEntityEvents::CEventVillagerInteraction::~CEventVillagerInteraction(); }   // Fidelity: scaffolding, not retail; a use of the destructor, so that the compiler writes it
#pragma inline_depth(8)
}
#pragma optimize("s", on)   // template members take the setting at the end of the file: the deleting destructor 0x004D6931 of CIntelligentPointer<CThingAICreature> has the size form
