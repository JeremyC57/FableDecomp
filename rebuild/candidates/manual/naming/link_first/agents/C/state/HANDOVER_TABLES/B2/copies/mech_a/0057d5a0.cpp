// CTCHeroStats::FrameUpdate() -- per-frame hero bookkeeping: region time, fatness decay, stamina and health refills, weapon augmentation regeneration, speed multiplier expiry and drunkenness
// Leaf: FrameUpdate
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057D5A0, 798 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`, as the landed SetAge 0x0057B05F).
// Callees: CTCBase::GetWorldMap() @ 0x00686D30, CWorldMap::GetCurrentRegionNumber() @ 0x004FB150,
//          CTCHeroStats::UpdateAppearanceStats(bool) @ 0x0057D23B (descriptive name), CTCBase::GetDefinitionManager() @ 0x006869D0,
//          CTCHeroStats::SetFatness(float) @ 0x0057B169, CTCHeroStats::GetFatnessReducingFrequencyInFrames() @ 0x0057A60A,
//          std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound @ 0x0040F020 / const @ 0x004365B0,
//          GFGetCurrentFrame() @ 0x0049D870, _ftol @ 0x00BFEA70, CThing virtual slot 59 (+0xEC, ModifyHealth(float, bool)),
//          CBaseIntelligentPointer::GetPItem() @ 0x00A01B50, IS_THING_ALIVE(CThing* const&) @ 0x00436380,
//          CTCObjectAugmentations::GetHealthToAddThisFrame() @ 0x00766260 / GetStaminaToAddThisFrame() @ 0x00766330,
//          CTCHaste::UnsetActionSpeedMultiplier(void*) @ 0x0058148D (Ego_r.pdb; was the made-up RemoveMultiplier(CTCHeroStats*)), CTCHeroStats::ProcessDrunkenness() @ 0x0057CB7E.
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Shape: interfaces 0xA7 (a component whose +0xC byte blocks stamina refill), 0x93 (presence only), 0x13
// CTCInventoryWeapons (active melee +0x134 / ranged +0x141 weapon pointers, const pick), 0xBF CTCObjectAugmentations
// (const pick), 0x8C CTCHaste (out pointer zero-initialised). The const pick is `found = (it != last && !(k < it->type)) ? it
// : last` (the if-form puts found in ecx instead of the map register). The 0x93 presence test only runs when 0xA7 is
// present. IS_THING_ALIVE gets a same-TU read-only stand-in (it takes the weapon local's address): without it the
// interface key cannot share the melee weapon's frame word (frame 0x14 v 0x10).
// Layout: retail CTCHeroStats sits below the PDB (engine/CTCHeroStats.h): Fatness +0x38 (PDB +0x40), Stamina +0x58,
// MaxStamina +0x5C, FramesUntilStaminaRefills +0x60, FramesUntilHealthRefills +0x64, ScriptOverridePreventStaminaRefill
// +0x68, FramesUntilFatnessReduces +0x6C, FramesLeftForSpeedMultiplier +0x94 (PDB +0x9C), RegionTime +0x124 (PDB +0x130).
#include "fable_compiler.h"
#pragma optimize("s", on)

class CTCBase;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual void ModifyHealth(float amount, bool showEffect);   // slot 59 (+0xEC)
    unsigned char _pad_0x04[0x1C];
    std::bitset<274> m_present;                         // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    bool HasTC(long type) const { return m_present.test(type); }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long wanted)
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || wanted < it->first)
                it = map->end();
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool PeekInterface(T** out, long wanted) const
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            const CInterfaceMap::value_type* found = (it != map->end() && !(wanted < it->first)) ? it : map->end();
            *out = (T*)found->second;
            return true;
        }
        return false;
    }
};

template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);
#pragma auto_inline(off)
// NF196 (2026-11-20, q6447): IS_THING_ALIVE<const CThing*> (0x00436380, FableWin.pdb 0x01AE3C10 ??$IS_THING_ALIVE@PBVCThing@@@@YI_NABQBVCThing@@@Z)
// with the retail body visible in this TU (an inline explicit specialisation kept out of line, byte-identical to the landed owner
// 0x00436380); was the strong same-TU stand-in ?IS_THING_ALIVE_00436380@@YI_NABQAVCThing@@@Z (`thing != 0 && thing->HasTC(0)`).
// CThing's dead bit is the low bit of the byte at +0x91 (no member in this local model).
template <> inline __declspec(noinline) bool __fastcall IS_THING_ALIVE<const CThing*>(const CThing* const& thing)
{
    if (thing != 0) {
        if (!(reinterpret_cast<const unsigned char*>(thing)[0x91] & 1))
            return true;
    }
    return false;
}
#pragma auto_inline(on)

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

#pragma pack(push, 1)
class CTCInventoryWeapons { public:                         // interface 0x13
    unsigned char       _pad_0x00[0x134];
    CIntelligentPointer<CThing> PActiveMeleeWeapon;          // +0x134
    long                ActiveMeleeWeaponDefIndex;   // +0x13C
    bool                MeleeWeaponCarriedOnLoad;    // +0x140
    CIntelligentPointer<CThing> PActiveRangedWeapon;         // +0x141
};
#pragma pack(pop)

class CTCObjectAugmentations { public:                      // interface 0xBF
    long GetHealthToAddThisFrame() const;                  // 0x00766260
    long GetStaminaToAddThisFrame() const;                 // 0x00766330
};

struct CStaminaRefillBlocker {                       // interface 0xA7
    unsigned char _pad_0x00[0xC];
    bool          BlockStaminaRefill;                // +0x0C
};

class CTCHeroStats;
class CTCHaste { public:                                    // interface 0x8C
    void UnsetActionSpeedMultiplier(void* key);      // 0x0058148D, Ego_r.pdb ?UnsetActionSpeedMultiplier@CTCHaste@@QAEXPAX@Z
};

