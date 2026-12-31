// Behaviour test for 0x00655EEA std::list<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> >::erase(iterator): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:@row@16=?erase@?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@2@U32@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Unused { void* table; long id, script; float scale; long rest[3]; };
struct Info { unsigned long count; void (__fastcall* destroy)(void*); void* data; };
struct Node { Node* next; Node* prev; void* data; Info* info; };
static char g_log[32]; static int g_l; static void Log(char c) { if (g_l < 31) g_log[g_l++] = c; g_log[g_l] = 0; }
static Node *g_head, g_nodes[4]; static Info g_i[4]; static int g_data[4]; static int g_bad; static Node* g_at;
extern "C" void __cdecl free(void* p) { if (p == g_at) { Log('n'); if (g_at->data || g_at->info) ++g_bad; } }   // the program's only free: the node's pointer must be cleared before
void operator delete(void* p) { Log('i'); if (p != g_at->info) ++g_bad; }
static void __fastcall Destroy(void* p) { Log('d'); if (p != g_i[g_at - g_nodes].data) ++g_bad; }
extern "C" Node** __fastcall row(Node** list, void*, Node** result, Node* at);

int main()
{
    for (int n = 1; n <= 3; ++n) for (int at = 1; at <= n; ++at) for (int count = 0; count < 4; ++count) {     // g_nodes[0] is the sentinel; count 0: a pointer without a count block
        ++g_case; for (int i = 0; i <= n; ++i) { g_nodes[i].next = &g_nodes[(i + 1) % (n + 1)]; g_nodes[i].prev = &g_nodes[(i + n) % (n + 1)]; g_i[i].count = count ? count : 9; g_i[i].destroy = Destroy; g_i[i].data = &g_data[i]; g_nodes[i].data = &g_data[i]; g_nodes[i].info = count ? &g_i[i] : 0; }
        g_head = &g_nodes[0]; g_at = &g_nodes[at]; g_l = g_bad = 0; g_log[0] = 0; Node* result = 0; Node *before = g_at->prev, *after = g_at->next;
        CHECK(row(&g_head, 0, &result, g_at) == &result);
        CHECK(result == after && before->next == after && after->prev == before && g_head == &g_nodes[0]);
        CHECK(strcmp(g_log, count == 1 ? "din" : "n") == 0 && g_bad == 0);
        CHECK(g_i[at].count == (unsigned long)(count ? count - 1 : 9));
        for (int j = 0; j <= n; ++j) if (j != at) CHECK(g_i[j].count == (unsigned long)(count ? count : 9) && g_nodes[j].data == &g_data[j] && g_nodes[j].info == (count ? &g_i[j] : 0));
    }
    puts("00655eea_TEST PASS");
    return 0;
}
