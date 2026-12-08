// Behaviour test for 0x00589C55 CTCInventory::~CTCInventory (model test: the row's shared-header class needs every CTCInventory virtual
// at link, so the destruction order is checked on a model with the row's layout and logging member types). Expected: the static
// CTCInventoryItem::ClearCachedDefs, ClosePCInventory(false), then the members in reverse declaration order (AssignedIcons,
// ItemsMenuEntries, the three opinion vectors freed, the three primitive-handle vectors, ContextSensitiveFadeTimes /
// ContextSensitiveItems / QuickAccessItems freed, EditBoxes), then the CBase subobject and NInventory::CTCInventoryBase.
// Pass: 00589c55_TEST PASS
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>
static char g_log[512];
static char g_num[32];
static void Log(const char* s) { std::strcat(g_log, s); std::strcat(g_log, ","); }
static void* g_freed[16];
static int g_nfreed = 0;
static void TestFree(void* p) { if (g_nfreed < 16) g_freed[g_nfreed++] = p; }
static long g_dummy[16];
#define FAKE(i) ((void*)&g_dummy[i])
template<class T> struct PodVector {                 // vector<long> / vector<CFadeInFadeOutBase>: storage freed inline
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
    ~PodVector() { if (_M_start) TestFree(_M_start); }
};
struct HandleVector {                                // vector<CEnginePrimitiveHandle> (out of line, 0x00440C40)
    long id; long pad[2];
    ~HandleVector() { std::sprintf(g_num, "H%ld", id); Log(g_num); }
};
struct ComponentMap {                                // map<long, NUISystem::CComponent*> (~_Rb_tree 0x00593AC7)
    long id; long pad[2];
    ~ComponentMap() { std::sprintf(g_num, "M%ld", id); Log(g_num); }
};
struct EditBoxList {                                 // list<NUISystem::CEditBox*> (~_List_base 0x005931F5)
    void* node;
    ~EditBoxList() { Log("EditBoxes"); }
};
struct CFadeInFadeOutBase { long body[3]; };
struct CRightHandedSet { float m[6]; };
class CTCInventoryItem { public: static void ClearCachedDefs() { Log("ClearDefs"); } };
namespace NInventory { class CTCInventoryBase { public: virtual ~CTCInventoryBase() { Log("InvBase"); } unsigned char body[0x12C]; }; }
namespace NHeroInformationScreens { class CBase { public: virtual bool IsInventoryScreen() const { return true; } ~CBase() { Log("CBase"); } }; }
class CTCInventory : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
public:
    virtual ~CTCInventory();
    void ClosePCInventory(bool immediate) { Log(immediate ? "Close1" : "Close0"); }
    long ThingToAssign, ThingSlotToSwap; void* PComponentSlotToSwap; long ScreenToShortcut;
    EditBoxList EditBoxes;
    PodVector<long> QuickAccessItems, ContextSensitiveItems;
    PodVector<CFadeInFadeOutBase> ContextSensitiveFadeTimes;
    HandleVector InventoryMainPrimitiveHandles, QuickAccessPrimitiveHandles, QuickAccessUnusableIconPrimitiveHandles;
    CRightHandedSet OldObjectRHSet; float OldRotationAngle; CRightHandedSet CurrentObjectRHSet; float CurrentRotationAngle;
    long ItemRHSetsApplyTo; bool EnableQuickAccessAssign, EnableQuickAccessRemove, QuickAccessFlashState; long QuickAccessFlashTimer;
    bool ContextSensitiveUpdate;
    PodVector<long> NumberOfCSOpinionExpressions, LastCSOpinionExpression, LastButOneCSOpinionExpression;
    ComponentMap ItemsMenuEntries, AssignedIcons;
    void* PMouse_Pointer; void* PTop_Level_List; long CurrentOpenMenu; float AccumFadeTime;
};
CTCInventory::~CTCInventory()                        // the row's body
{
    CTCInventoryItem::ClearCachedDefs();
    ClosePCInventory(false);
}
int main()
{
    CTCInventory* inv = (CTCInventory*)std::calloc(1, sizeof(CTCInventory));
    new (inv) CTCInventory;
    inv->QuickAccessItems._M_start = (long*)FAKE(1);
    inv->ContextSensitiveItems._M_start = 0;
    inv->ContextSensitiveFadeTimes._M_start = (CFadeInFadeOutBase*)FAKE(3);
    inv->InventoryMainPrimitiveHandles.id = 1;
    inv->QuickAccessPrimitiveHandles.id = 2;
    inv->QuickAccessUnusableIconPrimitiveHandles.id = 3;
    inv->NumberOfCSOpinionExpressions._M_start = (long*)FAKE(4);
    inv->LastCSOpinionExpression._M_start = (long*)FAKE(5);
    inv->LastButOneCSOpinionExpression._M_start = (long*)FAKE(6);
    inv->ItemsMenuEntries.id = 7;
    inv->AssignedIcons.id = 8;
    NInventory::CTCInventoryBase* base = inv;
    base->~CTCInventoryBase();                       // virtual: slot 0 of the primary table
    bool ok = std::strcmp(g_log, "ClearDefs,Close0,M8,M7,H3,H2,H1,EditBoxes,CBase,InvBase,") == 0 && g_nfreed == 5 &&
              g_freed[0] == FAKE(6) && g_freed[1] == FAKE(5) && g_freed[2] == FAKE(4) && g_freed[3] == FAKE(3) && g_freed[4] == FAKE(1);
    std::free(inv);
    if (!ok) { std::printf("00589c55_TEST FAIL\n"); return 1; }
    std::printf("00589c55_TEST PASS\n");
    return 0;
}
