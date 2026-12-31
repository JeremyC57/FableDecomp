// Behaviour test for 0x0064A3ED NPlayerGui::CDrawQuestInfo::AddElement(CCountedPointer<CQuestInfoElement>): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_g_manager")
#pragma comment(linker, "/alternatename:@row@16=?AddElement@CDrawQuestInfo@NPlayerGui@@AAEXV?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Element { void* table; long id, script; float scale; long rest[3]; };
struct Info { unsigned long count; void (__fastcall* destroy)(void*); void* data; };
struct Node { Node* next; Node* prev; Element* data; Info* info; };
extern "C" { void* g_manager[2]; }   // CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass
static int g_deletes, g_destroys; void operator delete(void*) { ++g_deletes; } static void __fastcall Destroy(void*) { ++g_destroys; }
static unsigned char g_draw[0x80], g_quests[0x100]; static Node g_head, g_nodes[4]; static Element g_e[5]; static Info g_i[5];
extern "C" void __fastcall row(void* t, void*, Element* data, Info* info);   // the pointer comes by value

int main()
{
    static const long ids[] = { -4, 0, 3, 11 }; static const float scales[] = { 0.0f, 10.0f, -10.0f, 40.0f }, scaled[] = { 0.0f, 7.0f, -7.0f, 28.0f };
    long quest[4] = { 73, 1, 2, 3 };
    for (int active = 0; active < 2; ++active) for (int n = 0; n <= 4; ++n) for (int r = 0; r < 4; ++r) for (int s = 0; s < 4; ++s) for (int counted = 0; counted < 3; ++counted) {
        ++g_case; memset(g_draw, 0x33, sizeof g_draw); memset(g_quests, 0x33, sizeof g_quests); g_manager[0] = g_quests; g_manager[1] = 0; *(long**)(g_quests + 0x88) = active ? quest : 0;
        *(Node**)(g_draw + 0x58) = &g_head; g_head.next = g_head.prev = &g_head; g_deletes = g_destroys = 0; long highest = 0;
        for (int i = 0; i < 5; ++i) { g_e[i].table = 0; g_e[i].id = i < 4 ? ids[(i + r) % 4] : 999; g_e[i].script = 500 + i; g_e[i].scale = i < 4 ? 1.0f : scales[s]; g_i[i].count = counted == 2 ? 6 : 1; g_i[i].destroy = Destroy; g_i[i].data = &g_e[i]; }
        for (int k = 0; k < n; ++k) { Node* q = &g_nodes[k]; q->data = &g_e[k]; q->info = &g_i[k]; q->next = &g_head; q->prev = g_head.prev; g_head.prev->next = q; g_head.prev = q; if (g_e[k].id > highest) highest = g_e[k].id; }
        Node* last = g_head.prev; row(g_draw, 0, &g_e[4], counted ? &g_i[4] : 0);
        Node* added = g_head.prev; CHECK(added != last && added != &g_head && added->next == &g_head && added->prev == last && last->next == added);
        CHECK(added->data == &g_e[4] && added->info == (counted ? &g_i[4] : 0));
        CHECK(g_i[4].count == (unsigned long)(counted == 2 ? 6 : 1));       // one reference more in the list, the parameter's own one given back
        CHECK(g_deletes == 0 && g_destroys == 0);
        CHECK(g_e[4].id == highest + 1 && g_e[4].script == (active ? 73 : 504) && g_e[4].scale == scaled[s]);
        for (int m = 0; m < 4; ++m) CHECK(g_e[m].id == ids[(m + r) % 4] && g_e[m].script == 500 + m && g_e[m].scale == 1.0f && g_i[m].count == (unsigned long)(counted == 2 ? 6 : 1));
        free(added);
    }
    puts("0064a3ed_TEST PASS");
    return 0;
}
