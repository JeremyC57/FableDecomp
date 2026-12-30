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
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_compiler.h"
#include "engine/EOpinionAttitudeType.h"
#include "stlport/fable_containers.h"
#include "engine/CShopDef.h"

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
