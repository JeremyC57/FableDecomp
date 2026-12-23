// CTCInventoryTrade::CTCInventoryTrade(CThing* thing) -- constructor: inventory base and hero-information-screen base, own vtables, empty trade containers, cleared counters, no warning and no trophy use pending, an empty special-item string and no open trade menu
// Leaf: ??0CTCInventoryTrade
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x005BFF07 ??0CTCInventoryBase@NInventory@@QAE@AAVCThing@@@Z (was ??0CTCInventoryBase@NInventory@@QAE@PAVCThing@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059EB0C, 316 bytes (`ret 4`); the manifest row says "CTCVillage::CTCVillage"
// (wrong: the two vtable stores are CTCInventoryTrade's primary 0x01253034 and its NHeroInformationScreens::CBase side
// 0x0125301C at +0x130, as in the landed dtor 0x0059EC48 that follows it).
// Callees: NInventory::CTCInventoryBase::CTCInventoryBase(CThing*) 0x005BFF07; NHeroInformationScreens::CBase::CBase()
//          0x0066E734; list<long>::list(const allocator&) 0x0042AB58; the STLport map default ctors (manifest
//          "CDisplayManager::CopyBackBufferToTexture" is propagated across the byte twins): CComponent-to-(long, long)
//          0x005B2706, CComponent-to-CList 0x005B2724, map<long, long> 0x004DF86C, CComponent-to-(CWideString, long)
//          0x005B2E6C, CComponent-to-CComponent 0x005B2747; CWideString() 0x0099AED0.
// Layout: the landed dtor's retail model (CTCInventoryBase 0x130 bytes, containers 12 bytes, list 4).
// Shape: frame-pointer size TU (`#pragma optimize("y", off)` + `optimize("s", on)`, the trade module's ApplyHairCard
//        0x0059D9C2 idiom); members in declaration order through the init list, the vector by its inline zeroing ctor,
//        the list's allocator temporary homed in the dead `thing` argument slot; the unlisted members stay unset.
#define FABLE_RETAIL_CTCBASE
#pragma optimize("y", off)
#pragma optimize("s", on)
class CThing;
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CTCBase; class CThing; class CWideString; enum EPlayerMode; enum ETCInterfaceType;
namespace NHeroInformationScreens { enum EScreenType; }
namespace NInventory { class CItem; }
namespace NUISystem { class CComponent; }
namespace NUISystem { class CComponent; }

struct SAllocator {                             // empty std::allocator stand-in
    SAllocator() { }
};
struct CPrimitiveHandleVector {                 // vector<CEnginePrimitiveHandle> (12 bytes)
    void* _M_start;
    void* _M_finish;
    void* _M_end_of_storage;
    CPrimitiveHandleVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};
struct CComponentPairMap { void* _M_header; unsigned long _M_node_count; long _M_key_compare; CComponentPairMap(); };       // 0x005B2706
struct CComponentListMap { void* _M_header; unsigned long _M_node_count; long _M_key_compare; CComponentListMap(); };       // 0x005B2724
struct CLongLongMap { void* _M_header; unsigned long _M_node_count; long _M_key_compare; CLongLongMap(); };                 // 0x004DF86C
struct CComponentStringMap { void* _M_header; unsigned long _M_node_count; long _M_key_compare; CComponentStringMap(); };   // 0x005B2E6C
struct CComponentMap { void* _M_header; unsigned long _M_node_count; long _M_key_compare; CComponentMap(); };               // 0x005B2747
class CWideString { public: void* m_pData; CWideString(); };                                                                      // 0x0099AED0

namespace NInventory {
class CTCInventoryBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    enum EInventorySelectionState;
    virtual ~CTCInventoryBase();
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void OnInitialActivate();
    virtual void GlobalUpdate(bool);
    virtual void OnKill();
    virtual void Copy(const CTCBase &);
    virtual bool IsComponentSerialisable() const;
    virtual void UpdateMenuScrollButtonsCategory();
    virtual void UpdateMenuScrollButtonsItem();
    virtual void OpenInventory();
    virtual void CloseInventory();
    virtual void AddCloseInventoryEvent();
    virtual void OnItemSelected(long, bool &) = 0;
    virtual void OnItemSelectedInHand(CThing &, bool &);
    virtual void OnItemDeselected(long, bool &);
    virtual void OnItemHighlighted(long);
    virtual void OnChangeCategory();
    virtual void ProcessInventoryInputUp();
    virtual void ProcessInventoryInputDown();
    virtual void ProcessInventoryInputLeft();
    virtual void ProcessInventoryInputRight();
    virtual float GetInitialCategoryRepeatDelay() const;
    virtual float GetContinuedCategoryRepeatDelay() const;
    virtual float GetInitialItemRepeatDelay() const;
    virtual float GetContinuedItemRepeatDelay() const;
    virtual void SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState);
    virtual CThing *GetItemOfTypeInInventory(long);
    virtual bool GetInventoryShoppingValidity();
    virtual bool GetInventoryGuildValidity();
    virtual void ProcessButtonAPressed();
    virtual void ProcessButtonBPressed();
    virtual void ProcessButtonXPressed();
    virtual void ProcessButtonYPressed();
    virtual void ProcessButtonAHeld();
    virtual void ProcessButtonBHeld();
    virtual void ProcessButtonXHeld();
    virtual void ProcessButtonYHeld();
    virtual void ProcessButtonAReleased();
    virtual void ProcessButtonBReleased();
    virtual void ProcessButtonXReleased();
    virtual void ProcessButtonYReleased();
    virtual void ProcessDPadUpReleased();
    virtual void ProcessDPadDownReleased();
    virtual void ProcessDPadLeftReleased();
    virtual void ProcessDPadRightReleased();
    virtual void ProcessButtonWhitePressed();
    virtual void ProcessButtonWhiteReleased();
    virtual void ProcessTradeAction();
    virtual void ProcessAugmentAction();
    virtual bool ProcessQuestActivateAction();
    virtual void IncrementQuestCardItemSelection();
    virtual void DecrementQuestCardItemSelection();
    virtual void ReturnAllConfiscatedItems();
    virtual void RemoveAllConfiscatedItems();
    virtual bool GetIsEnabled() const;
    virtual CWideString GetCategoryNameFromAssociation(CThing *) const;
    virtual NUISystem::CComponent *ConstructScreen(NUISystem::CComponent *);
    virtual void GetItemDescription(CWideString &, long, bool) const;
    virtual void RemoveItemFromInventory(long, long);
    virtual bool AddItemToInventory(long, long, bool, bool, long, bool);
protected:
    virtual bool AddItemToInventory(CThing &, bool, bool, long, bool);
public:
    virtual std::vector<NUISystem::CComponent *,std::allocator<NUISystem::CComponent *> > &GetComponents();
protected:
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void OnItemReturnedToInventory(CThing &);
    virtual void OnItemAdded(long, bool, bool);
    virtual void ConfiscateItems(const std::vector<NInventory::CItem,std::allocator<NInventory::CItem> > &);
                        // retail sizeof 0x130
public:
    CTCInventoryBase(CThing& thing);            // 0x005BFF07
    unsigned char _pad04[0x124];
};
}
namespace NHeroInformationScreens {
class CBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CWideString GetScreenName() const = 0;
    virtual EPlayerMode GetPlayerMode() const = 0;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const = 0;
    virtual bool IsInventoryScreen() const;
                                   // vtable 0x0123A3E0
public:
    CBase();                                    // 0x0066E734
};
}
class CTCInventoryTrade : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCInventoryTrade();
    virtual void OnKill();
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void OnItemSelected(long, bool &);
    virtual void OpenInventory();
    virtual void CloseInventory();
    virtual void OnChangeCategory();
    virtual bool IsComponentSerialisable() const;
    virtual void OpenInventoryPC();
    virtual void CloseInventoryPC();
    virtual CWideString GetScreenName() const;
    virtual EPlayerMode GetPlayerMode() const;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const;
    virtual bool IsInventoryScreen() const;
    virtual bool AddItemToInventory(long, long, bool, bool, long, bool);
    virtual bool AddItemToInventory(CThing &, bool, bool, long, bool);
    virtual void RemoveItemFromInventory(long, long);
    virtual void GlobalUpdate(bool);
    virtual void OnItemHighlighted(long);
    virtual void ProcessTradeAction();
    virtual void ProcessButtonAReleased();
    virtual void ProcessInventoryInputUp();
    virtual void ProcessInventoryInputDown();
    virtual bool GetIsEnabled() const;
    virtual bool GetInventoryShoppingValidity();

