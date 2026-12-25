#ifndef FABLE_ENGINE_CSHOPDEF_H
#define FABLE_ENGINE_CSHOPDEF_H
#include "engine/CSubDefClassBase.h"
#include "fable_string.h"
#include "engine/CShopItemDef.h"
#include "stlport/fable_map.h"
enum EOpinionAttitudeType;
// Complete original CShopDef data from both PDBs, native STLport containers.
class CShopDef:public CSubDefClassBase {
public:
 virtual void Copy(const CDefClassBase*);
 virtual unsigned long GetSizeofClass();
 static CDefClassBase* FABLE_FASTCALL Alloc();
#ifdef FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
 // Add-only opt-in (B12B run 7, row 0x00775350 CTCShop::UpdateStock): FableWin.pdb ?StatGetTypeName@CShopDef@@SI?AVCCharString@@XZ
 // with its body in the class (as the landed GetSubDef<CShopDef> owner 0x005130A0 models it): retail's GetSubDef<CShopDef> 0x005130A0
 // builds the name in place (push -1 ; push 'CShopDef' ; call CCharString ctor 0x0099EBF0 at 0x005130A4..0x005130B0), so the
 // shared GetSubDef body's pick-any copy in a CTCShop TU equals retail only with the body visible.
 static CCharString FABLE_FASTCALL StatGetTypeName(){return CCharString("CShopDef",-1);}
#else
 static CCharString FABLE_FASTCALL StatGetTypeName();
#endif
 unsigned long Name;
 unsigned long InitialHawkingPhrase;
 unsigned long ReplyToRequestPhrase;
 unsigned long CustomerFollowPhrase;
 unsigned long ThankingPhrase;
 CCharString ShopkeeperMeshType;
 std::vector<CShopItemDef,std::allocator<CShopItemDef> > DefaultStock;
 std::vector<CShopItemDef,std::allocator<CShopItemDef> > StockCategoryDefaults;
 float BuyPriceMultiplier;
 float SellPriceMultiplier;
 float AttitudeBuyPriceMultiplierDefault;
 std::map<enum EOpinionAttitudeType,float,std::less<enum EOpinionAttitudeType>,std::allocator<std::pair<enum EOpinionAttitudeType const ,float> > > AttitudeBuyPriceMultiplier;
 float AttitudeSellPriceMultiplierDefault;
 std::map<enum EOpinionAttitudeType,float,std::less<enum EOpinionAttitudeType>,std::allocator<std::pair<enum EOpinionAttitudeType const ,float> > > AttitudeSellPriceMultiplier;
 float MaxStockChangePerSell;
 float MaxStockChangePerBuy;
 float MaxStockRevertPerDay;
 float PriceReductionFractionPerItem;
 float MaxPriceReductionFractionDueToStockCount;
 unsigned long PreferredShopkeeper;
 bool IsStockDisplayPermanent;
 bool IsBarberShop;
 bool IsTattooShop;
 bool IsTitleShop;
 bool AlwaysOpen;
 float MinPriceMultiplierForItemToBeWanted;
 float MaxPriceToDisplay;
 float MinTimeToSteal;
 float MaxTimeToSteal;
 long MinGoldForDonation;
 long MaxGoldForDonation;
 float MaxMoralityForDonation;
 float LogarithmicPower;
 long NumDaysToKeepSpecialItem;
 long MinAmountBeforeSpecialItem;
 float ProbabilityOfSpecialItemPerDay;
 float SpecialItemPriceMult;
 virtual void Transfer(CPersistContext&);
 void Test()const;
 CShopDef(const CShopDef&);
 CShopDef();
#ifndef FABLE_RETAIL_CSHOPDEF_IMPLICIT_DTOR
 virtual ~CShopDef();
#endif
 // FABLE_RETAIL_CSHOPDEF_IMPLICIT_DTOR (opt-in, row 0x004E06C3): Ego_r.pdb and FableWin.pdb flag the destructor as compiler-generated, and 0x004E26F1 stores no
 // class table of CShopDef; with the switch the class declares none and the compiler makes it.
 CShopDef& operator=(const CShopDef&);
};
FABLE_STATIC_ASSERT_AT(59, sizeof(CShopDef)==0xd0);
FABLE_STATIC_ASSERT_AT(60, offsetof(CShopDef,IsStockDisplayPermanent)==0x98);
#endif
