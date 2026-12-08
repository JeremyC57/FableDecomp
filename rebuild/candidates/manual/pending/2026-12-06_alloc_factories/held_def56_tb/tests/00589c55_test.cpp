#include "fable_compiler.h"
#include <cstdio>
#include <cstring>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __forceinline inline
#define __declspec(x)
#endif
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY   // DEF56: the tree destructor is the stub below (it logs the map and empties its header)
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::pair<const long, NUISystem::CComponent*> CComponentPair;
template<> std::_Rb_tree<long, CComponentPair, std::_Select1st<CComponentPair>, std::less<long>, std::allocator<CComponentPair> >::~_Rb_tree();
#define free test_free
#define malloc test_malloc
// Behaviour test for 00589c55: the reconstructed source below (copied verbatim from src/) runs against stub callees.
// CTCInventory::~CTCInventory() -- drop the cached defs and close the PC inventory screen, then destroy the members in reverse order and both bases
// Leaf: ??1CTCInventory
#include "stlport/fable_map.h"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00589C55, length 219 bytes. Called only by the deleting destructor 0x00594CD2
// (slot 0 of CTCInventory's vtable 0x01250DE4); the catalog label "CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip"
// is propagated. Size TU (`pop ecx` after free), as the landed CTCInventoryClothing destructor 0x005B7049.
// Callees: the cached-def release @ 0x005D9320 (label "ClearCachedDefs"; called with `this` in ecx), ClosePCInventory(bool)
//          @ 0x00587847, the map<long, CComponent*> tree destructor std::_Rb_tree<...>::~_Rb_tree @ 0x00593AC7 (x2), the vector<CEnginePrimitiveHandle>
//          destructor @ 0x00440C40 (x3), the list<CEditBox*> destructor @ 0x005931F5 (labels "CActiveFile::OnReadFinished",
//          byte twins), free @ 0x00BFEA14 (x6), NInventory::CTCInventoryBase::~CTCInventoryBase @ 0x005C00A0 (tail jump).
// Layout: Ego_r.pdb CTCInventory at retail offsets (base 0x130 bytes, NHeroInformationScreens::CBase vptr +0x130,
// 12-byte vectors/maps, one-word list): ThingToAssign +0x134 .. ScreenToShortcut +0x140, EditBoxes +0x144,
// QuickAccessItems +0x148, ContextSensitiveItems +0x154, ContextSensitiveFadeTimes +0x160, the three primitive-handle
// vectors +0x16c/+0x178/+0x184, the RH sets and flash state +0x190..+0x1d4, the three opinion vectors +0x1d8/+0x1e4/+0x1f0,
// ItemsMenuEntries +0x1fc, AssignedIcons +0x208, the menu pointers +0x214.. .
// Shape: both vtables are stored first; the POD vectors free inline (`__forceinline`), the others are out-of-line
// destructors; the inline empty CBase destructor re-stores 0x0123A3E0 before the tail jump into the primary base.
// Maps (DEF56): ItemsMenuEntries / AssignedIcons (Ego_r.pdb map<long,NUISystem::CComponent *,...>) are the shared stlport/fable_map.h
//   std::map (was the row-local CComponentByLongMap with the made-up ??1CComponentByLongMap@@QAE@XZ). VC7.1 expands the implicit ~map
//   and calls the tree destructor ??1?$_Rb_tree@J...@std@@QAE@XZ out of line, as retail calls 0x00593AC7; the object's ~_Rb_tree COMDAT
//   is 0x00593AC7's body (clear 0x00593235, then the header node freed) and its ~map COMDAT is `jmp ~_Rb_tree`, retail's 0x00593EE9.
extern "C" void __cdecl free(void* block);                    // 0x00BFEA14
namespace NUISystem { class CComponent; }

template<class T> struct CPODVector {              // STLport vector of a trivially destructible element (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    FABLE_FORCEINLINE ~CPODVector()
    {
        if (_M_start)
            free(_M_start);
    }
};

namespace NInventory {
class CTCInventoryBase {                                      // vtable 0x01253DBC, retail sizeof 0x130
public:
    virtual ~CTCInventoryBase();                              // 0x005C00A0
    unsigned char _body[0x12C];
};
}
namespace NHeroInformationScreens {
class CBase {                                                 // vtable 0x0123A3E0
public:
    virtual ~CBase() {}
};
}

class CFadeInFadeOutBase { public: unsigned char _body[0x0c]; };
class CRightHandedSet { public: float m[6]; };