public:
    CPrimitiveHandleVector TradeAnimPrimitiveHandles;   // +0x134
    std::list<long>        NotInStock;          // +0x140
    CComponentPairMap      ItemsToBuy;          // +0x144
    CComponentPairMap      ItemsToSell;         // +0x150
    bool  IsShoppingValid;                      // +0x15c
    long  CategoryCount;                        // +0x160
    long  ItemSellCount;                        // +0x164
    long  ItemBuyCount;                         // +0x168
    long  ItemSellUniqueCount;                  // +0x16c
    long  CategoryIdent;                        // +0x170
    long  PreviousScreenType;                   // +0x174
    bool  WarningNeeded;                        // +0x178
    long  TrophyUseNeeded;                      // +0x17c
    CComponentListMap      SellListsByCategory; // +0x180
    CComponentListMap      BuyListsByCategory;  // +0x18c
    CComponentListMap      WantedListsByCategory;   // +0x198
    CLongLongMap           SpecialItemsToDelete;    // +0x1a4
    CComponentStringMap    NumBuyableThings;    // +0x1b0
    CComponentStringMap    NumSellableThings;   // +0x1bc
    CComponentStringMap    NumWantedThings;     // +0x1c8
    long  TotNumClothesToSell;                  // +0x1d4
    long  TotNumWeaponsToSell;                  // +0x1d8
    long  TotNumItemsToSell;                    // +0x1dc
    long  TotNumClothesToBuy;                   // +0x1e0
    long  TotNumWeaponsToBuy;                   // +0x1e4
    long  TotNumItemsToBuy;                     // +0x1e8
    long  TotNumClothesWanted;                  // +0x1ec
    long  TotNumWeaponsWanted;                  // +0x1f0
    long  TotNumItemsWanted;                    // +0x1f4
    long  TotSpecialItemsToBuy;                 // +0x1f8
    CWideString            SpecialItemString;   // +0x1fc
    CComponentMap          ItemBuyLists;        // +0x200
    CComponentMap          ItemSellLists;       // +0x20c
    bool  InventoryTradeOpen;                   // +0x218
    bool  InventoryTradeInitialised;            // +0x219
    NUISystem::CComponent* PMouse_Pointer;      // +0x21c
    NUISystem::CComponent* PTop_Level_List;     // +0x220
    NUISystem::CComponent* PCurrentOpenTradeMenu;   // +0x224
    float AccumFadeTime;                        // +0x228
    CTCInventoryTrade(CThing* thing);
};

CTCInventoryTrade::CTCInventoryTrade(CThing* thing)
    : NInventory::CTCInventoryBase(*thing),
      WarningNeeded(false), TrophyUseNeeded(-1),
      TotNumClothesToSell(0), TotNumWeaponsToSell(0), TotNumItemsToSell(0),
      TotNumClothesToBuy(0), TotNumWeaponsToBuy(0), TotNumItemsToBuy(0),
      TotNumClothesWanted(0), TotNumWeaponsWanted(0), TotNumItemsWanted(0), TotSpecialItemsToBuy(0),
      InventoryTradeOpen(false), InventoryTradeInitialised(false),
      PMouse_Pointer(0), PTop_Level_List(0), PCurrentOpenTradeMenu(0)
{
}