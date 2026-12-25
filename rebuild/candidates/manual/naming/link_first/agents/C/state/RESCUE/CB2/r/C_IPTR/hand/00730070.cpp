// Leaf: ?OnInitialActivate@CTCDummyVillager@@UAEXXZ
// CTCDummyVillager::OnInitialActivate() -- relinks the home/work buildings and the creature from their saved UIDs, re-attaches the creature to its buildings and village, and recreates a dead villager when its day has come
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00730070, 752 bytes, `ret`.
// Callees: CTCBase::GetThingManager() const @ 0x00686AE0, CThingManager::FindThingByUID(unsigned __int64) @ 0x0051ED80,
//          CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10,
//          IS_THING_ALIVE<CIntelligentPointer<CThingBuilding>> @ 0x0065F8CA (__fastcall), CThingAICreature::SetWorkBuilding
//          @ 0x00512260, CThingAICreature::SetHomeBuilding @ 0x00512210, LowerBound @ 0x0040F020, the 0x90 component's
//          virtual slot 6, CTCVillageMember::GetVillage() @ 0x007EE540, CTCVillage::AddThingToVillage @ 0x0065B854,
//          CTCDummyVillager::CanBeRecreated() @ 0x0072F9E0, CTCBase::GetWorld() @ 0x00686A70, CThingPhysical::GetPos()
//          @ 0x004C73D0, CTCDummyVillager::CreateVillager @ 0x0072F750.
// Layout (Ego_r.pdb, matches retail): HomeBuilding +0x10 / UID +0x18, WorkBuilding +0x20 / UID +0x28, Creature +0x30 /
//         UID +0x38, DayToBeRecreated +0x40, Respawnable +0x48; CThing type byte +0x10 (1 creature, 3 building);
//         CThingAICreature HomeBuilding +0x168, WorkBuilding +0x170.
// Name fix (agentNF6 2026-11-10): CTCVillageMember::GetPVillage 0x007EE540 is ?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ (Ego_r.pdb / FableWin.pdb), was GetVillage.
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/C3DVector.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing;
class CBaseObject;
class CBaseIntelligentPointer {
public:
    virtual void v00();
    void* PData;
    CBaseIntelligentPointer();                      // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                     // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject*a0);                    // 0x00A01B90
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer() {}
    CIntelligentPointer(T* item) { SetPItem((CBaseObject*)((CThing*)item)); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        CThing* item = ((CThing*)other.GetPItem());
        SetPItem((CBaseObject*)item);
        return *this;
    }
    T* Get() const { return (T*)GetPItem(); }
    T* operator->() const { return (T*)GetPItem(); }
};

inline bool IsAlive(const CThing* thing) { return thing && !(thing->IsDead()); }
// FableWin.pdb ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingBuilding@@@@@@YI_NABV?$CIntelligentPointer@VCThingBuilding@@@@@Z: the
// function template (engine/ThingAlive.h's IS_THING_ALIVE<T>), called out of line; NF55 2026-11-17, was a non-template overload.
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);                  // 0x0065F8CA (T = CIntelligentPointer<CThingBuilding>)

class CThingManager;
class CWorld;
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingAICreature.h"
class CTCVillage : public CTCBase {
public:
    void AddThingToVillage(CThing& thing);          // 0x0065B854 ?AddThingToVillage@CTCVillage@@QAEXAAVCThing@@@Z (Ego_r.pdb; NF168)
};
class CTCVillageMember : public CTCBase {
public:
    CTCVillage* GetPVillage() const;                       // 0x007EE540
};
class CThingManager {
public:
    CThing* GetPThingWithUID(unsigned __int64 uid);   // 0x0051ED80; NF296: PDB name, was FindThingByUID
};
struct CGameClock { unsigned char _pad[0x14]; long Day; };
class CWorld { public: unsigned char _pad[0x1c]; CGameClock* PClock; };

class CTCDummyVillagerBase : public CTCBase {
public:
};

class CTCDummyVillager : public CTCDummyVillagerBase {
public:
    long DefType;                                   // +0x0C
    CIntelligentPointer<CThingBuilding> HomeBuilding;   // +0x10
    unsigned __int64 HomeBuildingUID;               // +0x18
    CIntelligentPointer<CThingBuilding> WorkBuilding;   // +0x20
    unsigned __int64 WorkBuildingUID;               // +0x28
    CIntelligentPointer<CThingAICreature> Creature; // +0x30
    unsigned __int64 CreatureUID;                   // +0x38
    long DayToBeRecreated;                          // +0x40
    long FrameToBeRecreated;                        // +0x44
    bool Respawnable;                               // +0x48
    bool Guard;                                     // +0x49
    bool CanBeRecreated();                          // 0x0072F9E0
    CThingAICreature* CreateVillager(CTCVillage& village, const C3DVector& position, bool autoPlace);   // 0x0072F750 (WN1D: Ego_r + FableWin take the village by reference, engine/CTCDummyVillager.h; was a pointer)
    virtual void OnInitialActivate();
};

void CTCDummyVillager::OnInitialActivate()
{
    if (HomeBuildingUID) {
        CThing* thing = GetThingManager().GetPThingWithUID(HomeBuildingUID);
        if (thing) {
            if (thing->ThingType == 3)
                HomeBuilding = CIntelligentPointer<CThingBuilding>((CThingBuilding*)thing);
        } else
            Respawnable = false;
    }
    if (WorkBuildingUID) {
        CThing* thing = GetThingManager().GetPThingWithUID(WorkBuildingUID);
        if (thing) {
            if (thing->ThingType == 3)
                WorkBuilding = CIntelligentPointer<CThingBuilding>((CThingBuilding*)thing);
        } else
            Respawnable = false;
    }
    if (CreatureUID) {
        CThing* thing = GetThingManager().GetPThingWithUID(CreatureUID);
        if (thing && thing->ThingType == 1) {
            Creature = CIntelligentPointer<CThingAICreature>((CThingAICreature*)thing);
            CThingAICreature* c = Creature.Get();
            if (!IsAlive(c->WorkBuilding.Get()) && IS_THING_ALIVE(WorkBuilding)) {
                Creature->SetWorkBuilding(WorkBuilding.Get());
                CThingAICreature* creature = Creature.Get();
                if (creature->HasTC(TCI_SHOP_KEEPER))
                    creature->GetTC(TCI_SHOP_KEEPER)->OnVillageChanged();
            }
            CThingAICreature* c2 = Creature.Get();
            if (!IsAlive(c2->HomeBuilding.Get()) && IS_THING_ALIVE(HomeBuilding))
                Creature->SetHomeBuilding(HomeBuilding.Get());
            if (Thing->HasTC(TCI_VILLAGE_MEMBER)) {
                CTCVillage* village = ((CTCVillageMember*)Thing->GetTC(TCI_VILLAGE_MEMBER))->GetPVillage();
                if (village)
                    village->AddThingToVillage(*Creature.Get());
            }
        }
    }
    if ((!Creature.Get() || (Creature->IsDead())) && CanBeRecreated() && GetWorld().PClock->Day >= DayToBeRecreated &&
        Thing->HasTC(TCI_VILLAGE_MEMBER)) {
        CTCVillage* village = ((CTCVillageMember*)Thing->GetTC(TCI_VILLAGE_MEMBER))->GetPVillage();
        if (village)
            CreateVillager(*village, village->Thing->GetPos(), false);
    }
}