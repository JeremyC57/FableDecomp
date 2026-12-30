// CTCVillage::AddThingToVillage(CThing&) -- register a thing with its village: attach its CTCVillageMember to this village, then
// sort it by type: villagers (counting guards, LaggyLimbo villagers put in persistent limbo), buildings (physics mesh info, LaggyLimbo
// door locking, the house lights of the building's owned objects switched on by tavern/day or the def's HouseLightsOn/OffTime),
// objects (torches lit by night, crops with a pick-crops task when the def lists task type 2, horns, gates, cages, campfires),
// patrol track starts on the def's PatrolTrackName (a patrol task when the def lists task type 1), markers, and dummy villagers.
// Leaf: ?AddThingToVillage@CTCVillage@@QAEXAAVCThing@@@Z
// The counted-pointer (T*) constructor is only declared (FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR): Fable.exe calls its homes 0x0065E198 and
//   0x0065E1DB here.
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065B854, 1502 bytes, `ret 4`. Size unit: optimize("s", on) below the includes.
// Callees (retail): std::bitset<274>::test 0x00410DE0 (inline CThing::HasTC), CVectorMap<..>::LowerBound 0x0040F020 (inline
//   CVectorMap::Find), CTCVillageMember::GetPVillage 0x007EE540 / SetPVillage 0x007EE270, CThing::SetInLimbo 0x004C8CF0, the STLport
//   list<..>::push_back COMDATs 0x004BA4E0 / 0x006604D1 / 0x006604EB / 0x00660505 / 0x00660553 / 0x0066056D / 0x006605BB / 0x00660FC9,
//   CThingCreatureBase::GetProperty 0x00662010, CThing::HasScriptThing 0x004C7E70, CThingBuilding::LockAllDoors 0x0082DB00,
//   IS_THING_ALIVE<CIntelligentPointer<CThing> > 0x004CC340, CGameTimeManager::IsDay 0x006BB2C0 / IsTimeBetween 0x006BB390,
//   CTCLight::SetActive 0x006412B0, std::find<const EVillageTaskType*,EVillageTaskType> 0x0065E5A4, CDefString::GetString 0x00415DD0,
//   CBasicString<char>::operator== 0x004A93C0, CVillageTaskPickCrops ctor 0x0065EEFF, CVillageTaskPatrol ctor 0x0065EE66,
//   CCountedPointer ctors 0x0065E198 / 0x0065E1DB, CIntelligentPointer<T>(T*) ctors 0x004A96F0 / 0x0050F380 / 0x0050F3F0 /
//   0x0065E133 / 0x0065E15D / 0x0065E21E, CBaseIntelligentPointer::GetPItem 0x00A01B50 / dtor 0x00A01C10, CCharString dtor 0x0099EAE0,
//   CCountedPointer<..>::ReleaseData 0x0065D507 / 0x0065D533 (the inline destructors), CTCBase::PeekWorld 0x00686A80, operator new 0x00BFEA1A.
// Levers: implicit-conversion CIntelligentPointer temporaries in each push_back (`VillageDummies.push_back(&thing)`: each gets its own
//   slot and is re-read with lea, a named local makes sibling arms share slots); CTCVillage::GetPDef() __forceinline (keeps the two
//   CDefPointer copies in registers, frame 0x7C); CThingObject::HasProperty(n) for the property bits (retail `shr eax,n; test al,1`);
//   the object case as an if/break chain (retail's tail-merge placement); the patrol track name compared through CDefString's
//   implicit operator CCharString() over the out-of-line GetString (retail re-reads the [ebp-4] temporary).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBASICSTRING_EQ_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR   // R4b: the (T*) constructor is its own row 0x0065E198/0x0065E1DB (retail calls it); no copy here
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE   // HasTC is expanded here, down to the call of bitset<274>::test 0x00410DE0
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_ISDAY
#define FABLE_RETAIL_CGAMETIMEMANAGER_ISTIMEBETWEEN
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CVILLAGETASKPATROL
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // 0x004BA4E0 as in Fable.exe
#define FABLE_RETAIL_BASE_OBJECT   // 0x004BA4E0 as in Fable.exe
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY   // 0x004BA4E0 as in Fable.exe
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN   // 0x004BA4E0 as in Fable.exe
#define FABLE_RETAIL_STLP_LIST   // 0x004BA4E0 as in Fable.exe
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26   // 0x004BA4E0 as in Fable.exe
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL   // 0x00410DE0 as in Fable.exe
#define FABLE_RETAIL_STLP_THING_BITSET_TEST_SPEED_LATE_P50   // the copies of CThing::HasTC 0x004118C0 and of test 0x00410DE0 have their homes' bytes
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 as in Fable.exe
#include "fable_string.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CDefClassBase.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingMarker.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/CRGBColour.h"
#include "engine/CTCLight.h"
#include "engine/CVillageDef.h"
#include "engine/CThingObject.h"
#include "engine/CThingTrackNode.h"
#include "engine/CVillageTaskPatrol.h"
#include "engine/CVillageTaskPickCrops.h"
#include "stlport/fable_thing_bitset.h"   // the last include: its block needs test only declared in all the others
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif
// IS_THING_ALIVE<CIntelligentPointer<CThing> > is called out of line (home 0x004CC340, the landed explicit instantiation of
// engine/ThingAlive.h): declaration only. LF7 (link-first, rule 1 declaration edit): this TU defined a strong explicit
// specialisation of it (37 bytes, not equal to retail 0x004CC340), a group-1 collision (LNK2005 v 0x0064BFBA); the leaf does not
// need the body (leafeq HEAD v new PASS).
// The TU's own out-of-line template body (retail COMDAT): std::find<const EVillageTaskType*, EVillageTaskType> 0x0065E5A4 ->
// std::__find 0x0065D9EE (STLport 4.6 _algobase.c).
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);
namespace std {
template <class _RandomAccessIter, class _Tp>
_RandomAccessIter __fastcall __find(_RandomAccessIter __first, _RandomAccessIter __last, const _Tp& __val,
                                                         const random_access_iterator_tag&)
{
    int __trip_count = (__last - __first) >> 2;
    for (; __trip_count > 0; --__trip_count) {
        if (*__first == __val) return __first;
        ++__first;
        if (*__first == __val) return __first;
        ++__first;
        if (*__first == __val) return __first;
        ++__first;
        if (*__first == __val) return __first;
        ++__first;
    }
    switch (__last - __first) {
    case 3:
        if (*__first == __val) return __first;
        ++__first;
    case 2:
        if (*__first == __val) return __first;
        ++__first;
    case 1:
        if (*__first == __val) return __first;
    case 0:
    default:
        return __last;
    }
}
template <class _InputIter, class _Tp>
_InputIter __fastcall find(_InputIter __first, _InputIter __last, const _Tp& __val)
{
    return __find(__first, __last, __val, random_access_iterator_tag());
}
}
void CTCVillage::AddThingToVillage(CThing& thing)
{
    CTCVillageMember* villageMember;
    thing.GetTC(&villageMember);
    if (villageMember->GetPVillage() == this)
        return;
    villageMember->SetPVillage(this);
    switch (thing.GetType()) {
    case 1: {                                            // AI creature
        CThingAICreature& creature = static_cast<CThingAICreature&>(thing);
        VillagePeople.push_back(&creature);
        if (creature.GetProperty() == 3)
            ++NumGuards;
        if (LaggyLimbo) {
            if (!thing.HasScriptThing() || !thing.HasTC(TCI_SCRIPTED_CONTROL)) {
                thing.SetInLimbo(true);
                thing.SetPersistOnUnloadWhenInLimbo(true);
            }
        }
        break;
    }
    case 3: {                                            // building
        CThingBuilding& building = static_cast<CThingBuilding&>(thing);
        VillageBuildings.push_back(&building);
        building.GetPhysicsTC()->GetPhysicsMeshInfo();
        if (LaggyLimbo) {
            building.SetOverrideAutomaticLocking(true);
            building.LockAllDoors(true, false);
        }
        CTCThingOwner* owner;
        if (thing.GetTC(&owner)) {
            for (std::list<CIntelligentPointer<CThing> >::iterator it = owner->GetObjectList().begin();
                 it != owner->GetObjectList().end(); ++it) {
                if (IS_THING_ALIVE(*it) && (*it)->GetType() == 5) {
                    CThingObject* object = static_cast<CThingObject*>(it->Get());
                    CTCLight* light;
                    if (object->GetTC(&light)) {
                        if (object->HasProperty(8) || object->HasProperty(9)) {
                            bool active;
                            if (thing.HasTC(TCI_TAVERN))
                                active = !PeekWorld().PeekGameTimeManager().IsDay();
                            else
                                active = PeekWorld().PeekGameTimeManager().IsTimeBetween(GetPDef()->HouseLightsOnTime,
                                                                                             GetPDef()->HouseLightsOffTime);
                            light->SetActive(active);
                        }
                    }
                }
            }
        }
        break;
    }
    case 5: {                                            // object
        CThingObject& object = static_cast<CThingObject&>(thing);
        if (object.HasProperty(9) || object.HasProperty(8)) {
            VillageTorches.push_back(&thing);
            if (!thing.IsDead()) {
                CTCLight* light;
                if (thing.GetTC(&light)) {
                    if (PeekWorld().PeekGameTimeManager().IsDay())
                        light->SetActive(false);
                    else
                        light->SetActive(true);
                }
            }
            break;
        }
        if (object.HasProperty(1)) {
            VillageCrops.push_back(&object);
            if (std::find(PDef->Tasks.begin(), PDef->Tasks.end(), VILLAGE_TASK_PICK_CROPS) != PDef->Tasks.end())
                CropTasks.push_back(CCountedPointer<CVillageTaskPickCrops>(new CVillageTaskPickCrops(object)));
            break;
        }
        if (object.HasProperty(24)) {
            VillageHorns.push_back(&thing);
            break;
        }
        if (object.HasProperty(28)) {
            VillageGates.push_back(&thing);
            break;
        }
        if (object.HasProperty(3)) {
            VillageCages.push_back(&thing);
            break;
        }
        if (object.HasProperty(14)) {
            VillageCampfires.push_back(&thing);
            break;
        }
        if (object.HasProperty(2)) {
        }
        break;
    }
    case 10: {                                           // track node
        CThingTrackNode& node = static_cast<CThingTrackNode&>(thing);
        if (node.IsTrackStart() && node.PeekTrackName() == PDef->PatrolTrackName) {
            if (std::find(PDef->Tasks.begin(), PDef->Tasks.end(), VILLAGE_TASK_PATROL) != PDef->Tasks.end()) {
                VillagePatrols.push_back(&node);
                PatrolTasks.push_back(CCountedPointer<CVillageTaskPatrol>(new CVillageTaskPatrol(node)));
            }
        }
        break;
    }
    case 11:                                             // marker
        VillageMarkers.push_back(&static_cast<CThingMarker&>(thing));
        break;
    case 13:
        break;
    default:
        if (thing.HasTC(TCI_DUMMY_VILLAGER))
            VillageDummies.push_back(&thing);
        break;
    }
}