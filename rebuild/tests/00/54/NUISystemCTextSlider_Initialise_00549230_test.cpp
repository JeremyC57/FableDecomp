// Behaviour test for NUISystem::CTextSlider::Initialise 0x00549230, linked with the row's object. After the base class the right arrow and then the left one go to the parent of
// the slider (through a counted pointer of their own), get that parent and are initialised; the selected child, if there is one with that number, changes to state 3; one action
// parameter with the number of the selected child is put at the end of the list of every action; and the time of the last input becomes the present time.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<..>
struct SNode { SNode* next; SNode* previous; void* value; };                                      // node of list<CActionParam*>
struct SAction { long type; SNode* parameters; void* thingParameters; bool valid; };              // CAction
struct SVector { SPointer* start; SPointer* finish; SPointer* end; };
struct SParam { void** table; long type; unsigned long value; };                                  // CActionParamULONG
struct SComponent { void** table; const char* name; };
union USlider { void** table; char bytes[0x198]; unsigned long words[0x198 / 4]; };
static int g_faults; static char g_log[1024];
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
static void Log(const char* text, const void* of) { if (strlen(g_log) + 40 < sizeof g_log) { strcat(g_log, text); if (of) { strcat(g_log, " "); strcat(g_log, ((const SComponent*)of)->name); } strcat(g_log, ";"); } else Check(false, "the log is full"); }
static char g_pool[8][16]; static int g_live[8], g_news;
void* __cdecl operator new(size_t size) { if (g_news == 8 || size != 12) { Check(false, "operator new"); exit(1); } g_live[g_news] = 1; memset(g_pool[g_news], 0x5a, 16); return g_pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_pool[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0;
}
static USlider g_slider; static SComponent g_parent = { 0, "parent" }, g_left = { 0, "left" }, g_right = { 0, "right" }, g_children[3] = { { 0, "child0" }, { 0, "child1" }, { 0, "child2" } };
static SPointer g_kept[2]; static int g_keptCount, g_added, g_destroyed; static bool g_keep;
extern "C" void __fastcall BaseInitialise(void* self) { Check(self == &g_slider, "CChangingStateComponent::Initialise"); Log("base", 0); }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); exit(1); }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check((self == &g_left || self == &g_right) && flag == 1, "slot 0"); ++g_destroyed; return self; }
static void* __fastcall GetParent(void* self) { Check(self == &g_slider, "GetParent"); return &g_parent; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && child->info != 0 && child->info->references == 1 && child->info->data == child->data && g_added < 2, "AddChild"); Log("add", child->data); ++g_added;
    if (g_keep && g_keptCount < 2) { g_kept[g_keptCount] = *child; ++g_kept[g_keptCount++].info->references; }
}
static void __fastcall SetParent(void* self, int, void* parent) { Check(parent == &g_parent, "SetParent"); Log("parent", self); }
static void __fastcall Initialise(void* self) { Log("initialise", self); }
static void __fastcall ChangeState(void* self, int, unsigned long state) { Check(state == 3, "ChangeState"); Log("state", self); }
#pragma comment(linker, "/alternatename:?Initialise@CChangingStateComponent@NUISystem@@UAEXXZ=@BaseInitialise@4")
extern "C" void __fastcall InitialiseSlider(void* self);
#pragma comment(linker, "/alternatename:@InitialiseSlider@4=?Initialise@CTextSlider@NUISystem@@UAEXXZ")

