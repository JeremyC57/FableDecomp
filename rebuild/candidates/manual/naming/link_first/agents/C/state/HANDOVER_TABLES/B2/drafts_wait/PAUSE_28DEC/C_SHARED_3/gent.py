"""gent.py: tests of 005b157d 007119c0 00711e30 004e82c7 on the rows' own objects"""
import re
lf=lambda a:re.search(r'^// Leaf: (\S+)',open(f's3/src/{a}.cpp').read(),re.M)[1]
C='#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\\n", __LINE__, #c); } } while (0)\n'
E=lambda a,p:f'    printf(g_fails ? "{a}_TEST FAIL\\n" : "{p}\\n");\n    return g_fails ? 1 : 0;\n}}\n'
open('s3/tests/005b157d.cpp','w').write('''// Behaviour test for 0x005B157D: deleting destructor of pair<CComponent* const, pair<CWideString, long> >
// It links the row's own object. Expected from the code of Fable.exe: the text at +4 is destroyed, then the object is deleted if bit 0 of the flags is set; the object comes back.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256]; static int g_object[8];
'''+C+'''class CWideString { public: ~CWideString(); int Data; };
CWideString::~CWideString() { CHECK((int*)this == g_object + 1 + 1); strcat(g_log, "text "); }
static bool g_on;
void __cdecl operator delete(void* p) { if (!g_on) return; CHECK(p == g_object + 1); strcat(g_log, "delete "); }
extern "C" void __cdecl free(void*) { CHECK(!g_on); }                               // _M_erase of the same object uses it, this function does not
extern "C" void* __fastcall Function(void* object, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12='''+lf('005b157d')+'''")
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xFFFFFFFE, 0x101 };
    for (int f = 0; f < 6; ++f)
    {
        for (int i = 0; i < 8; ++i) g_object[i] = 0x1000 + i; g_log[0] = 0; g_on = true;
        void* back = Function(g_object + 1, 0, flags[f]); g_on = false;
        CHECK(back == g_object + 1); CHECK(!strcmp(g_log, flags[f] & 1 ? "text delete " : "text "));
        for (int i = 0; i < 8; ++i) CHECK(g_object[i] == 0x1000 + i);
    }
'''+E('005b157d','PASS_005b157d'))
U='''extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCompleteAnimation@CAnimateThing@@QAE@XZ=_Unused")
extern "C" void __cdecl free(void*) { CHECK(!g_on); }
void __cdecl operator delete(void*) { CHECK(!g_on); }
'''
N='''static bool g_on; static int g_new, g_copy; static unsigned int g_size[16];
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
'''
open('s3/tests/007119c0.cpp','w').write('''// Behaviour test for 0x007119C0: list<CAnimSet>::_M_insert_dispatch(position, first, last, tag)
// It links the row's own object. Expected from the code of Fable.exe: for each set of [first, last), in this order, a node of 5Ch bytes with a copy of the set, linked in before the position; an empty range does nothing.
#include <stdio.h>
#include <string.h>
static int g_fails;
'''+C+N+U+'''extern "C" void __fastcall Function(void* list, int, Node* position, Node* first, Node* last, const void* tag);
#pragma comment(linker, "/alternatename:@Function@24='''+lf('007119c0')+'''")
int main()
{
    for (int have = 0; have <= 3; ++have) for (int place = 0; place <= have; ++place) for (int first = 1; first <= 5; ++first) for (int last = first; last <= 5; ++last)
    {
        MakeList(g_source, 4, 0x10000); MakeList(g_target, have, 0x20000); Node before[5]; memcpy(before, g_source, sizeof before);
        Node* position = &g_target[place]; Node* head = g_target; g_new = g_copy = 0; int count = last - first;
        g_on = true; Function(&head, 0, position, &g_source[first % 5], &g_source[last % 5], &g_fails); g_on = false;
        CHECK(head == g_target); CHECK(g_new == count && g_copy == count); CHECK(!memcmp(before, g_source, sizeof before));
        // walk the target: the elements before the position, the copies, the position and what follows
        Node* expect[16]; int n = 0; int stop = place ? place : have + 1;
        for (int i = 1; i < stop; ++i) expect[n++] = &g_target[i];
        for (int i = 0; i < count; ++i) { expect[n++] = (Node*)g_block[i]; CHECK(g_size[i] == 0x5C); CHECK(g_from[i] == g_source[first + i].set && g_to[i] == ((Node*)g_block[i])->set); CHECK(!memcmp(((Node*)g_block[i])->set, g_source[first + i].set, 0x54)); }
        for (int i = stop; i <= have; ++i) expect[n++] = &g_target[i];
        Node* at = g_target; for (int i = 0; i < n; ++i) { CHECK(at->next == expect[i] && expect[i]->prev == at); at = expect[i]; } CHECK(at->next == g_target && g_target[0].prev == at);
    }
'''+E('007119c0','007119c0_TEST PASS'))
open('s3/tests/00711e30.cpp','w').write('''// Behaviour test for 0x00711E30: list<CDelayedAnimation>::_M_create_node(const CDelayedAnimation&)
// It links the row's own object, with the _M_insert_dispatch in it. Expected from the code of Fable.exe: a node of 12 bytes, whose word at +8 is a new list of CAnimSet: a header node of 5Ch bytes and a copy of each set, in order. The links of the new node are not set.
#include <stdio.h>
#include <string.h>
static int g_fails;
'''+C+N+U+'''extern "C" int* __fastcall Function(void* list, int, Node* const* animation);
#pragma comment(linker, "/alternatename:@Function@12='''+lf('00711e30')+'''")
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
'''+E('00711e30','00711e30_TEST PASS'))
src=open('s3/src/004e82c7.cpp').read(); src=src[src.index('void CVillageDef::Transfer'):]
O=dict(Tasks=0x28,PatrolTrackName=0x34,DefaultStanceToHero=0x38,SecondsSecuritySweepLasts=0x3c,WarehouseCrateDef=0x40,StoryStartTimes=0x44,StoryDuration=0x50,SchoolStartTimes=0x54,SchoolDuration=0x60,WorkStartTimes=0x64,WorkDuration=0x70,CookStartTimes=0x74,CookDuration=0x80,EatStartTimes=0x84,EatDuration=0x90,TavernStartTimes=0x94,TavernDuration=0xa0,GamingStartTimes=0xa4,GamingDuration=0xb0)
print(re.findall(r'context\.(\w+)\((\w+)\)',src)[:3])
