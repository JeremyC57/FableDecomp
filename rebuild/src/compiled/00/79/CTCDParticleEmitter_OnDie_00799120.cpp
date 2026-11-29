class CTCShop;
class CTCShopKeeper {
public:
    CTCShop* GetShopTC() const;   // 0x00798F50
};
// Naming (NF485 hand): 0x00773B20 ?OpenShoppingInterface@CTCShop@@QAEXXZ (was ?od2@@YIXPAUS@@@Z, MEMBER: one-argument __fastcall = thiscall)
struct S;  class CTCShop { public: void OpenShoppingInterface(void); };  // NF485: PDB declaration (bodiless, r3)
struct S { int x; void M(); };
void S::M(){ S* p=((S*)(((CTCShopKeeper*)(this))->GetShopTC())); if(p) reinterpret_cast<CTCShop*>(p)->OpenShoppingInterface(); }