class CWorldMap { public:
    long GetLoadedRegion() const;                   // 0x004FB150
};

struct CLongVector {                                 // std::vector<long> (retail 12 bytes)
    long* _M_start;
    long* _M_finish;
    long* _M_end_of_storage;
    unsigned int size() const { return _M_finish - _M_start; }
    long& operator[](unsigned int n) { return _M_start[n]; }
};

class CHeroStatsDef { public:
    unsigned char _pad_0x00[0x48];
    float         SecondsBetweenHealthRefills;       // +0x48
    long          StaminaRefillAmount;               // +0x4C
    long          HealthRefillAmount;                // +0x50
    unsigned char _pad_0x54[0x30];
    float         FatnessReduction;                  // +0x84
};

class CGameDefinitionManager { public:
    unsigned char  _pad_0x00[0xDC];
    CHeroStatsDef* PHeroStatsDef;                    // +0xDC CDefPointer<const CHeroStatsDef>::Object
};

class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};                 // 0x0049D870
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCHeroStats stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCHeroStats : public CTCBase {
    unsigned char _pad_0xc[0x38 - 0xc];   // NF483: the derived model's own bytes from sizeof(base)
 public:
    float         Fatness;                           // +0x038 (PDB +0x40)
    unsigned char _pad_0x03c[0x1C];
    long          Stamina;                           // +0x058 (PDB +0x60)
    long          MaxStamina;                        // +0x05C
    long          FramesUntilStaminaRefills;         // +0x060
    long          FramesUntilHealthRefills;          // +0x064
    bool          ScriptOverridePreventStaminaRefill;   // +0x068
    long          FramesUntilFatnessReduces;         // +0x06C (PDB +0x74)
    unsigned char _pad_0x070[0x24];
    long          FramesLeftForSpeedMultiplier;      // +0x094 (PDB +0x9C)
    unsigned char _pad_0x098[0x8C];
    CLongVector   RegionTime;                        // +0x124 (PDB +0x130)

    const CHeroStatsDef* GetHeroStatsDef() const { return GetDefinitionManager().PHeroStatsDef; }
    void UpdateAppearanceStats(bool force);          // 0x0057D23B
    void SetFatness(float fatness);                  // 0x0057B169
    private:
    long GetFatnessReducingFrequencyInFrames() const;
    public:
   // 0x0057A60A
    void ProcessDrunkenness();                       // 0x0057CB7E
    void FrameUpdate();
};

void CTCHeroStats::FrameUpdate()
{
    long region = GetWorldMap().GetLoadedRegion();
    if (region >= 0 && region < RegionTime.size())
        ++RegionTime[region];
    UpdateAppearanceStats(false);
    --FramesUntilFatnessReduces;
    if (FramesUntilFatnessReduces <= 0) {
        SetFatness(Fatness - GetHeroStatsDef()->FatnessReduction);
        FramesUntilFatnessReduces = GetFatnessReducingFrequencyInFrames();
    }
    if (!ScriptOverridePreventStaminaRefill) {
        CStaminaRefillBlocker* blocker;
        if (!(ParentThing->GetInterface(&blocker, 0xA7) && (blocker->BlockStaminaRefill || ParentThing->HasTC(0x93)))) {
            --FramesUntilStaminaRefills;
            if (FramesUntilStaminaRefills <= 0) {
                long fps = CMainGameComponent::GetConstantFPS();
                if (CWorld::GetFrame() % fps == 0)
                    Stamina += GetHeroStatsDef()->StaminaRefillAmount;
                if (Stamina < 0)
                    Stamina = 0;
                else if (Stamina > MaxStamina)
                    Stamina = MaxStamina;
                FramesUntilStaminaRefills = 0;
            }
        }
    }
    CThing* thing = ParentThing;
    --FramesUntilHealthRefills;
    if (FramesUntilHealthRefills <= 0) {
        long amount = GetHeroStatsDef()->HealthRefillAmount;
        if (amount != 0)
            thing->ModifyHealth((float)amount, true);
        FramesUntilHealthRefills = (long)(CMainGameComponent::GetConstantFPS() * GetHeroStatsDef()->SecondsBetweenHealthRefills);
    }
    CTCInventoryWeapons* weapons;
    if (ParentThing->PeekInterface(&weapons, 0x13)) {
        const CThing* melee = weapons->PActiveMeleeWeapon.GetPItem();
        const CThing* ranged = weapons->PActiveRangedWeapon.GetPItem();
        CTCObjectAugmentations* augmentations;
        if (IS_THING_ALIVE(melee) && melee->PeekInterface(&augmentations, 0xBF)) {
            thing->ModifyHealth((float)augmentations->GetHealthToAddThisFrame(), false);
            if (!ScriptOverridePreventStaminaRefill)
                Stamina += augmentations->GetStaminaToAddThisFrame();
        }
        if (IS_THING_ALIVE(ranged) && ranged->PeekInterface(&augmentations, 0xBF)) {
            thing->ModifyHealth((float)augmentations->GetHealthToAddThisFrame(), false);
            if (!ScriptOverridePreventStaminaRefill)
                Stamina += augmentations->GetStaminaToAddThisFrame();
        }
        if (Stamina < 0)
            Stamina = 0;
        else if (Stamina > MaxStamina)
            Stamina = MaxStamina;
    }
    long& speedFrames = FramesLeftForSpeedMultiplier;
    if (speedFrames > 0 && --speedFrames <= 0) {
        CTCHaste* haste = 0;
        ParentThing->GetInterface(&haste, 0x8C);
        haste->UnsetActionSpeedMultiplier(this);
    }
    ProcessDrunkenness();
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
