// Leaf: ?UseAbility@CThingCreatureBase@@QAEXJM@Z
// CThingCreatureBase::UseAbility(long abilityDefIndex, float buttonPressure) -- pass the button pressure to the ranged-attacks component (if any), fetch the ability's def and hand it to the creature's virtual ability handler
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00665510, 135 bytes (`ret 8`).
// Callees: CInterfaceMap::LowerBound @ 0x0040F020, CTCHeroRangedAttacks::SetButtonPressure(float) @ 0x007899E0,
//   CThing::GetDefinitionManager @ 0x004C7990 (label "CViewBase::GetDisplayEngine" propagated),
//   CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) @ 0x0043FFA0 (byte-twin label
//   GetDef<CThingPhysicalSwitchDef>), CThingCreatureBase virtual slot 72 (+0x120, 0x0066A4E0, manifest "vfunc_72").
// Layout: retail CThing: interface bitset +0x20 (TC 0x81 = CTCHeroRangedAttacks: word +0x30 bit 1), CVectorMap +0x44.
//   The def is ref counted (count +4, virtual Destroy slot 1).
// Shape: the ranged component through the out-pointer GetInterface (`mov eax,[eax+4] ; push ecx ; mov ecx,eax`; the
//   HasTC + GetTC spelling loads it straight into ecx); the def pointer lives in the dead pressure argument slot; its release is the inline CDefPointer dtor
//   (`dec [esi+4] ; jne ; call [vtbl+4]`).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CGameDefinitionManager.h"
class CCreatureAbilityDef : public CParentDefClassBase { };  // members not read here
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
long TmplSink_s7_0(const void* self, long seen);   // stand-in: the work LowerBound does (outside the bytes graded here)
class CTCHeroRangedAttacks { public:
    void SetButtonPressure(float pressure);     // 0x007899E0
};
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C7990 ?PeekDefinitionManager@CThing@@QBEABVCGameDefinitionManager@@XZ (was ?GetDefinitionManager@CThing@@QAEPAVCDefinitionManager@@XZ)
class CGameDefinitionManager;
class CThing { public:
    virtual void v00();
    unsigned char _pad04[0x20 - 0x04];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        long type = interfaceType;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return (T*)it->second;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
    bool HasTC(long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            return true;
        return false;
    }
 public: CGameDefinitionManager const& PeekDefinitionManager() const; };

class CThingCreatureBase : public CThing { public:
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
protected:
    virtual bool SetActionForMelee(const CCreatureAbilityDef& def);   // slot 72 (+0x120) 0x0066A4E0 (FableWin MAE)
public:
    void UseAbility(long abilityDefIndex, float buttonPressure);
};

void CThingCreatureBase::UseAbility(long abilityDefIndex, float buttonPressure)
{
    CTCHeroRangedAttacks* ranged;
    if (GetInterface(&ranged, 0x81))
        ranged->SetButtonPressure(buttonPressure);
    CDefPointer<const CCreatureAbilityDef> def;
    PeekDefinitionManager().GetDef(abilityDefIndex, &def);
    SetActionForMelee(*def);
}