static void Run(bool keep, bool right, bool left, unsigned long children, unsigned long selected, int actions, const char* log)
{
    static SPointer child[3], action[2]; static SAction act[2]; static SNode end[2], first; int i; int before = g_faults;
    void** table = g_slider.table; memset(&g_slider, 0x33, sizeof g_slider); g_slider.table = table; g_log[0] = 0; g_news = g_keptCount = g_added = g_destroyed = 0; g_keep = keep; memset(g_live, 0, sizeof g_live);
    for (i = 0; i < 3; ++i) { child[i].data = &g_children[i]; child[i].info = 0; }
    for (i = 0; i < 2; ++i) { end[i].next = end[i].previous = &end[i]; act[i].parameters = &end[i]; action[i].data = &act[i]; action[i].info = 0; }
    end[1].next = end[1].previous = &first; first.next = first.previous = &end[1]; first.value = &first;                  // the second action has a parameter already
    SVector* c = (SVector*)&g_slider.bytes[0xb0]; SVector* a = (SVector*)&g_slider.bytes[0x16c]; memset(c, 0, sizeof *c); memset(a, 0, sizeof *a);
    if (children) { c->start = child; c->finish = child + children; c->end = child + 3; } if (actions) { a->start = action; a->finish = action + actions; a->end = action + 2; }
    ((float*)g_slider.words)[0x30 / 4] = 12.75f; g_slider.words[0x15c / 4] = selected; *(void**)&g_slider.bytes[0x18c] = left ? &g_left : 0; *(void**)&g_slider.bytes[0x190] = right ? &g_right : 0;
    USlider was = g_slider;
    InitialiseSlider(&g_slider);
    if (strcmp(g_log, log)) { printf("FAIL the calls\n  %s\n  %s\n", g_log, log); ++g_faults; }
    ((float*)was.words)[0x180 / 4] = 12.75f; Check(!memcmp(&was, &g_slider, sizeof was), "only the time of the last input changes in the slider");
    Check(g_news == g_added + (actions ? 1 : 0) && g_added == (left ? 1 : 0) + (right ? 1 : 0), "the blocks"); if (g_faults != before) return;
    if (!keep) { Check(g_destroyed == g_added && (g_added < 1 || g_live[0] == 0) && (g_added < 2 || g_live[1] == 0), "nobody keeps it: destroyed once, the count block freed once"); g_destroyed = 0; }
    for (i = 0; i < g_keptCount; ++i) Check(g_live[i] == 1 && g_kept[i].info->references == 1, "the parent holds the only reference");
    SNode* n0 = end[0].next; SNode* n1 = first.next; SParam* p = actions ? (SParam*)g_pool[g_added] : 0;
    if (actions > 0) { Check(n0 != &end[0] && n0->value == p && n0->next == &end[0] && n0->previous == &end[0] && end[0].previous == n0, "the list of the first action"); } else Check(n0 == &end[0], "no action: nothing in a list");
    if (actions > 1) { Check(n1 != &end[1] && n1->value == p && n1->next == &end[1] && n1->previous == &first && end[1].previous == n1 && end[1].next == &first, "the list of the second action"); } else Check(n1 == &end[1], "the other list");
    if (g_faults != before) return;
    if (actions > 0) free(n0); if (actions > 1) free(n1);
    if (p) { Check(p->type == 5 && p->value == selected, "the parameter"); ((void* (__fastcall*)(void*, int, unsigned))p->table[0])(p, 0, 1); Check(g_live[g_added] == 0, "the class table of the parameter"); }
    for (i = 0; i < g_keptCount; ++i) { --g_kept[i].info->references; g_kept[i].info->destroy(g_kept[i].data); operator delete(g_kept[i].info); } Check(g_destroyed == g_keptCount, "the delete function");
}
int main()
{
    static void *own[160], *parent[160], *arrow[160], *child[160]; for (int i = 0; i < 160; ++i) own[i] = parent[i] = arrow[i] = child[i] = (void*)OtherSlot;
    own[0xd0 / 4] = (void*)GetParent; parent[0xec / 4] = (void*)AddChild; arrow[0] = (void*)Destroy; arrow[0xcc / 4] = (void*)SetParent; arrow[0xac / 4] = (void*)Initialise; child[0xc0 / 4] = (void*)ChangeState;
    g_slider.table = own; g_parent.table = parent; g_left.table = g_right.table = arrow; g_children[0].table = g_children[1].table = g_children[2].table = child;
    Run(true, true, true, 3, 1, 2, "base;add right;parent right;initialise right;add left;parent left;initialise left;state child1;"); Run(true, false, true, 3, 0, 1, "base;add left;parent left;initialise left;state child0;");
    Run(true, true, false, 2, 2, 2, "base;add right;parent right;initialise right;"); Run(true, false, false, 0, 0, 0, "base;"); Run(true, false, false, 3, 0xffffffffUL, 1, "base;"); Run(true, false, false, 3, 2, 0, "base;state child2;");
    Run(false, true, true, 1, 0, 2, "base;add right;parent right;initialise right;add left;parent left;initialise left;state child0;");
    if (g_faults) return 1;
    printf("00549230_TEST PASS\n"); return 0;
}
