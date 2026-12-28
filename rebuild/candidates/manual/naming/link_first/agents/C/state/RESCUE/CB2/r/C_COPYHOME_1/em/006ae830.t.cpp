// Behaviour test for 0x006AE830, CThingSearchTools::GetAllLeafThings<CThingAICreature, list<CThingAICreature*>, CThingFilter_None>. It links the row's object.
// The type list 1 of the search tools is read; every thing that scans see (+0x91: in scans 0x04, activated 0x08, not dead 0x01, not in limbo 0x20) goes to
// the end of the caller's list in the order of the type list, in a node of its own; what the list held before stays, and the type list and the things are only read.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@GetAllLeafThings@16=??$GetAllLeafThings@VCThingAICreature@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=@PeekTypeList@12")

struct Node { Node* Next; Node* Prev; void* Value; };
extern "C" void __fastcall GetAllLeafThings(void* tools, int, const void* filter, Node** things);

static int g_tools, g_reads, g_bad;
static unsigned char g_things[9][0xA0];
static Node g_typeNodes[10], g_ownHead, g_ownFirst;
static Node* g_typeList;
extern "C" void* __fastcall PeekTypeList(void* tools, int, long type) { ++g_reads; if (tools != &g_tools || type != 1) g_bad = 1; return &g_typeList; }

static void SetTypeList(int count)
{
    Node* head = &g_typeNodes[9]; g_typeList = head; head->Next = head->Prev = head; head->Value = 0;
    for (int i = 0; i < count; ++i) { Node* n = &g_typeNodes[i]; n->Value = g_things[i]; n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n; }
}

static bool Run(const char* what, int count, const unsigned char* states, const int* seen, int seenCount)
{
    std::memset(g_things, 0xCD, sizeof g_things);
    for (int i = 0; i < count; ++i) g_things[i][0x91] = states[i];
    SetTypeList(count);
    Node before[10]; std::memcpy(before, g_typeNodes, sizeof before);
    int filter = 0; Node* list = &g_ownHead; g_reads = 0;
    g_ownHead.Next = g_ownHead.Prev = &g_ownFirst; g_ownFirst.Next = g_ownFirst.Prev = &g_ownHead; g_ownFirst.Value = &g_tools;
    GetAllLeafThings(&g_tools, 0, &filter, &list);
    bool good = !g_bad && g_reads == 1 && list == &g_ownHead && g_ownHead.Next == &g_ownFirst && g_ownFirst.Value == &g_tools && std::memcmp(before, g_typeNodes, sizeof before) == 0;
    Node* n = g_ownFirst.Next; Node* prev = &g_ownFirst;
    for (int j = 0; good && j < seenCount; ++j) { good = n != &g_ownHead && n->Value == g_things[seen[j]] && n->Prev == prev; prev = n; n = n->Next; }
    good = good && n == &g_ownHead && g_ownHead.Prev == prev;
    if (!good) std::printf("006ae830_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    static const unsigned char mixed[8] = { 0x0C, 0x0D, 0x08, 0x04, 0x2C, 0xDE, 0x00, 0x0C };   // seen; dead; not in scans; not activated; in limbo; seen, with other bits; nothing set; seen
    static const int seenMixed[3] = { 0, 5, 7 };
    static const unsigned char none[3] = { 0x0D, 0x2C, 0x21 };
    if (!Run("mixed list", 8, mixed, seenMixed, 3)) return 1;
    if (!Run("nothing to be seen", 3, none, 0, 0)) return 1;
    if (!Run("empty list", 0, 0, 0, 0)) return 1;
    std::printf("006ae830_TEST PASS\n");
    return 0;
}
