// CTCInventoryStats::OnCreate() -- register the stats screen with the hero-information screen manager, point the inventory at the owner's CCreatureDef StatsScreenInventory def, run the base OnCreate and cache the owner's hero-experience (TC 0x68) and hero-stats (TC 4) components
// Grade: RELOCATION_MATCH -- the real GetSubDef body (size 246 -> 244) plus the GetInterface entry pick written as the
// ternary `((it == map->last || typeId < it->type) ? map->last : it)->component` (retry 10b20 lever): the two reads of
// map->last outweigh `this` in the esi/edi tie, giving retail this=edi (edi pushed at entry) and thingDef/owner=esi.
// Leaf: ?OnCreate@CTCInventoryStats@@UAEXXZ
// Inline-budget: __forceinline on GetInterface -- Fable.exe has it expanded here; measured one mark at a time: with plain inline this function's bytes change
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
// null-safe conversion to the CBase secondary base, a copy of the owner's def handle around GetSubDef, the sub-def
// released without a null test at the end); each component is the landed GetInterface bitset-test + const LowerBound shape
// with the owner re-read, the size-optimised `push 68h ; pop ebx` constant serving the test and the key.
// Layout: CThing PDef +0x70; CCreatureDef StatsScreenInventory retail +0x90 (PDB +0xA0); retail CTCInventoryBase 0x130 bytes
// with CBase at +0x130; CTCInventoryStats CreaturesKilled +0x134 (12-byte map), pMannequin +0x140, UseMannequin +0x144,
// lastCategoryIdx +0x148, pTCHeroExperience +0x14c, pTCHeroStats +0x150 (PDB minus 0x18).
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
class CTCBase;
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad00[0x20];
    std::bitset<274> UsingComponents;              // +0x20
    CInterfaceMap Components;                   // +0x44
    unsigned char _pad54[0x1c];
    CDefPointer<CDefClassBase> PDef;            // +0x70
    CDefPointer<CDefClassBase> GetPBaseDef() const { return PDef; }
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
    CDefPointer<const CCreatureDef> def;
    ParentThing->GetPBaseDef()->GetSubDef(&def);
    SetPDef(def->StatsScreenInventory);
    reinterpret_cast<NInventory::CTCInventoryBase*>(this)->NInventory::CTCInventoryBase::OnCreate();
    ParentThing->GetInterface(0x68, &pTCHeroExperience);
    ParentThing->GetInterface(4, &pTCHeroStats);
}