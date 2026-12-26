// CAIStateGroup_VillageTaskPickCrops::IsRunnable() -- in working hours, ask the creature's village for a crop
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// field for this creature; runnable (and the field remembered in PTaskThing) when one is offered.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00940180, length 182 bytes (+ int3 padding).
// Callees: CAIStateGroup_WorkBase::IsInSchoolHours @ 0x00940120 (manifest name; the work-hours test),
// CVectorMap::LowerBound @ 0x004365B0 (inlined out-parameter GetInterface, villager 0x23 = bit 3 of +0x24; the
// miss path reads the never-written slot), GFGetPVillageInterface @ 0x007EE540 (__fastcall; the inline villager
// accessor calls it once on the hit path with the result unused), CTCVillage::GetCropField(CThing*) @ 0x006590E4
// (manifest "_Umove<EWeaponClass*>" propagated), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (the converting
// temporary, CIntelligentPointer<CVillageTaskPickCrops> vtable 0x0128B0A0) on PTaskThing +0x14.
// Shape: the villager accessor is an inline helper (component kept in esi); the village is not null-tested; the
// creature argument is pushed before the village call (object expression evaluated after the argument).
// No engine-header member names beyond the padding; local model.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#include "fable_compiler.h"
class CTCBase;
struct CTCVillager;
class CTCVillage;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class CThing : public CBaseObject { public:
    unsigned char _pad0[0x20 - 0x08];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CBaseObject;
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CVillageTaskPickCrops
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CVillageTaskBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"
#include "engine/CVillageTaskPickCrops.h"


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
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};

class CTCVillage { public:
    CThing* GetCropField(CThing* creature);     // 0x006590E4
};

// inline villager accessor: the out-parameter lookup plus the village check on the hit path
FABLE_FORCEINLINE CTCVillager* GetVillagerTC(CThing* creature)
{
    CTCVillager* villager;
    if (creature->GetInterface(&villager, 0x23))
        ((CTCVillageMember*)villager)->GetPVillage();
    return villager;
}

struct CAIStateGroup_WorkBase : CAIStateGroupBase {
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00940120 ?IsTimeForWork@CAIStateGroup_VillageTaskPickCrops@@IBE_NXZ (was ?IsInSchoolHours@CAIStateGroup_WorkBase@@QAE_NXZ)
struct CAIStateGroup_VillageTaskPickCrops : CAIStateGroup_WorkBase {
    CIntelligentPointer<CVillageTaskPickCrops> PTaskThing;        // +0x14 (vtable 0x0128B0A0)
    virtual bool IsRunnable();
 protected: bool IsTimeForWork() const; public:  };

bool CAIStateGroup_VillageTaskPickCrops::IsRunnable()
{
    if (reinterpret_cast<const CAIStateGroup_VillageTaskPickCrops*>(this)->IsTimeForWork()) {
        CTCVillager* villager = GetVillagerTC(PBrain->PCreature);
        CThing* field = ((CTCVillageMember*)villager)->GetPVillage()->GetCropField(PBrain->PCreature);
        if (field != 0) {
            PTaskThing = (CVillageTaskPickCrops*)field;
            return true;
        }
    }
    return false;
}
