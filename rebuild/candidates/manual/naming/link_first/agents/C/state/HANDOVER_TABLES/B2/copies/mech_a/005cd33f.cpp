// CTCInventoryStats::OnCreate() -- register the stats screen with the hero-information screen manager, point the inventory at the owner's CCreatureDef StatsScreenInventory def, run the base OnCreate and cache the owner's hero-experience (TC 0x68) and hero-stats (TC 4) components
// Grade: RELOCATION_MATCH -- the real GetSubDef body (size 246 -> 244) plus the GetInterface entry pick written as the
// ternary `((it == map->last || typeId < it->type) ? map->last : it)->component` (retry 10b20 lever): the two reads of
// map->last outweigh `this` in the esi/edi tie, giving retail this=edi (edi pushed at entry) and thingDef/owner=esi.
// Leaf: OnCreate
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x44 - 0x21] removed re-padded by-value maps +8.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CD33F, length 244 bytes, plain `ret`. Frame-pointer size TU: optimize("s",on).
// Callees: CPlayerGui::GetPHeroInfoScreensManager() const @ 0x00437CD0 on (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) (0x013B8790), NHeroInformationScreens::
// CManager::RegisterScreen(const CBase*) @ 0x0066EB11, CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*)
// @ 0x00485815, CTCInventoryBase::SetPDef(long) @ 0x005BDB4D, CTCInventoryBase::OnCreate() @ 0x005C0121, std::bitset::test
// @ 0x00410DE0 on the owner's UsingComponents (+0x20), the const component-map LowerBound @ 0x004365B0, the defs' slot 1 on
// release.
// Shape: the landed CTCInventoryExperience::OnCreate (0x0057713F) / CTCInventoryTrade::OnCreate (0x0059C8F2) def dance (the
// null-safe conversion to the CBase secondary base, the owner def add-ref'd and released by hand around GetSubDef, the sub-def
// released without a null test at the end); each component is the landed GetInterface bitset-test + const LowerBound shape
// with the owner re-read, the size-optimised `push 68h ; pop ebx` constant serving the test and the key.
// Layout: CThing PDef +0x70; CCreatureDef StatsScreenInventory retail +0x90 (PDB +0xA0); retail CTCInventoryBase 0x130 bytes
// with CBase at +0x130; CTCInventoryStats CreaturesKilled +0x134 (12-byte map), pMannequin +0x140, UseMannequin +0x144,
// lastCategoryIdx +0x148, pTCHeroExperience +0x14c, pTCHeroStats +0x150 (PDB minus 0x18).
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
FABLE_FORCEINLINE bool DecRefToZero(long& count) { return --count == 0; }
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long m_refCount;                            // +0x04
    void Release() { if (DecRefToZero(m_refCount)) Destroy(); }
};
template <class T> class CDefPointer { public:
    T* Object;
    T* operator->() const { return Object; }
};
class CCreatureDef : public CDefPointeeBase { public:
    unsigned char _pad08[0x90 - 0x08];
    long StatsScreenInventory;                  // +0x90 (PDB +0xA0)
};
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
struct CDefSubRef { long DefIndex; };
class CDefinitionManager { public:
    CDefPointer<CDefPointeeBase> GetDef(long index);    // 0x009ADA10 (hidden result)
};
class CDefClassBase : public CDefPointeeBase { public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual const CDefSubRef* FindSubDef(const CCharString& typeName);   // slot 14 (+0x38)
    unsigned char _pad08[0x1c - 0x08];
    CDefinitionManager* DefManager;                     // +0x1c
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x00485815 GetSubDef<CCreatureDef> (Ego_r.pdb member template)
};
// 0x00485815 CDefClassBase::GetSubDef<CCreatureDef>, the retail body: look the sub def up by its class name, fetch it from
// the definition manager and assign it into *out (addref/release); only *out is written, so the caller's def word does
// not escape the call.
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>* outConst) const
{
    CDefClassBase* self = const_cast<CDefClassBase*>(this);
    CDefPointer<CCreatureDef>* out = reinterpret_cast<CDefPointer<CCreatureDef>*>(outConst);
    const CDefSubRef* sub = self->FindSubDef(CCharString("CCreatureDef"));
    if (!sub)
        return false;
    CCreatureDef* def;
    {
        CDefPointer<CDefPointeeBase> fetched = self->DefManager->GetDef(sub->DefIndex);
        def = (CCreatureDef*)fetched.Object;
        if (def)
            ++def->m_refCount;
        if (fetched.Object) {
            fetched.Object->Release();
            fetched.Object = 0;
        }
    }
    if (out->Object != def) {
        if (out->Object) {
            out->Object->Release();
            out->Object = 0;
        }
        out->Object = def;
        if (def)
            ++def->m_refCount;
    }
    if (def)
        def->Release();
    return true;
}
#pragma auto_inline(on)
class CTCBase;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad00[0x20];
    std::bitset<274> UsingComponents;              // +0x20
    CInterfaceMap Components;                   // +0x44
    unsigned char _pad54[0x1c];
    CDefPointer<CDefClassBase> PDef;            // +0x70
    template <class T> FABLE_FORCEINLINE void GetInterface(long typeId, T** out) const
    {
        if (UsingComponents.test(typeId)) {
            ETCInterfaceType type = (ETCInterfaceType)(typeId);
            const CInterfaceMap* map = &Components;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            *out = (T*)((it == map->end() || typeId < it->first) ? map->end() : it)->second;
        }
    }
};
namespace NHeroInformationScreens {
class CBase { public:                                  // vtable 0x0123A3E0 (its vptr is the +0x130 word)
    virtual void v00();
};
class CManager { public:
    void RegisterScreen(const CBase& screen);   // 0x0066EB11
};
}
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const;   // 0x00437CD0
};
class CTCHeroExperience;
class CTCHeroStats;
// Naming (NF481 gen): 0x005C0121 ?OnCreate@CTCInventoryBase@NInventory@@UAEXXZ (was ?OnCreate@CTCInventoryBase_Stats@@UAEXXZ, MEMBER)
namespace NInventory { class CTCInventoryBase { public: virtual void OnCreate(void); }; }  // NF481: PDB declaration (bodiless, r3)
struct CTCInventoryBase_Stats {                 // retail 0x130 bytes
    virtual void OnCreate();                    // slot 4
    CThing* ParentThing;                        // +0x04
    unsigned char _pad08[0x130 - 0x08];
    void SetPDef(long globalDefIndex);          // 0x005BDB4D
};
class CTCInventoryStats : public CTCInventoryBase_Stats, public NHeroInformationScreens::CBase {
public:
    unsigned char      CreaturesKilled[0xc];    // +0x134 map<unsigned long, long>
    CThing*            pMannequin;              // +0x140
    bool               UseMannequin;            // +0x144
    long               lastCategoryIdx;         // +0x148
    CTCHeroExperience* pTCHeroExperience;       // +0x14c
    CTCHeroStats*      pTCHeroStats;            // +0x150
    virtual void OnCreate();
};

void CTCInventoryStats::OnCreate()
{
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefClassBase* thingDef = ParentThing->PDef.Object;
    CDefPointer<const CCreatureDef> def;
    def.Object = 0;
    if (thingDef)
        ++thingDef->m_refCount;
    thingDef->GetSubDef(&def);
    if (thingDef && --thingDef->m_refCount == 0)
        thingDef->Destroy();
    SetPDef(def->StatsScreenInventory);
    reinterpret_cast<NInventory::CTCInventoryBase*>(this)->NInventory::CTCInventoryBase::OnCreate();
    ParentThing->GetInterface(0x68, &pTCHeroExperience);
    ParentThing->GetInterface(4, &pTCHeroStats);
    const_cast<CCreatureDef*>(def.Object)->Release();
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
