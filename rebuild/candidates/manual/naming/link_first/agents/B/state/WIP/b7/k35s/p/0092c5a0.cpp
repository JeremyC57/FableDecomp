// CAIStateGroup_MinionSleep::IsStillValid() const -- sleeping stays valid while the creature's village (via its villager component) has no type-4 message originated by the creature, the creature is (in sleep mode 0xd) still within reach of the bed, its mode manager is in neither mode 6 nor 1, and the bed is alive
// Leaf: ?IsStillValid@CAIStateGroup_MinionSleep@@UBE_NXZ
// Pick-any: ??$GetTC@VCTCCreatureModeManager@@@CThing@@QAE_NPAPAVCTCCreatureModeManager@@@Z (home 0x005CC447) is emitted here but not referenced; the copy is the one the landed 0x008DEC80 emits (PK_DEBT).
// Pick-any: ??$PeekTC@$$CBVCTCEntityEvents@@@CThing@@QBE_NPAPBVCTCEntityEvents@@@Z (home 0x005D86E5) is emitted here but not referenced; the copy is the one the landed 0x0096A260 emits (PK_DEBT).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z; 004365b0: ?LowerBound@CInterfaceMap@@QBEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092C5A0, length 404 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x23 = CTCVillager, bit 3 of +0x24; 0x31 =
// CTCCreatureModeManager, bit 17 of +0x24), its const twin @ 0x004365B0 (interface 0x42, bit 2 of +0x28, reached through
// a const thing), GFGetPVillageInterface @ 0x007EE540 (__fastcall; manifest "IS_THING_ALIVE<..>" is propagated),
// CMessageEventFilter_IsTargettedAtThing ctor @ 0x006AF290, the brain's thing-world accessor @ 0x008FCFA0 (message
// manager at +0x60), CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, IsTargettedAtThing>> @ 0x008D46D0,
// CTCCreatureModeManager::GetCurrentMode @ 0x0073A6E0 (mode's virtual type getter, slot 1), CThing::GetPos @ 0x004C73D0,
// the 0x42 component's IsModeActive copy @ 0x00811340, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice, inlined IS_THING_ALIVE).
// Shape: every miss path reads the never-written out slot, which is also the lookup key slot.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29            // filters IsOfType / IsOriginatedByThing: operator() declared only (0x006AF1C0 / 0x006AF200)
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29      // filter IsTargettedAtThing: operator() declared only (0x006AF1E0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL  // the IsOriginatedByThing ctor declared only (home 0x006AF2B0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL   // the IsTargettedAtThing ctor declared only (home 0x006AF290)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE  // the member template's body visible, called out of line
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSLEEP
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/EAIAction.h"
#include "engine/EMessageEventType.h"
class CMessageEvent;
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/C2DVector.h"
#include "engine/CAIStateGroup_MinionSleep.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/ThingAlive.h"
bool CAIStateGroup_MinionSleep::IsStillValid() const
{
    CTCVillageMember* villager;
    GetCreature().GetTC(&villager);
    if (villager->GetPVillage() != 0) {
        if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(
                GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_ATTACK), CMessageEventFilter_IsTargettedAtThing(GetCreature()))) != 0)
            return false;
    }
    CTCCreatureModeManager* modes;
    GetCreature().GetTC(&modes);
    if (modes->GetCurrentMode().GetType() == 0xd) {
        const C3DVector& pos = GetCreature().GetPos();
        if (C2DVector(BedPos.X - pos.X, BedPos.Y - pos.Y).GetMagnitude() > 0.1f)
            return false;
    }
    const CTCEntityEvents* ptc_events;
    GetCreature().PeekTC(&ptc_events);
    if (ptc_events->HasEventOfType(NEntityEvents::EVENT_DIED) || ptc_events->HasEventOfType(NEntityEvents::EVENT_HIT_BY))
        return false;
    return IS_THING_ALIVE(PBed);
}
