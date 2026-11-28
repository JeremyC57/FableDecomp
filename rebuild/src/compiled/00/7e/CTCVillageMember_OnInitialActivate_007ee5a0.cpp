// CTCVillageMember::OnInitialActivate() -- re-attaches the owner to the village recorded by UID when it is not already attached, and (with the village-member check enabled) looks for a village when an owner that needs one has none recorded
// Leaf: ?OnInitialActivate@CTCVillageMember
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EE5A0, 182 bytes (plain `ret`); CTCVillageMember vtable 0x0124007C slot 6
// (CTCBase::OnInitialActivate). Ego_r.pdb `?OnInitialActivate@CTCVillageMember@@UAEXXZ`.
// Callees: CTCBase::GetThingManager() 0x00686AE0; CThingManager::GetPThingWithUID(unsigned __int64) 0x0051ED80; CVectorMap<
//          ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (inlined GetInterface, interface 0x22 = word 1 bit 2);
//          CTCVillageMember::GetPVillage() const 0x007EE540 (Ego_r.pdb name; most landed callers spell it as the global
//          `__fastcall` GFGetPVillageInterface); CTCVillage::AddThingToVillage(CThing&) 0x0065B854 (Ego_r.pdb signature);
//          CTCBase::GetThingSearchTools() 0x00686D80; CThingSearchTools::GetPFirstThing<CThingFilter_HasTC, CThingVillage>(
//          const CThingFilter_HasTC&, CThingVillage**) const 0x007EE660 (its result unused: the release build keeps only the
//          search of a debug check). Global: the village-member check flag 0x013B86D8.
// Layout: CTCVillageMember (Ego_r.pdb, retail equal): ParentThing +0x04, PDef +0x0c, PVillage +0x10, VillageUID +0x18
//         (unsigned __int64); CVillageMemberDef NeedsVillageToFunctionCorrectly +0x25.
// Shape: the village comes from the unchecked out-parameter GetInterface (the absent arm reads the lookup key's frame
//        word); the 64-bit UID is tested with `or` of its halves (twice, the second re-read); the search filter is a
//        one-word temporary holding the interface type, passed with the out pointer's address.
class CTCBase;
class CTCVillage;

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingVillage : public CThing { public: };

class CTCVillage { public:
    void AddThingToVillage(CThing& thing);      // 0x0065B854
};
class CThingManager { public:
    CThing* GetPThingWithUID(unsigned __int64 uid);   // 0x0051ED80
};
class CThingFilter_HasTC { public:
    long Type;                                  // ETCInterfaceType
    CThingFilter_HasTC(long type) : Type(type) {}
};
class CThingSearchTools { public:
    template <class TFilter, class TThing> bool GetPFirstThing(const TFilter& filter, TThing** out) const;   // 0x007EE660
};
extern bool g_bCheckVillageMembers_013b86d8;    // 0x013B86D8

class CVillageMemberDef { public:
    unsigned char _pad_0x00[0x25];
    bool          NeedsVillageToFunctionCorrectly;   // +0x25
};

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCVillageMember stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCVillageMember : public CTCBase { public:
    CVillageMemberDef* PDef;                    // +0x0c CDefPointer<const CVillageMemberDef>::Object
    unsigned char      PVillage[0x8];           // +0x10 CIntelligentPointer<CThing>
    unsigned __int64   VillageUID;              // +0x18
    CTCVillage* GetPVillage() const;            // 0x007EE540
    void OnInitialActivate();
};

void CTCVillageMember::OnInitialActivate()
{
    if (VillageUID != 0) {
        CThing* villageThing = GetThingManager().GetPThingWithUID(VillageUID);
        if (villageThing) {
            CTCVillage* village;
            villageThing->GetTC(TCI_VILLAGE, &village);
            if (village != GetPVillage())
                village->AddThingToVillage(*ParentThing);
        }
    }
    if (g_bCheckVillageMembers_013b86d8 && VillageUID == 0 && PDef && PDef->NeedsVillageToFunctionCorrectly) {
        const CThingVillage* village;           // Ego_r / FableWin GetPFirstThing<HasTC, const CThingVillage> (naming wave 24)
        GetThingSearchTools().GetPFirstThing(CThingFilter_HasTC(0x22), &village);
    }
}