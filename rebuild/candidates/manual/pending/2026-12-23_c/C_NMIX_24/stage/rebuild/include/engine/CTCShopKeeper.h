#ifndef FABLE_ENGINE_CTCSHOPKEEPER_H
#define FABLE_ENGINE_CTCSHOPKEEPER_H
// CTCShopKeeper (new, chunk 765): RTTI .?AVCTCShopKeeper@@, single base CTCBase at +0 (ghidra_out/rtti_bases.tsv). Ego_r.pdb members
// (struct_layouts_egor.tsv): Customer (CIntelligentPointer<CThingCreatureBase>) +0x0C, Shop (CIntelligentPointer<CThing>) +0x14, then a
// vector (PDB 16 bytes, retail 12) +0x1C; GetCustomer 0x00798D80 reads +0x0C. Name set: ?GetCustomer@CTCShopKeeper@@QBEPAVCThingCreatureBase@@XZ.
// Only the members and methods rows use are modelled (no virtual overrides).
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_REPRESSED_PASS33
#include "stlport/fable_containers.h"
#include "engine/CEngineGraphic.h"
#endif
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_SHOP
class CTCShop;                                                           // chunk 795
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_WITNESSEDCRIME
class COpinionDeed;
#endif
class CTCShopKeeper : public CTCBase {
#ifdef FABLE_RETAIL_MINION_CONFIRMATION_PASS29
public:
    CCharString GetFriendlynessIndicator();
    void OpenShoppingInterface();
#endif
public:
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_CTOR_PASS23
    // Both original PDB constructor PUBLICs; declaration only, no layout change.
    CTCShopKeeper(CThing&);
#endif
#ifdef FABLE_RETAIL_CTCWIFE_MARRY
    void DetachFromShop();
#endif
    CThingCreatureBase* GetCustomer() const;                             // 0x00798D80
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_REPRESSOPINIONS
    // Opt-in (row 0x00773C00): ?RepressOpinions@CTCShopKeeper@@QAEX_N@Z, Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declaration only.
    void RepressOpinions(bool repress);                                  // 0x007996B0
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_WITNESSEDCRIME
    // Retail opt-in (acctC wfA1, row 0x00682810 CTCCreatureOpinionOfHero::InformOfDeed): Ego_r.pdb
    // ?WitnessedCrime@CTCShopKeeper@@QAEXABVCOpinionDeed@@J@Z, out of line in retail at 0x007993F0 (call 0x006829D9). Declaration only.
    void WitnessedCrime(const COpinionDeed& deed, long handle);          // 0x007993F0
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_SHOP
    // Retail opt-in (chunk 795, row 0x0092FAB0): the interface key (TCI_SHOP_KEEPER, the row's inline GetTC key 0x90) and Ego_r.pdb
    // ?GetShopTC@CTCShopKeeper@@QBEPAVCTCShop@@XZ (0x00798F50, landed) / ?GetHint@CTCShopKeeper@@QAE?AVCCharString@@XZ (0x00798D30: Ego_r
    // orders GetHint 0x0079E7C0 before GetShopTC 0x0079E900, as retail; the body returns a CCharString built from one literal).
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_SHOP_KEEPER; }
#ifdef FABLE_RETAIL_OPEN_CLOSE_SHOP_PASS29
    bool GetAreOtherPeopleInShop(bool);
#endif
    CTCShop* GetShopTC() const;                                          // 0x00798F50
    CCharString GetHint();                                               // 0x00798D30
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_CUSTOMER
    // Retail opt-in (chunk 2023, row 0x0094C050 CAIStateGroup_SellToBuyer::Update): Ego_r.pdb / FableWin.pdb
    // ?GetMinDistFromStall@CTCShopKeeper@@QAEJXZ / ?GetMaxDistFromCustomer@CTCShopKeeper@@QAEJXZ (Ego_r donors 0x0079E7A0 / 0x0079E7B0, just
    // before GetHint 0x0079E7C0, as retail 0x00798D10 `xor eax,eax` / 0x00798D20 `mov eax,0Ah` before GetHint 0x00798D30) and
    // ?AddNewCustomer@CTCShopKeeper@@QAEXV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z (Ego_r 0x0079E860 right after GetCustomer
    // 0x0079E850, as retail 0x00798D90 after GetCustomer 0x00798D80). All out of line in retail: declarations only.
    long GetMinDistFromStall();                                          // 0x00798D10
    long GetMaxDistFromCustomer();                                       // 0x00798D20
    void AddNewCustomer(CIntelligentPointer<CThingCreatureBase> customer);   // 0x00798D90
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_ACQUIRE
    // Opt-in (NF62, row 0x00799900): Ego_r.pdb ?AcquireNewCustomer@CTCShopKeeper@@QAEXXZ (retail 0x00799900) and ?EmptyCustomerList@CTCShopKeeper@@QAEXXZ
    // (retail 0x00798E10, out of line). Declarations only.
    void AcquireNewCustomer();                                           // 0x00799900
    void EmptyCustomerList();                                            // 0x00798E10
#endif
protected:
    CIntelligentPointer<CThingCreatureBase> Customer;                    // +0x0c
    CIntelligentPointer<CThing> Shop;                                    // +0x14
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_REPRESSED_PASS33
    std::vector<CIntelligentPointer<CThingCreatureBase> > PreviousCustomers;
    long CustomerIndex;
    bool OtherPeopleInShop;
    int FrameLastCalcedOtherPeopleInShop;
    CEngineGraphic Graphic;
    bool RepressedOpinions;
public:
    bool GetRepressedOpinions() { return RepressedOpinions; }
protected:
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_VSLOTS_REST
    // Opt-in (row 0x00798E70): the other overrides of the FableWin.pdb class record, declarations only.
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual void OnDie();
#endif
    virtual bool HasFrameUpdate() const;  // slot 8, 0x00799D70
public:
#endif
#ifdef FABLE_RETAIL_CTCSHOPKEEPER_SELFROWS_PL_R1_1
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x00799120: ?OpenShoppingInterface@CTCShopKeeper@@QAEXXZ
public:
    void OpenShoppingInterface();
#endif
};
#endif
