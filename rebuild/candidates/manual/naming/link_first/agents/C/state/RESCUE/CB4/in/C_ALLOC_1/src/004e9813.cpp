// CShopDef::operator=(const CShopDef& other) -- memberwise def assignment: CDefClassBase part, the phrase ids, shopkeeper mesh name, the two stock vectors, price multipliers and attitude maps, stock/steal/donation tuning and special-item settings; returns *this
// Leaf: ??4CShopDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E9813, length 411 bytes; size-optimised def TU (odd address).
// Identity: the manifest label "CThingBuildingDef::operator=" is propagated over every def assignment; the body is reached
// through the `jmp` thunk 0x004E980E in slot 19 of vtable 0x01241F9C = CShopDef (rtti-vtables.tsv).
// Callees: CDefClassBase::operator= 0x00431F10, CCharString::operator= 0x0099EFB0, vector<CShopItemDef>::operator=
// 0x004E9AD3 (x2), map<EOpinionAttitudeType,float>::operator= 0x004E99AE (x2).
// Layout: Ego_r.pdb CShopDef (0xE0) with 16-byte vectors/maps; retail STLport containers are 12 bytes: DefaultStock +0x40,
// StockCategoryDefaults +0x4C, BuyPriceMultiplier +0x58, AttitudeBuyPriceMultiplier +0x64, AttitudeSellPriceMultiplierDefault
// +0x70, AttitudeSellPriceMultiplier +0x74, MaxStockChangePerSell +0x80 .. SpecialItemPriceMult +0xCC (retail sizeof 0xD0).
// Shape: the compiler-generated memberwise assignment written out in declaration order (CHeroExperienceDef 0x004F914A model);
// float members copy through eax.
#pragma optimize("s", on)

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CDefClassBase.h"                       // retail def chain (0x25 packed, vtable 0x01230BCC)
// NF70 (round 7, land1117fu): the stand-in tree struct(s) CAttitudeFloatMap are now the STLport std::map<EOpinionAttitudeType, float> from stlport/fable_map.h; the implicit map/set operator= is inline and calls the instance's out-of-line _Rb_tree::operator=.
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/EOpinionAttitudeType.h"
class CCharString { public:
    void* m_pStringData;
    const CCharString& operator=(const CCharString& other);       // 0x0099EFB0
};
class CShopItemDef;                                         // vector<CShopItemDef>::operator= is 0x004E9AD3

// def vtable 0x01241F9C: slot 0 0x004E26D5 (implicit inline dtor); real overrides from the def vtable scan
class CShopDef : public CDefClassBase { public:                           // vtable 0x01241F9C
    unsigned long Name;                                     // +0x28
    unsigned long InitialHawkingPhrase;                     // +0x2c
    unsigned long ReplyToRequestPhrase;                     // +0x30
    unsigned long CustomerFollowPhrase;                     // +0x34
    unsigned long ThankingPhrase;                           // +0x38
    CCharString ShopkeeperMeshType;                         // +0x3c
    std::vector<CShopItemDef> DefaultStock;                        // +0x40
    std::vector<CShopItemDef> StockCategoryDefaults;               // +0x4c
    float BuyPriceMultiplier;                               // +0x58
    float SellPriceMultiplier;                              // +0x5c
    float AttitudeBuyPriceMultiplierDefault;                // +0x60
    std::map<EOpinionAttitudeType, float> AttitudeBuyPriceMultiplier;           // +0x64
    float AttitudeSellPriceMultiplierDefault;               // +0x70
    std::map<EOpinionAttitudeType, float> AttitudeSellPriceMultiplier;          // +0x74
    float MaxStockChangePerSell;                            // +0x80
    float MaxStockChangePerBuy;                             // +0x84
    float MaxStockRevertPerDay;                             // +0x88
    float PriceReductionFractionPerItem;                    // +0x8c
    float MaxPriceReductionFractionDueToStockCount;         // +0x90
    unsigned long PreferredShopkeeper;                      // +0x94
    bool IsStockDisplayPermanent;                           // +0x98
    bool IsBarberShop;                                      // +0x99
    bool IsTattooShop;                                      // +0x9a
    bool IsTitleShop;                                       // +0x9b
    bool AlwaysOpen;                                        // +0x9c
    float MinPriceMultiplierForItemToBeWanted;              // +0xa0
    float MaxPriceToDisplay;                                // +0xa4
    float MinTimeToSteal;                                   // +0xa8
    float MaxTimeToSteal;                                   // +0xac
    long MinGoldForDonation;                                // +0xb0
    long MaxGoldForDonation;                                // +0xb4
    float MaxMoralityForDonation;                           // +0xb8
    float LogarithmicPower;                                 // +0xbc
    long NumDaysToKeepSpecialItem;                          // +0xc0
    long MinAmountBeforeSpecialItem;                        // +0xc4
    float ProbabilityOfSpecialItemPerDay;                   // +0xc8
    float SpecialItemPriceMult;                             // +0xcc
    CShopDef& operator=(const CShopDef& other);
    virtual void Transfer(CPersistContext& context);         // slot 18 0x004ECB4D
    virtual void Copy(const CDefClassBase* other);           // slot 19 0x004E980E
    virtual unsigned long GetSizeofClass();                  // slot 20 0x004E0701
};

