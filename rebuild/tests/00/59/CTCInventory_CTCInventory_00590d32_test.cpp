// Behaviour test for 0x00590D32 CTCInventory::CTCInventory(CThing&) (model test: the row's shared-header class needs every CTCInventory
// virtual at link, so the construction is checked on a model with the row's member order, initialisers and body). Expected: the
// NInventory::CTCInventoryBase(owner) base, the CBase subobject, EditBoxes, the two maps in member order; the scalar initialisers; then the
// quick-access vector sized to the slot count (fill 0), the unusable-icon handles to the count and the quick-access handles to twice it,
// the context-sensitive item / fade vectors to their slot count, the three opinion vectors to six zeroes, and the three trailing members 0.
// Pass: 00590d32_TEST PASS
#include <cstdio>
#include <cstring>
#include <new>
static char g_log[512];
static char g_num[48];
static void Log(const char* s) { std::strcat(g_log, s); std::strcat(g_log, ","); }
class CThing { public: long id; };
struct CGamePlayerInterface {
    long GetNumberOfQuickAccessItemButtons() const { return 3; }
    long GetNumberOfContextSensitiveItemButtons() const { return 2; }
};
struct CPlayer { long pad[3]; CGamePlayerInterface* PlayerInterface; };
static CGamePlayerInterface g_gpi;
static CPlayer g_player = { { 0, 0, 0 }, &g_gpi };
struct CPlayerManager { const CPlayer& GetMainPlayer() const { return g_player; } };
static CPlayerManager g_pm;
template<class T> struct Vec {                              // logs its sizing calls
    const char* tag; long n; T fill; bool filled;
    Vec() : tag(""), n(-1), fill(T()), filled(false) { }
    void resize(long count, const T& x) { n = count; fill = x; filled = true; std::sprintf(g_num, "%s%ld/%ld", tag, count, (long)x); Log(g_num); }
    void resize(long count) { n = count; std::sprintf(g_num, "%s%ld", tag, count); Log(g_num); }
};
struct Fade { long v; Fade() : v(0) { } operator long() const { return v; } };
struct Handle { long v; Handle() : v(0) { } operator long() const { return v; } };
struct EditBoxList { EditBoxList() { Log("EditBoxes"); } };
struct ComponentMap { ComponentMap() { Log("Map"); } };
namespace NInventory { class CTCInventoryBase { public: CTCInventoryBase(CThing& o) { std::sprintf(g_num, "Base%ld", o.id); Log(g_num); }
    virtual ~CTCInventoryBase() { } const CPlayerManager& PeekPlayerManager() const { return g_pm; } unsigned char body[0x12C]; }; }
namespace NHeroInformationScreens { class CBase { public: CBase() { Log("CBase"); } virtual bool IsInventoryScreen() const { return true; } }; }
struct CRightHandedSet { float m[6]; };
class CTCInventory : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
public:
    enum CURRENT_OPEN_MENU { NONE };
    CTCInventory(CThing& owner);
    long ThingToAssign, ThingSlotToSwap; void* PComponentSlotToSwap; long ScreenToShortcut;
    EditBoxList EditBoxes;
    Vec<long> QuickAccessItems, ContextSensitiveItems;
    Vec<Fade> ContextSensitiveFadeTimes;
    Vec<Handle> InventoryMainPrimitiveHandles, QuickAccessPrimitiveHandles, QuickAccessUnusableIconPrimitiveHandles;
    CRightHandedSet OldObjectRHSet; float OldRotationAngle; CRightHandedSet CurrentObjectRHSet; float CurrentRotationAngle;
    long ItemRHSetsApplyTo; bool EnableQuickAccessAssign, EnableQuickAccessRemove, QuickAccessFlashState; long QuickAccessFlashTimer;
    bool ContextSensitiveUpdate;
    Vec<long> NumberOfCSOpinionExpressions, LastCSOpinionExpression, LastButOneCSOpinionExpression;
    ComponentMap ItemsMenuEntries, AssignedIcons;
    void* PMouse_Pointer; void* PTop_Level_List; CURRENT_OPEN_MENU CurrentOpenMenu; float AccumFadeTime;
};
CTCInventory::CTCInventory(CThing& owner)                  // the row's initialisers and body
    : NInventory::CTCInventoryBase(owner),
      ThingToAssign(0),
      ThingSlotToSwap(0),
      PComponentSlotToSwap(0),
      ScreenToShortcut(-1),
      OldRotationAngle(0.0f),
      CurrentRotationAngle(0.0f),
      ItemRHSetsApplyTo(0),
      ContextSensitiveUpdate(false),
      AccumFadeTime(0.0f)
{
    QuickAccessItems.tag = "QA"; QuickAccessUnusableIconPrimitiveHandles.tag = "QU"; QuickAccessPrimitiveHandles.tag = "QP";
    ContextSensitiveItems.tag = "CI"; ContextSensitiveFadeTimes.tag = "CF"; NumberOfCSOpinionExpressions.tag = "O1";
    LastCSOpinionExpression.tag = "O2"; LastButOneCSOpinionExpression.tag = "O3";
    long quickAccessSlots = PeekPlayerManager().GetMainPlayer().PlayerInterface->GetNumberOfQuickAccessItemButtons();
    QuickAccessItems.resize(quickAccessSlots, 0);
    QuickAccessUnusableIconPrimitiveHandles.resize(quickAccessSlots);
    QuickAccessPrimitiveHandles.resize(quickAccessSlots * 2);
    long contextSensitiveSlots = PeekPlayerManager().GetMainPlayer().PlayerInterface->GetNumberOfContextSensitiveItemButtons();
    ContextSensitiveItems.resize(contextSensitiveSlots);
    ContextSensitiveFadeTimes.resize(contextSensitiveSlots);
    NumberOfCSOpinionExpressions.resize(6, 0);
    LastCSOpinionExpression.resize(6, 0);
    LastButOneCSOpinionExpression.resize(6, 0);
    PMouse_Pointer = 0;
    PTop_Level_List = 0;
    CurrentOpenMenu = (CURRENT_OPEN_MENU)0;
}
int main()
{
    CThing owner; owner.id = 42;
    static double buf[(sizeof(CTCInventory) + sizeof(double) - 1) / sizeof(double)];
    std::memset(buf, 0x5a, sizeof buf);
    CTCInventory* inv = new (buf) CTCInventory(owner);
    const char* want = "Base42,CBase,EditBoxes,Map,Map,QA3/0,QU3,QP6,CI2,CF2,O16/0,O26/0,O36/0,";
    bool ok = std::strcmp(g_log, want) == 0 && inv->ThingToAssign == 0 && inv->ThingSlotToSwap == 0 && inv->PComponentSlotToSwap == 0
        && inv->ScreenToShortcut == -1 && inv->OldRotationAngle == 0.0f && inv->CurrentRotationAngle == 0.0f && inv->ItemRHSetsApplyTo == 0
        && !inv->ContextSensitiveUpdate && inv->AccumFadeTime == 0.0f && inv->PMouse_Pointer == 0 && inv->PTop_Level_List == 0
        && inv->CurrentOpenMenu == 0 && inv->QuickAccessFlashTimer == 0x5a5a5a5a && inv->InventoryMainPrimitiveHandles.n == -1;
    if (!ok) { std::printf("got %s\n00590d32_TEST FAIL\n", g_log); return 1; }
    std::printf("00590d32_TEST PASS\n");
    return 0;
}
