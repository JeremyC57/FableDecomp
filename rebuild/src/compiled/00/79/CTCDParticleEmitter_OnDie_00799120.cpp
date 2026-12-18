// Leaf: ?OpenShoppingInterface@CTCShopKeeper@@QAEXXZ
#define FABLE_RETAIL_CTCSHOPKEEPER_SELFROWS_PL_R1_1
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCShopKeeper.h"

// Naming (NF485 hand): 0x00773B20 ?OpenShoppingInterface@CTCShop@@QAEXXZ (was ?od2@@YIXPAUS@@@Z, MEMBER: one-argument __fastcall = thiscall)
struct S;  class CTCShop { public: void OpenShoppingInterface(void); };  // NF485: PDB declaration (bodiless, r3)

void CTCShopKeeper::OpenShoppingInterface()
{ CTCShopKeeper* p=((CTCShopKeeper*)(((CTCShopKeeper*)(this))->GetShopTC())); if(p) reinterpret_cast<CTCShop*>(p)->OpenShoppingInterface(); }
