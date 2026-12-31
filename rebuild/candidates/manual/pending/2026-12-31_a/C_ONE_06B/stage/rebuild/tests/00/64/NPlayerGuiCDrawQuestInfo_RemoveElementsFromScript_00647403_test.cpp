// Behaviour test for 0x00647403 NPlayerGui::CDrawQuestInfo::RemoveElementsFromScript(long script): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?DisplayQuestInfo@CDrawQuestInfo@NPlayerGui@@QAEX_N@Z=@display@12")
#pragma comment(linker, "/alternatename:?erase@?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@2@U32@@Z=@erase@16")
#pragma comment(linker, "/alternatename:@row@12=?RemoveElementsFromScript@CDrawQuestInfo@NPlayerGui@@QAEXJ@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static char g_log[64]; static int g_l; static void Log(char c) { if (g_l < 63) g_log[g_l++] = c; g_log[g_l] = 0; }
struct Element { virtual void v0() { Log('?'); } virtual bool IsActive() { Log('?'); return true; } virtual void Clear() { Log((char)('0' + tag)); } virtual long GetType() { Log('?'); return 0; } long id, script; float scale; long handles[3]; int tag; };
struct Node { Node* next; Node* prev; Element* data; long* count; };
static unsigned char g_info[0x80]; static Node g_head, g_nodes[5]; static Element g_e[5]; static int g_bad, g_shown; static Node** List() { return (Node**)(g_info + 0x58); }
static void Build(int n, const long* ids, bool script) { memset(g_info, 0x33, sizeof g_info); *List() = &g_head; g_head.next = g_head.prev = &g_head; g_l = g_bad = g_shown = 0; g_log[0] = 0;
    for (int i = 0; i < n; ++i) { g_e[i].tag = i; g_e[i].id = script ? 1000 + i : ids[i]; g_e[i].script = script ? ids[i] : 1000 + i; Node* q = &g_nodes[i]; q->data = &g_e[i]; q->next = &g_head; q->prev = g_head.prev; g_head.prev->next = q; g_head.prev = q; } }
extern "C" Node** __fastcall erase(Node** list, void*, Node** result, Node* at) { Log((char)('A' + at->data->tag)); if (list != List()) ++g_bad; at->prev->next = at->next; at->next->prev = at->prev; *result = at->next; at->next = at->prev = 0; return result; }
extern "C" void __fastcall display(void* t, void*, unsigned char on) { Log('s'); if (t != g_info || on) ++g_bad; }
extern "C" void __fastcall row(void* t, void*, long id);

int main()
{
    for (int n = 0; n <= 5; ++n) for (int c = 0; c < 32; ++c) {
        ++g_case; long ids[5]; for (int i = 0; i < 5; ++i) ids[i] = c >> i & 1 ? 6 : 7;
        Build(n, ids, true); row(g_info, 0, 6);
        char want[32]; int w = 0, left = 0; for (int k = 0; k < n; ++k) if (ids[k] == 6) { want[w++] = (char)('0' + k); want[w++] = (char)('A' + k); } else ++left;      // every one of the script, in order
        if (!left) want[w++] = 's'; want[w] = 0; CHECK(g_bad == 0 && strcmp(want, g_log) == 0);
        int seen = 0; for (Node* q = g_head.next; q != &g_head; q = q->next) { CHECK(q->data->script == 7); ++seen; } CHECK(seen == left);
    }
    puts("00647403_TEST PASS");
    return 0;
}
