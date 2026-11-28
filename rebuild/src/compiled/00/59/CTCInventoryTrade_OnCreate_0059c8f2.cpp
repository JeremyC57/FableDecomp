// CTCInventoryTrade::OnCreate() -- registers the trade screen with the hero-information screen manager, fetches the trade-inventory sub-def from the owner's def, points the inventory at its inventory def, runs the base OnCreate and zeroes the category/sell/buy counts
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059C8F2, length 145 bytes. Frame-pointer size TU: optimize("y",off) + ("s",on).
// Callees: CPlayerGui::GetPHeroInfoScreensManager() const @ 0x00437CD0 (manifest "CWorld::DrawGetEnvironment", propagated;
// the body reads +0x32C), NHeroInformationScreens::CManager::RegisterScreen(const CBase*) @ 0x0066EB11,
// CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x00485815, CTCInventoryBase::SetPDef(long) @ 0x005BDB4D,
// CTCInventoryBase::OnCreate() @ 0x005C0121, the defs' slot 1 on release. Globals: the player GUI @ 0x013B8790.
// Shape: the screen argument is the null-safe conversion to the NHeroInformationScreens::CBase secondary base at +0x130
// (`neg ; sbb ; and`), pushed before the manager getter runs. The owner's def pointer is read into a local, then the sub-def
// out pointer is zeroed (`and [ebp-4],0` between the load and the null test), then the owner def is add-ref'd and released
// by hand around GetSubDef (both null-tested); the sub-def is released by hand at the end without a null test. A copied
// CDefPointer (inline copy ctor) puts the zero store before the load instead.
// Layout: CThing PDef +0x70; retail CTCInventoryBase 0x130 bytes, ParentThing +0x04; CTCInventoryTrade CategoryCount +0x160,
// ItemSellCount +0x164, ItemBuyCount +0x168 (engine header PDB +0x18C..+0x194 less 0x2C of 16-byte debug containers; the
// same shift puts CategoryIdent at the +0x170 that RemoveAllItemsFromCategory 0x0059CF49 stores); the trade def's
// inventory-def index at +0x9C (retail offset).
#pragma optimize("y", off)
#pragma optimize("s", on)
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long m_refCount;                            // +0x04
};
// agentNF15: the pointee is held non-const whatever T is (engine/CDefPointer.h stores CDefPointeeBase*), so the
//   CDefPointer<const T> out slots of the const def lookups keep the landed member code.
template <class T> struct CDefNonConst { typedef T Type; };
template <class T> struct CDefNonConst<const T> { typedef T Type; };
template <class T> class CDefPointer { public:
    typename CDefNonConst<T>::Type* Object;
    T* operator->() const { return Object; }
};
class CCreatureDef : public CDefPointeeBase { public:
    unsigned char _pad08[0x9c - 0x08];
    long InventoryDefIndex;                     // +0x9c
};
class CDefClassBase : public CDefPointeeBase { public:
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x00485815 GetSubDef<CCreatureDef> (Ego_r.pdb member template)
};
class CThing { public:
    unsigned char _pad00[0x70];
    CDefPointer<CDefClassBase> PDef;            // +0x70
};

namespace NHeroInformationScreens {
class CBase { public:                                  // vtable 0x0123A3E0
    virtual void v00();
    virtual void v01();
    virtual void v02();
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

// Naming (NF481 gen): 0x005C0121 ?OnCreate@CTCInventoryBase@NInventory@@UAEXXZ (was ?OnCreate@CTCInventoryBase_Trade@@UAEXXZ, MEMBER)
namespace NInventory { class CTCInventoryBase { public: virtual void OnCreate(void); }; }  // NF481: PDB declaration (bodiless, r3)
struct CTCInventoryBase_Trade {               // retail 0x130 bytes
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void OnCreate();                    // slot 4
    CThing* ParentThing;                        // +0x04
    unsigned char _pad08[0x130 - 0x08];
    void SetPDef(long globalDefIndex);          // 0x005BDB4D
};
class CTCInventoryTrade : public CTCInventoryBase_Trade, public NHeroInformationScreens::CBase {
public:
    unsigned char _pad_0x134[0x160 - 0x134];
    long CategoryCount;                         // +0x160
    long ItemSellCount;                         // +0x164
    long ItemBuyCount;                          // +0x168
    virtual void OnCreate();
};

void CTCInventoryTrade::OnCreate()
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
    CCreatureDef* tradeDef = const_cast<CCreatureDef*>(def.Object);
    SetPDef(tradeDef->InventoryDefIndex);
    reinterpret_cast<NInventory::CTCInventoryBase*>(this)->NInventory::CTCInventoryBase::OnCreate();
    CategoryCount = 0;
    ItemSellCount = 0;
    ItemBuyCount = 0;
    if (--tradeDef->m_refCount == 0)
        tradeDef->Destroy();
}