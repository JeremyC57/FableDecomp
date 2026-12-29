// Behaviour test for 0x006567EC: list<CChangeText>::push_back(const CChangeText&)
// Three texts one after the other: each new node becomes the last of the ring, and the text is copied into it.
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
extern "C" void __fastcall Function(void* self, void* edx, void* text);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$list@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@QAEXABVCChangeText@CStatBar@NPlayerGui@@@Z")
int main()
{
    Node head; head.Next = head.Prev = &head; Node* list = &head; Node* last = &head;
    for (int i = 0; i < 3; ++i) { Function(&list, 0, g_text); EXPECT("copy "); Node* n = head.Prev; CHECK(n != last && n->Prev == last && last->Next == n && n->Next == &head && g_to == n + 1 && list == &head); last = n; }
    printf(g_fails ? "006567ec_TEST FAIL\n" : "LISTPUSH_006567ec_PASS\n");
    return g_fails ? 1 : 0;
}
