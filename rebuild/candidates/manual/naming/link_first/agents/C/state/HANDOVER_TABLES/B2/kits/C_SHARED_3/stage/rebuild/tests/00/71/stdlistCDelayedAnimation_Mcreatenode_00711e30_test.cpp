// Behaviour test for 0x00711E30: list<CDelayedAnimation>::_M_create_node(const CDelayedAnimation&)
// It links the row's own object, with the _M_insert_dispatch in it. Expected from the code of Fable.exe: a node of 12 bytes, whose word at +8 is a new list of CAnimSet: a header node of 5Ch bytes and a copy of each set, in order. The links of the new node are not set.
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static bool g_on; static int g_new, g_copy; static unsigned int g_size[16];
static int g_block[16][0x18]; static const void* g_from[16]; static void* g_to[16];
static double g_library[0x2000]; static unsigned int g_used;                               // the C library asks for memory of its own before and after the test
extern "C" void* __cdecl malloc(unsigned int size)
{
    if (!g_on) { void* p = g_library + g_used; g_used += (size + 7) / 8 + 1; CHECK(g_used < 0x2000); return p; }
    CHECK(g_new < 16 && size <= sizeof g_block[0]); g_size[g_new] = size; return g_block[g_new++];
}
// the copy constructor of CAnimSet: remembers both sets and copies the 54h bytes
extern "C" void* __fastcall Copy(void* to, int, const void* from) { CHECK(g_copy < 16); g_to[g_copy] = to; g_from[g_copy++] = from; memcpy(to, from, 0x54); return to; }
#pragma comment(linker, "/alternatename:??0CAnimSet@@QAE@ABV0@@Z=@Copy@12")
struct Node { Node* next; Node* prev; int set[0x15]; };
static Node g_source[5], g_target[4];
// a list of `count` elements in nodes[1..]; nodes[0] is the header
static void MakeList(Node* nodes, int count, int mark) { for (int i = 0; i <= count; ++i) { nodes[i].next = &nodes[i < count ? i + 1 : 0]; nodes[i].prev = &nodes[i ? i - 1 : count]; for (int j = 0; j < 0x15; ++j) nodes[i].set[j] = mark + 0x100 * i + j; } }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCompleteAnimation@CAnimateThing@@QAE@XZ=_Unused")
extern "C" void __cdecl free(void*) { CHECK(!g_on); }
void __cdecl operator delete(void*) { CHECK(!g_on); }
extern "C" int* __fastcall Function(void* list, int, Node* const* animation);
#pragma comment(linker, "/alternatename:@Function@12=?_M_create_node@?$list@VCDelayedAnimation@CAnimateThing@@V?$allocator@VCDelayedAnimation@CAnimateThing@@@std@@@std@@IAEPAU?$_List_node@VCDelayedAnimation@CAnimateThing@@@2@ABVCDelayedAnimation@CAnimateThing@@@Z")
int main()
{
    for (int count = 0; count <= 4; ++count)
    {
        MakeList(g_source, count, 0x10000); Node before[5]; memcpy(before, g_source, sizeof before); memset(g_block, 0xAB, sizeof g_block);
        Node* animation = g_source; g_new = g_copy = 0; g_on = true; int* node = Function(0, 0, &animation); g_on = false;
        CHECK(animation == g_source && !memcmp(before, g_source, sizeof before));
        CHECK(node == g_block[0] && g_new == 2 + count && g_copy == count && g_size[0] == 12 && g_size[1] == 0x5C);
        CHECK(node[0] == (int)0xABABABAB && node[1] == (int)0xABABABAB && node[2] == (int)g_block[1] && node[3] == (int)0xABABABAB);
        Node* head = (Node*)g_block[1]; Node* at = head;
        for (int i = 0; i < count; ++i) { Node* p = (Node*)g_block[2 + i]; CHECK(g_size[2 + i] == 0x5C && at->next == p && p->prev == at); CHECK(g_from[i] == g_source[1 + i].set && g_to[i] == p->set && !memcmp(p->set, g_source[1 + i].set, 0x54)); at = p; }
        CHECK(at->next == head && head->prev == at);
    }
    printf(g_fails ? "00711e30_TEST FAIL\n" : "00711e30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
