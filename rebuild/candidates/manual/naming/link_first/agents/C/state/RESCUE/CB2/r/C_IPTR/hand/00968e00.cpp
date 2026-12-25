// CAIStateGroup_TavernKeeper::IsRunnable() -- for a village member with a live pub (adopted from the creature's workplace when needed) and a live or newly found bar, register the creature as the bar's keeper.
// Leaf: ?IsRunnable@CAIStateGroup_TavernKeeper@@MAE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00968E00, length 416 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface: 0x23 villager = bit 3 of +0x24; 0xb9 tavern bar =
// bit 25 of +0x34, miss path reads the never-written key slot), GFGetPVillageInterface @ 0x007EE540 (__fastcall),
// CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10
// (CIntelligentPointer<CThingBuilding> vtable 0x01244344, CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0),
// CAIStateGroup_TavernKeeper::GetBar @ 0x00968650.
// Layout: engine/CAIStateGroup_TavernKeeper.h (PJug +0x14, PBar +0x1c, PPub +0x24) over the landed local CAIStateGroupBase
// model; the creature's workplace intelligent pointer at +0x170 as the landed CAIStateGroup_TavernServer::IsRunnable
// (0x00967650) models it.
// Shape: the workplace is reached through an inline `GetCreature()` getter and a cast to the creature view (retail
// `lea ecx,[eax+170h]`; the direct member chain gives `add ecx,170h`); one nested `if` with a single `return false`.
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing;
class CBaseObject;
class CThingBuilding;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
// The (T*) constructor of CIntelligentPointer<CThingBuilding> (0x0050F380) on the incomplete CThingBuilding: the header's body
// static_casts to CBaseObject, so the row supplies the same body (base ctor, vptr 0x01244344, SetPItem) for this instantiation.
template<> inline CIntelligentPointer<CThingBuilding>::CIntelligentPointer(CThingBuilding* pointer) { SetPItem((CBaseObject*)pointer); }

#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
struct CIntelligentPointerCreature : CBaseIntelligentPointer {     // CIntelligentPointer<CThingAICreature> (vtable 0x0123E7E0)
    virtual void v00();
    CIntelligentPointerCreature(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerCreature& operator=(const CIntelligentPointerCreature& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}
class CTCVillage;
struct CTCVillager;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)
class CTCTavernBar { public:                           // interface 0xb9
    unsigned char _pad[0x18];
    CIntelligentPointerCreature PKeeper;        // +0x18
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;
    unsigned char Enabled;
    unsigned char _pad_0x13;
    CThing* GetCreature() const { return PBrain->PCreature; }
};
struct CAIStateGroup_TavernKeeper : CAIStateGroupBase {
    CBaseIntelligentPointer PJug;               // +0x14 CIntelligentPointer<CThingObject>
    CBaseIntelligentPointer PBar;               // +0x1c CIntelligentPointer<CThingObject>
    CIntelligentPointer<CThingBuilding> PPub;   // +0x24 (vtable 0x01244344)
    bool GetBar();                              // 0x00968650
    protected:
    virtual bool IsRunnable();
    public:
};

bool CAIStateGroup_TavernKeeper::IsRunnable()
{
    CTCVillager* villager;
    if (PBrain->PCreature->GetTC(TCI_VILLAGE_MEMBER, &villager)) {
        CTCVillage* village = ((CTCVillageMember*)villager)->GetPVillage();
        if (!IS_THING_ALIVE(PPub))
            PPub = CIntelligentPointer<CThingBuilding>(((CThingBuilding*)((CThingAICreature*)GetCreature())->PWorkplace.GetPItem()));
        if (IS_THING_ALIVE(PPub) && village != 0 && (IS_THING_ALIVE(PBar) || GetBar())) {
            CTCTavernBar* bar;
            ((CThing*)PBar.GetPItem())->GetTC(TCI_TAVERN_BAR, &bar);
            bar->PKeeper = CIntelligentPointerCreature(PBrain->PCreature);
            return true;
        }
    }
    return false;
}