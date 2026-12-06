// CThingAICreature::OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing) -- base collision handling, then (both alive) a collision with the thing the creature perceives makes it directly aware of it
// Leaf: ?OnCollision@CThingAICreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00832840, 141 bytes (`ret 10h`).
// Identity: slot 41 of vtable 0x0127293C = CThingAICreature (rtti-vtables.tsv; manifest "vfunc_41"); the same slot of
//   CThingCreatureBase (0x0125AC0C) is 0x00667310 = CThingCreatureBase::OnCollision, called first with the same arguments.
// Callees: CThingCreatureBase::OnCollision @ 0x00667310, CInterfaceMap::LowerBound @ 0x0040F020,
//   CTCPerceiveThing::GetPerceivedThing @ 0x007446A0 (label "_Cons_val<...>" propagated),
//   CTCPerceiveThing::SetAsDirectlyAwareOfPerceivedThing @ 0x007449B0, CThing::GetWorld @ 0x004C7AA0 (a world getter
//   whose result is unused; label "CViewBase::GetDisplayEngine" propagated).
// Layout: retail CThing: Dead = +0x91 bit 0, interface bitset +0x20 (TC 0x34 = CTCPerceiveThing: word +0x24 bit 20),
//   CVectorMap +0x44.
// Shape: the agent160 GetTC model with the component in a named local (esi) used twice; the type test sits inside the
//   alive block.
// Agent BEH17 (2026-12-06), slot-41 unit (port, R522-7): the self is the PDB virtual
//   ?OnCollision@CThingAICreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (Ego_r 0x00539E10 / FableWin 0x01D74860). The local
//   CThingCreatureBase / CThingAICreature models are replaced by engine/CThingAICreature.h (new add-only FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION)
//   and engine/CThingCreatureBase.h (FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION: the callee binds the 0x00667310 self of this unit);
//   COLLIDE_TYPE_THING_SOLID = 1 is engine/ECollideType.h.
// Agent BEH18 (2026-12-06, PRIORITY beh18): the local CTCPerceiveThing declaration is gone. engine/CTCPerceiveThing.h's existing
//   FABLE_RETAIL_CTCPERCEIVETHING class (CTCBase at +0; GetPerceivedThing 0x007446A0 declared) with the existing NF68 opt-in
//   FABLE_RETAIL_CTCPERCEIVETHING_SETASDIRECTLYAWARE (Ego_r.pdb + FableWin.pdb ?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveThing@@QAEXXZ,
//   out of line at 0x007449B0, declaration only) declares both callees; no header edit.
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_SETASDIRECTLYAWARE
#include "fable_string.h"
#include "engine/ECollideType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CTCPerceiveThing.h"

void CThingAICreature::OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing)
{
    CThingCreatureBase::OnCollision(collide_type, pos, normal, thing);
    if (!Dead && thing && !thing->IsDead()) {
        if (HasTC(TCI_PERCEIVE_THING)) {
            CTCPerceiveThing* perceive = ((CTCPerceiveThing*)&GetTC(TCI_PERCEIVE_THING));
            if (perceive->GetPerceivedThing() == thing)
                perceive->SetAsDirectlyAwareOfPerceivedThing();
        }
        if (collide_type == COLLIDE_TYPE_THING_SOLID)
            GetWorld();
    }
}
