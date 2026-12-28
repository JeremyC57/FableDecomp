// Behaviour test for 0x006AC140, CThingPlayerCreature::ResetThingReactions. It links the row's object, the list and its copy of GetAllLeafThings (0x006AE830) included.
// For every AI creature that thing scans see, in the order of the type list: the pointer to its last attacker (+0xF4) is set to null, once. The others keep theirs.
// Every node of the function's own list is given back exactly once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ResetThingReactions@8=?ResetThingReactions@CThingPlayerCreature@@IAEXXZ")
#pragma comment(linker, "/alternatename:?GetThingSearchTools@CThing@@IAEAAVCThingSearchTools@@XZ=@GetThingSearchTools@4")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=@PeekTypeList@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerConstructor@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestructor@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Node { Node* Next; Node* Prev; void* Value; };
struct Pointer { void* Table; void* Item; };
extern "C" void __fastcall ResetThingReactions(void* creature, int);

static int g_player, g_tools, g_bad, g_temporaries, g_frees, g_lists;
static void* g_freed[16];
extern "C" void __cdecl free(void* p) { if (p && g_frees < 16) g_freed[g_frees++] = p; }   // notes every block and gives nothing back
static unsigned char g_things[5][0x100];
static int g_sets[5];
static Node g_nodes[6];
static Node* g_typeList = &g_nodes[5];

extern "C" void* __fastcall GetThingSearchTools(void* thing) { if (thing != &g_player) g_bad = 1; return &g_tools; }
extern "C" void* __fastcall PeekTypeList(void* tools, int, long type) { ++g_lists; if (tools != &g_tools || type != 1) g_bad = 1; return &g_typeList; }
extern "C" void* __fastcall PointerConstructor(Pointer* p) { ++g_temporaries; p->Item = &g_player; return p; }
extern "C" void __fastcall PointerDestructor(Pointer*) { --g_temporaries; }
extern "C" void* __fastcall GetPItem(Pointer* p) { return p->Item; }
extern "C" void __fastcall SetPItem(Pointer* p, int, void* item)
{
    p->Item = item;
    for (int i = 0; i < 5; ++i) if ((unsigned char*)p == g_things[i] + 0xF4) { ++g_sets[i]; if (item != 0) g_bad = 1; for (int j = i + 1; j < 5; ++j) if (g_sets[j]) g_bad = 1; }
}

static bool Run(const char* what, int count, const unsigned char* states)
{
    Node* head = g_typeList; head->Next = head->Prev = head; int seen = 0;
    for (int i = 0; i < 5; ++i) {
        std::memset(g_things[i], 0xCD, sizeof g_things[i]); ((Pointer*)(g_things[i] + 0xF4))->Item = &g_tools; g_sets[i] = 0;
        if (i < count) { Node* n = &g_nodes[i]; n->Value = g_things[i]; n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n; g_things[i][0x91] = states[i]; }
    }
    g_frees = g_temporaries = g_lists = 0;
    ResetThingReactions(&g_player, 0);
    bool good = !g_bad && g_temporaries == 0 && g_lists == 1;
    for (int j = 0; j < 5; ++j) {
        bool hit = j < count && states[j] == 0x0C; seen += hit;
        good = good && g_sets[j] == (hit ? 1 : 0) && ((Pointer*)(g_things[j] + 0xF4))->Item == (hit ? 0 : (void*)&g_tools);
    }
    good = good && g_frees == seen + 1;                                    // one node for each creature and the head
    for (int k = 0; k < g_frees; ++k) for (int m = 0; m < k; ++m) if (g_freed[k] == g_freed[m]) good = false;
    if (!good) std::printf("006ac140_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    static const unsigned char mixed[5] = { 0x0C, 0x0D, 0x0C, 0x2C, 0x0C };   // seen, dead, seen, in limbo, seen
    static const unsigned char none[2] = { 0x0D, 0x04 };
    if (!Run("mixed list", 5, mixed) || !Run("nothing to be seen", 2, none) || !Run("empty list", 0, 0)) return 1;
    std::printf("006ac140_TEST PASS\n");
    return 0;
}
