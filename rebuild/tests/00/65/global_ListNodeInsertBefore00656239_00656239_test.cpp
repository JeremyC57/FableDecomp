// Behaviour test for 0x00656239: list<CChangeText>::insert(iterator, const CChangeText&)
// The new node stands between the place and its predecessor, all four links are right, and the iterator that comes back is the new node.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_self[0x100]; static char* const self = g_self;
static void* g_to; static char g_text[0x24];
extern "C" void* __fastcall CopyText(void* p, void* edx, void* from) { CHECK(from == g_text); g_to = p; Log("copy"); return p; }
#pragma comment(linker, "/alternatename:??0CChangeText@CStatBar@NPlayerGui@@QAE@ABV012@@Z=@CopyText@12")
struct Node { Node* Next; Node* Prev; };
extern "C" Node** __fastcall Function(void* self, void* edx, Node** result, Node* place, void* text);
#pragma comment(linker, "/alternatename:@Function@20=?insert@?$list@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@QAE?AU?$_List_iterator@VCChangeText@CStatBar@NPlayerGui@@U?$_Nonconst_traits@VCChangeText@CStatBar@NPlayerGui@@@std@@@2@U32@ABVCChangeText@CStatBar@NPlayerGui@@@Z")
int main()
{
    Node head, a, b; head.Next = &a; a.Next = &b; b.Next = &head; head.Prev = &b; b.Prev = &a; a.Prev = &head; Node* r = 0;
    CHECK(Function(g_self, 0, &r, &b, g_text) == &r); EXPECT("copy "); CHECK(g_to == r + 1); CHECK(a.Next == r && r->Prev == &a && r->Next == &b && b.Prev == r && b.Next == &head && a.Prev == &head && head.Next == &a && head.Prev == &b);
    Node* q = 0; Function(g_self, 0, &q, &head, g_text); EXPECT("copy "); CHECK(q != r && b.Next == q && q->Prev == &b && q->Next == &head && head.Prev == q && head.Next == &a);
    printf(g_fails ? "00656239_TEST FAIL\n" : "LISTINSERT_00656239_PASS\n");
    return g_fails ? 1 : 0;
}
