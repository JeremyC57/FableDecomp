// public: virtual void __thiscall CShopDef::Transfer(class CPersistContext &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ECB4D.
// CShopDef::Transfer(CPersistContext&) -- serialise every CShopDef field through the persist context
// Leaf: ?Transfer@CShopDef@@UAEXAAVCPersistContext@@@Z
// Retail 0x004ECB4D, 489 bytes, `ret 4`. One CPersistContext::Transfer overload per member, in declared
// order except PreferredShopkeeper (+0x94) comes after IsStockDisplayPermanent, the tattoo flag before the
// barber flag, and MinPriceMultiplierForItemToBeWanted before AlwaysOpen.
// Callees: Transfer(unsigned long&) 0x00431020, Transfer(CCharString&) 0x00431143,
// Transfer(vector<CShopItemDef>&) 0x004ECF6E, Transfer(float&) 0x00431061,
// Transfer(map<EOpinionAttitudeType,float>&) 0x004ECD36, Transfer(bool&) 0x0043314A,
// Transfer(long&) 0x00431102.
// Layout: Ego_r.pdb CShopDef (0xE0) uses 16-byte vectors/maps; retail STLport vectors and maps are 12 bytes,
// so DefaultStock..AttitudeSellPriceMultiplier sit 4..16 bytes below their PDB offsets (retail size 0xD0).
// The containers are opaque three-word views here; no engine header exists.
// Size-optimised TU: `#pragma optimize("s", on)` (every address goes through eax, as in retail).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CShopDef.h"

#pragma optimize("s", on)
#include "engine/CPersistContext.h"
void CShopDef::Transfer(CPersistContext& context)
{
    context.Transfer(Name);
    context.Transfer(InitialHawkingPhrase);
    context.Transfer(ReplyToRequestPhrase);
    context.Transfer(CustomerFollowPhrase);
    context.Transfer(ThankingPhrase);
    context.Transfer(ShopkeeperMeshType);
    context.TransferVectorOfSubComponents(DefaultStock);
    context.TransferVectorOfSubComponents(StockCategoryDefaults);
    context.Transfer(BuyPriceMultiplier);
    context.Transfer(SellPriceMultiplier);
    context.Transfer(AttitudeBuyPriceMultiplierDefault);
    context.TransferMap(AttitudeBuyPriceMultiplier);
    context.Transfer(AttitudeSellPriceMultiplierDefault);
    context.TransferMap(AttitudeSellPriceMultiplier);
    context.Transfer(MaxStockChangePerSell);
    context.Transfer(MaxStockChangePerBuy);
    context.Transfer(MaxStockRevertPerDay);
    context.Transfer(PriceReductionFractionPerItem);
    context.Transfer(MaxPriceReductionFractionDueToStockCount);
    context.Transfer(IsStockDisplayPermanent);
    context.Transfer(PreferredShopkeeper);
    context.Transfer(IsTattooShop);
    context.Transfer(IsBarberShop);
    context.Transfer(IsTitleShop);
    context.Transfer(MinPriceMultiplierForItemToBeWanted);
    context.Transfer(AlwaysOpen);
    context.Transfer(MaxPriceToDisplay);
    context.Transfer(MinTimeToSteal);
    context.Transfer(MaxTimeToSteal);
    context.Transfer(MinGoldForDonation);
    context.Transfer(MaxGoldForDonation);
    context.Transfer(MaxMoralityForDonation);
    context.Transfer(LogarithmicPower);
    context.Transfer(NumDaysToKeepSpecialItem);
    context.Transfer(MinAmountBeforeSpecialItem);
    context.Transfer(ProbabilityOfSpecialItemPerDay);
    context.Transfer(SpecialItemPriceMult);
}
