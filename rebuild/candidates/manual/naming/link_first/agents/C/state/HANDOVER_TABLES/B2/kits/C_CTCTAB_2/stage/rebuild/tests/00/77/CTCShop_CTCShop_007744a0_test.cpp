// Behaviour test for 0x007744A0 CTCShop::CTCShop(CThing&). It links the row's own object and runs its constructor, its class table and its deleting destructor.
// Expected values from Fable.exe: the members that the constructor sets, at their offsets; whose function stands in slots 1 to 27 of the class table 0x0126A94C
// (B = CTCBase, D = the class's own); the calls of the deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // ??_G of CIntelligentPointer<CThingCreatureBase> 0x004D6915 is size code
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CShopItem.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopItemDef.h"
#include "engine/CShopDef.h"
template <> bool CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const;     // the row's own object has it
class CThing { public:
    unsigned char  _pad00[0x8c];
    unsigned short DefIndex;                    // +0x8c
};
class CGameTimeManager { public:
    unsigned char _pad[0x14];
    long          m_day;                        // +0x14
};
class CWorld { public:
    unsigned char     _pad[0x1c];
    CGameTimeManager* m_pGameTimeManager;       // +0x1c
};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CRightHandedSet.h"
class CPersistContext;
class CTCShop : public CTCBase { public:                      // vtable 0x0126A94C
    virtual ~CTCShop();   // the compiler's own in both PDBs; a call in the deleting destructor 0x007783D0, so its home 0x007783F0 is only declared here
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext&, bool);
    struct GoodsPlace { C3DVector pos; CRightHandedSet rhset; };   // Ego_r.pdb, 36 bytes
    long          StockState;                   // +0x0c
    CIntelligentPointer<CThingCreatureBase> PShopKeeper;   // +0x10
    std::vector<CIntelligentPointer<CThingCreatureBase> > Shoppers;   // +0x18
    bool          ShopKeeperAvailable;          // +0x24
    std::vector<GoodsPlace> GoodsPlaces;        // +0x28
    std::map<long, CShopItem> Stock;            // +0x34
    long          SpecialItem;                  // +0x40
    long          DaysSinceSpecialItemPlaced;   // +0x44
    long          DayLastChecked;               // +0x48
    long          GoldDonated;                  // +0x4c
    bool          StallLike;                    // +0x50
    unsigned long Alarm;                        // +0x54
    CTCShop(CThing& thing);
};
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x40];
static char* g_obj; static char g_log[1024];
static void Log(const char* what, const void* where)
{
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
static char g_ran[64]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 60) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Untouched(void* p, int from, int to) { for (int i = from; i < to; ++i) if (At<unsigned char>(p, i) != 0xAB) return false; return true; }
struct Node { Node* next; Node* prev; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
// Every function of the base class, for the class table. Each notes that the base's own function ran.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::OnSerialise(CPersistContext&, bool) { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { Ran('B'); }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::InitialActivate() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void CTCBase::FrameUpdate() { Ran('B'); }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { Ran('B'); }
void CTCBase::Copy(const CTCBase&) { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
bool CTCBase::Validate(CCharString&) const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { Ran('B'); }
CCharString::CCharString(const char*, long) { }
CCharString::~CCharString() { }
// Calls the table's functions 1 to 27 through the base class. OnSerialise is protected there: a derived class may name it.
struct Caller : public CTCBase {
    static void Serialise(CTCBase* p) { (p->*&Caller::OnSerialise)(*(CPersistContext*)g_blob, false); }
};
static void CallTable(CTCBase* p)
{
    Caller::Serialise(p); p->OnRemove(); p->ConstructFromParams(*(CTCParamsBase*)g_blob); p->OnCreate(); p->InitialActivate(); p->OnInitialActivate();
    p->RenderUpdate(0.0f); p->HasFrameUpdate(); p->FrameUpdate(); p->BulletTimeFrameUpdate();
    p->DrawPreparePrimitivesForRendering(*(CEnginePrimitivePrepareInfo*)g_blob); p->Copy(*p); p->OnDie(); p->OnKill(); p->OnLevelUnload(); p->OnSetInLimbo(false);
    p->Validate(*(CCharString*)g_blob); p->IsFreeForDeletion(); p->IsSerialiseCreatable(); p->IsSerialisableForHeroState(); p->GetInterfaceType(); p->GetClassTypeName();
    p->IsComponentSerialisable(); p->IsDriver(); p->IsCopyable(); p->GlobalUpdate(false); p->HandleMessage(*(NTCMessages::CMessageBase*)g_blob);
}
// The class's own virtual functions, as FableWin.pdb declares them.
ETCInterfaceType CTCShop::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
CCharString CTCShop::GetClassTypeName() const { Ran('D'); return CCharString("", 0); }
bool CTCShop::HasFrameUpdate() const { Ran('D'); return false; }
void CTCShop::FrameUpdate() { Ran('D'); }
void CTCShop::OnCreate() { Ran('D'); }
void CTCShop::OnInitialActivate() { Ran('D'); }
bool CTCShop::IsComponentSerialisable() const { Ran('D'); return false; }
void CTCShop::OnSerialise(CPersistContext &, bool) { Ran('D'); }
// Callees.
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { Log("ptr+", this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
struct TreeNode { bool black; TreeNode* parent; TreeNode* left; TreeNode* right; };
// A definition: the count at +4, the manager at +0x1c, slot 1 deletes, slot 14 finds a sub-definition by its class name.
struct Def {
    virtual void v0() { } virtual void Delete() { strcat(g_log, "deleted "); } virtual void v2() { } virtual void v3() { } virtual void v4() { } virtual void v5() { } virtual void v6() { }
    virtual void v7() { } virtual void v8() { } virtual void v9() { } virtual void v10() { } virtual void v11() { } virtual void v12() { } virtual void v13() { }
    virtual const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString& name);
    long references; unsigned char body[0x14]; void* manager; unsigned char rest[0xd0];
};
static Def g_thingDef, g_shopDef; static CDefClassBase::CSubDefInfo g_info; static bool g_hasShop = true;
static CShopItem g_stock[2]; static unsigned char g_manager[0x100], g_worldBytes[0x40], g_clock[0x20], g_items[2 * sizeof(CShopItemDef)];
CShopItem::CShopItem() { }
const CDefClassBase::CSubDefInfo* Def::GetPSubDefInfo(const CCharString&) { CHECK(this == &g_thingDef); strcat(g_log, "name "); return g_hasShop ? &g_info : 0; }
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const
{
    CHECK((void*)this == (void*)g_manager && index == 0x21); sprintf(g_log + strlen(g_log), "def%lx ", index);
    CDefPointer<const CDefClassBase> result; *(Def**)&result = &g_thingDef; ++g_thingDef.references; return result;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{
    CHECK((void*)this == (void*)g_manager && index == 0x35);
    CDefPointer<CDefClassBase> result; *(Def**)&result = &g_shopDef; ++g_shopDef.references; return result;
}
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const { CHECK((void*)this == (void*)g_obj); return *(const CGameDefinitionManager*)g_manager; }
CWorld& CTCBase::GetWorld() const { CHECK((void*)this == (void*)g_obj); return *(CWorld*)g_worldBytes; }
void CShopDef::Test() const { CHECK((void*)this == (void*)&g_shopDef && g_shopDef.references == 2); strcat(g_log, "test "); }
template<> CShopItem& std::map<long, CShopItem>::operator[](const long& type)
{
    CHECK((void*)this == (void*)(g_obj + 0x34)); sprintf(g_log + strlen(g_log), "stock%ld ", type); return g_stock[type == 5 ? 0 : 1];
}
static void SetUp()
{
    static const float first[7] = { 1.0f, 2.0f, 8.0f, 0.0f, 5.0f, 6.0f, 7.0f };
    *(unsigned short*)(g_thing + 0x8c) = 0x21; g_thingDef.references = g_shopDef.references = 1; g_thingDef.manager = g_manager; g_info.DefIndex = 0x35;
    *(long*)(g_items + 0x28) = 5; memcpy(g_items + 0x2c, first, sizeof first); *(long*)(g_items + 0x38) = 4;
    *(long*)(g_items + 0x48 + 0x28) = 6; *(float*)(g_items + 0x48 + 0x2c) = 9.0f; *(float*)(g_items + 0x48 + 0x34) = 3.0f; *(long*)(g_items + 0x48 + 0x38) = 40;
    *(void**)((char*)&g_shopDef + 0x40) = g_items; *(void**)((char*)&g_shopDef + 0x44) = g_items + sizeof g_items;      // CShopDef::DefaultStock
    *(void**)(g_worldBytes + 0x1c) = g_clock; *(long*)(g_clock + 0x14) = 100;                                          // the day of the time manager
}
CTCShop::~CTCShop() { Log("own-", this); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    SetUp();
    void* p = malloc(0x58); memset(p, 0xAB, 0x58); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCBase* component = new (p) CTCShop(thing);
    CHECK((void*)component == p && strcmp(g_log, "base+0 ptr+10 def21 name test stock5 stock6 ") == 0);
    CHECK(At<void*>(p, 4) == (void*)g_thing);
    CHECK(At<long>(p, 0xc) == 1);
    CHECK(At<void*>(p, 0x18) == 0);
    CHECK(At<void*>(p, 0x1c) == 0);
    CHECK(At<void*>(p, 0x20) == 0);
    CHECK(At<void*>(p, 0x28) == 0);
    CHECK(At<void*>(p, 0x2c) == 0);
    CHECK(At<void*>(p, 0x30) == 0);
    CHECK(Untouched(p, 0x24, 0x28));
    { TreeNode* n = At<TreeNode*>(p, 0x34); CHECK(n != 0 && _msize(n) == 0x30 && !n->black && n->parent == 0 && n->left == n && n->right == n && At<long>(p, 0x38) == 0); }
    CHECK(At<long>(p, 0x40) == -1);
    CHECK(At<long>(p, 0x44) == 0);
    CHECK(At<long>(p, 0x48) == 70);
    CHECK(At<long>(p, 0x4c) == 0);
    CHECK(At<bool>(p, 0x50) == 0);
    CHECK(At<long>(p, 0x54) == 0);
    CHECK(g_stock[0].Quantity == 8.0f && g_stock[0].PriceMultiplier == 2.0f && g_stock[0].MaxStock == 8.0f && g_stock[0].RestockPeriod == 4 && g_stock[0].RestockPeriodRandomness == 5.0f);
    CHECK(g_stock[0].SalesPerDay == 6.0f && g_stock[0].SalesPerDayRandomness == 7.0f);          // the first item: its stock is raised to MaxStock
    CHECK(g_stock[1].Quantity == 9.0f && g_stock[1].MaxStock == 3.0f && g_stock[1].RestockPeriod == 40);                     // the second has more than MaxStock and keeps it
    CHECK(g_thingDef.references == 1 && g_shopDef.references == 1);                              // both references given back
    CallTable(component);
    CHECK(strcmp(g_ran, "DBBDBDBDDBBBBBBBBBBBDDDBBBB") == 0);
    g_log[0] = 0;
    delete component;
    CHECK(strcmp(g_log, "own-0 ptr-10 base-0 delete ") == 0);
    // A thing whose definition has no shop definition: nothing is tested or stocked, the day is set all the same.
    g_hasShop = false; g_log[0] = 0; p = malloc(0x58); memset(p, 0xAB, 0x58); g_obj = (char*)p;
    new (p) CTCShop(thing);
    CHECK(strcmp(g_log, "base+0 ptr+10 def21 name ") == 0 && At<long>(p, 0x48) == 70 && g_thingDef.references == 1 && g_shopDef.references == 1);
    if (g_fails) { printf("log %s table %s\n", g_log, g_ran); return 1; }
    printf("007744a0_TEST PASS\n");
    return 0;
}