CShopDef& CShopDef::operator=(const CShopDef& other)
{
    CDefClassBase::operator=(other);
    Name = other.Name;
    InitialHawkingPhrase = other.InitialHawkingPhrase;
    ReplyToRequestPhrase = other.ReplyToRequestPhrase;
    CustomerFollowPhrase = other.CustomerFollowPhrase;
    ThankingPhrase = other.ThankingPhrase;
    ShopkeeperMeshType = other.ShopkeeperMeshType;
    DefaultStock = other.DefaultStock;
    StockCategoryDefaults = other.StockCategoryDefaults;
    BuyPriceMultiplier = other.BuyPriceMultiplier;
    SellPriceMultiplier = other.SellPriceMultiplier;
    AttitudeBuyPriceMultiplierDefault = other.AttitudeBuyPriceMultiplierDefault;
    AttitudeBuyPriceMultiplier = other.AttitudeBuyPriceMultiplier;
    AttitudeSellPriceMultiplierDefault = other.AttitudeSellPriceMultiplierDefault;
    AttitudeSellPriceMultiplier = other.AttitudeSellPriceMultiplier;
    MaxStockChangePerSell = other.MaxStockChangePerSell;
    MaxStockChangePerBuy = other.MaxStockChangePerBuy;
    MaxStockRevertPerDay = other.MaxStockRevertPerDay;
    PriceReductionFractionPerItem = other.PriceReductionFractionPerItem;
    MaxPriceReductionFractionDueToStockCount = other.MaxPriceReductionFractionDueToStockCount;
    PreferredShopkeeper = other.PreferredShopkeeper;
    IsStockDisplayPermanent = other.IsStockDisplayPermanent;
    IsBarberShop = other.IsBarberShop;
    IsTattooShop = other.IsTattooShop;
    IsTitleShop = other.IsTitleShop;
    AlwaysOpen = other.AlwaysOpen;
    MinPriceMultiplierForItemToBeWanted = other.MinPriceMultiplierForItemToBeWanted;
    MaxPriceToDisplay = other.MaxPriceToDisplay;
    MinTimeToSteal = other.MinTimeToSteal;
    MaxTimeToSteal = other.MaxTimeToSteal;
    MinGoldForDonation = other.MinGoldForDonation;
    MaxGoldForDonation = other.MaxGoldForDonation;
    MaxMoralityForDonation = other.MaxMoralityForDonation;
    LogarithmicPower = other.LogarithmicPower;
    NumDaysToKeepSpecialItem = other.NumDaysToKeepSpecialItem;
    MinAmountBeforeSpecialItem = other.MinAmountBeforeSpecialItem;
    ProbabilityOfSpecialItemPerDay = other.ProbabilityOfSpecialItemPerDay;
    SpecialItemPriceMult = other.SpecialItemPriceMult;
    return *this;
}