struct CEditBoxList {                                         // list<NUISystem::CEditBox*> (one word)
    void* _M_node;
    ~CEditBoxList();                                          // 0x005931F5
};
struct CRetailHandleVector {                                  // vector<CEnginePrimitiveHandle>
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    ~CRetailHandleVector();                                   // 0x00440C40
};
class CTCInventory : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {   // vtables 0x01250DE4 / 0x01250DD0
public:
    long                     ThingToAssign;                   // +0x134
    long                     ThingSlotToSwap;                 // +0x138
    NUISystem::CComponent*   PComponentSlotToSwap;            // +0x13c
    long                     ScreenToShortcut;                // +0x140
    CEditBoxList             EditBoxes;                       // +0x144
    CPODVector<long>         QuickAccessItems;                // +0x148
    CPODVector<long>         ContextSensitiveItems;           // +0x154
    CPODVector<CFadeInFadeOutBase> ContextSensitiveFadeTimes; // +0x160
    CRetailHandleVector      InventoryMainPrimitiveHandles;   // +0x16c
    CRetailHandleVector      QuickAccessPrimitiveHandles;     // +0x178
    CRetailHandleVector      QuickAccessUnusableIconPrimitiveHandles;   // +0x184
    CRightHandedSet          OldObjectRHSet;                  // +0x190
    float                    OldRotationAngle;                // +0x1a8
    CRightHandedSet          CurrentObjectRHSet;              // +0x1ac
    float                    CurrentRotationAngle;            // +0x1c4
    long                     ItemRHSetsApplyTo;               // +0x1c8
    bool                     EnableQuickAccessAssign;         // +0x1cc
    bool                     EnableQuickAccessRemove;         // +0x1cd
    bool                     QuickAccessFlashState;           // +0x1ce
    long                     QuickAccessFlashTimer;           // +0x1d0
    bool                     ContextSensitiveUpdate;          // +0x1d4
    CPODVector<long>         NumberOfCSOpinionExpressions;    // +0x1d8
    CPODVector<long>         LastCSOpinionExpression;         // +0x1e4
    CPODVector<long>         LastButOneCSOpinionExpression;   // +0x1f0
    std::map<long, NUISystem::CComponent*> ItemsMenuEntries;  // +0x1fc
    std::map<long, NUISystem::CComponent*> AssignedIcons;     // +0x208
    NUISystem::CComponent*   PMouse_Pointer;                  // +0x214
    NUISystem::CComponent*   PTop_Level_List;                 // +0x218
    long                     CurrentOpenMenu;                 // +0x21c
    float                    AccumFadeTime;                   // +0x220
    void ClearCachedDefs_005d9320();                          // 0x005D9320
    void ClosePCInventory(bool immediate);                    // 0x00587847
    virtual ~CTCInventory();
};

CTCInventory::~CTCInventory()
{
    ClearCachedDefs_005d9320();
    ClosePCInventory(false);
}
// ---- stubs and driver ----
#include <new>
static char g_log[1024];
static char g_num[64];
static void Log(const char* s) { std::strcat(g_log, s); std::strcat(g_log, ","); }
static bool g_armed = false;
static void* g_freed[32];
static int g_nfreed = 0;
extern "C" void test_free(void* p) { if (g_armed && g_nfreed < 32) g_freed[g_nfreed++] = p; }
static bool Freed(void* p) { for (int i = 0; i < g_nfreed; ++i) if (g_freed[i] == p) return true; return false; }
static long g_dummy[64];
#define FAKE(i) ((void*)&g_dummy[i])
NInventory::CTCInventoryBase::~CTCInventoryBase() { Log("InvBase"); }
CEditBoxList::~CEditBoxList() { Log("EditBoxes"); }
CRetailHandleVector::~CRetailHandleVector() { std::sprintf(g_num, "H%ld", (long)(size_t)m_pFirst); Log(g_num); }
template<> std::_Rb_tree<long, CComponentPair, std::_Select1st<CComponentPair>, std::less<long>, std::allocator<CComponentPair> >::~_Rb_tree()
{ std::sprintf(g_num, "M%ld", (long)(size_t)this->_M_header._M_data); Log(g_num); this->_M_header._M_data = 0; }   // the base then frees nothing
static char g_want[256];
static void SetHeader(std::map<long, NUISystem::CComponent*>& m, void* p) { *(void**)&m = p; }   // the map's first word: the tree's header node
void CTCInventory::ClearCachedDefs_005d9320() { Log("ClearDefs"); }
void CTCInventory::ClosePCInventory(bool immediate) { Log(immediate ? "Close1" : "Close0"); }
int main()
{
    static unsigned char buf[sizeof(CTCInventory)];
    CTCInventory* inv = (CTCInventory*)buf;
    inv->QuickAccessItems._M_start = (long*)FAKE(1);
    inv->ContextSensitiveItems._M_start = 0;
    inv->ContextSensitiveFadeTimes._M_start = (CFadeInFadeOutBase*)FAKE(3);
    inv->InventoryMainPrimitiveHandles.m_pFirst = (void*)1;
    inv->QuickAccessPrimitiveHandles.m_pFirst = (void*)2;
    inv->QuickAccessUnusableIconPrimitiveHandles.m_pFirst = (void*)3;
    inv->NumberOfCSOpinionExpressions._M_start = (long*)FAKE(4);
    inv->LastCSOpinionExpression._M_start = (long*)FAKE(5);
    inv->LastButOneCSOpinionExpression._M_start = (long*)FAKE(6);
    SetHeader(inv->ItemsMenuEntries, FAKE(7));
    SetHeader(inv->AssignedIcons, FAKE(8));
    g_armed = true;
    inv->CTCInventory::~CTCInventory();
    g_armed = false;
    std::sprintf(g_want, "ClearDefs,Close0,M%ld,M%ld,H3,H2,H1,EditBoxes,InvBase,", (long)(size_t)FAKE(8), (long)(size_t)FAKE(7));
    bool ok = std::strcmp(g_log, g_want) == 0 && g_nfreed == 5 &&
              g_freed[0] == FAKE(6) && g_freed[1] == FAKE(5) && g_freed[2] == FAKE(4) && g_freed[3] == FAKE(3) && g_freed[4] == FAKE(1);
    if (!ok) { std::printf("00589c55_TEST FAIL\n"); return 1; }
    std::printf("00589c55_TEST PASS\n");
    return 0;
}