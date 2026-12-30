// Behaviour test for 0x008650E0, on the row's own object: UpdateHitNotification erases every flash whose CreationFrame is before the
// world frame, shifting the survivors down by element assignment (list operator= + frame) and destroying the vacated last element.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_UPDATE_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_WEAPON_TRAIL_LIST_BASE_DTOR_SIZE_BODY
#include "fable_string.h"
#include "engine/CTCCreatureHitNotification.h"
#include "engine/CWorld.h"
#include <stdio.h>
#include <string.h>
typedef std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> CWeaponTrailList;

struct SNode { SNode* Next; SNode* Prev; unsigned char Data[sizeof(CEnginePrimitiveWeaponTrail::CWeaponTrailEntry)]; };
static SNode g_pool[32]; static bool g_used[32]; static int g_live = 0, g_worlds = 0; static const void* g_component = 0;
static SNode* NewNode() { for (int i = 0; i < 32; ++i) if (!g_used[i]) { g_used[i] = true; ++g_live; return &g_pool[i]; } return 0; }
extern "C" void __cdecl free(void* p)                     // what the row's object calls; blocks of the C library are left alone
{
    SNode* n = (SNode*)p;
    if (n >= g_pool && n < g_pool + 32 && g_used[n - g_pool]) { g_used[n - g_pool] = false; --g_live; memset(n, 0xdd, sizeof(SNode)); }
}

static void Init(void* list) { SNode* n = NewNode(); n->Next = n->Prev = n; *(SNode**)list = n; }
static void PushBack(void* list, unsigned char v)
{
    SNode* head = *(SNode**)list; SNode* n = NewNode(); memset(n->Data, v, sizeof(n->Data));
    n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n;
}
static int Size(void* list) { SNode* head = *(SNode**)list; int c = 0; for (SNode* n = head->Next; n != head; n = n->Next) ++c; return c; }
static int Front(void* list) { return (*(SNode**)list)->Next->Data[0]; }

static long g_frame = 0;
long __fastcall CWorld::GetFrame() { return g_frame; }
CWorld& CTCBase::GetWorld() const { ++g_worlds; g_component = this; return *(CWorld*)g_pool; }
template <> CWeaponTrailList& CWeaponTrailList::operator=(const CWeaponTrailList& other)
{
    if (this != &other) {
        SNode* head = *(SNode**)this;
        for (SNode* n = head->Next; n != head; ) { SNode* next = n->Next; free(n); n = next; }
        head->Next = head->Prev = head;
        SNode* from = *(SNode**)&other;
        for (SNode* n = from->Next; n != from; n = n->Next) PushBack(this, n->Data[0]);
    }
    return *this;
}

struct SFlash { void* List; long Frame; };
struct SComponent { unsigned char Base[12]; SFlash* First; SFlash* Last; SFlash* End; };

int main()
{
    SFlash flash[4]; long frames[4] = { 5, 10, 3, 12 };
    for (int i = 0; i < 4; ++i) { Init(&flash[i].List); PushBack(&flash[i].List, (unsigned char)(100 + i)); if (i == 1) PushBack(&flash[i].List, 200); flash[i].Frame = frames[i]; }
    SComponent c; memset(&c, 0, sizeof(c)); c.First = flash; c.Last = c.End = flash + 4;
    CTCCreatureHitNotification* tc = (CTCCreatureHitNotification*)&c;
    int fails = 0;
    if (sizeof(SComponent) != sizeof(CTCCreatureHitNotification) || g_live != 9) ++fails;

    g_frame = 6; tc->UpdateHitNotification();             // frames 5 and 3 are older: erased
    if (c.First != flash || c.Last != flash + 2 || c.End != flash + 4) ++fails;
    if (flash[0].Frame != 10 || Size(&flash[0].List) != 2 || Front(&flash[0].List) != 101) ++fails;
    if (flash[1].Frame != 12 || Size(&flash[1].List) != 1 || Front(&flash[1].List) != 103) ++fails;
    if (g_live != 2 + 3) ++fails;                         // two heads and three entries stay
    if (g_worlds != 1 || g_component != tc) ++fails;

    g_frame = 10; tc->UpdateHitNotification();            // nothing is older than frame 10
    if (c.Last != flash + 2 || g_live != 5) ++fails;

    g_frame = 100; tc->UpdateHitNotification();           // everything goes
    if (c.Last != flash || g_live != 0) ++fails;

    printf(fails ? "008650e0_TEST FAIL %d\n" : "008650e0_TEST PASS\n", fails);
    return fails ? 1 : 0;
}
