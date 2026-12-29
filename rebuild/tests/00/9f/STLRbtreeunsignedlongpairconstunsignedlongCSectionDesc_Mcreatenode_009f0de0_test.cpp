// Links the row's object: std::_Rb_tree::_M_create_node of the map of code sections: a node of 0x24 bytes, the value behind its links is a copy of the given one (key, two strings, a flag, a number).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
struct Node { long Color; Node *Parent, *Left, *Right; unsigned long Key; long Start, End; unsigned char Loaded, pad[3]; long Size; };   // 0x24 bytes
struct Tree { Node* Header; unsigned long Count; };
extern "C" Node* __fastcall Row(void* self, int, const unsigned long* value);
#pragma comment(linker, "/alternatename:@Row@12=?_M_create_node@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@ABU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@2@@Z")
static double g_room[8], g_heap[16384]; static size_t g_used = 0; static int g_mallocs = 0, g_copies = 0; static bool g_on = false, g_full = false;
extern "C" void* __cdecl malloc(size_t size)                         // the C library asks for memory, too: only while g_on is this the row
{
    if (!g_on) { char* at = (char*)g_heap + g_used; g_used += (size + 15) & ~7u; return at; }
    CHECK(size == sizeof(Node)); ++g_mallocs; std::memset(g_room, 0xCD, sizeof g_room); return g_full ? (char*)0 - 0x10 : (char*)g_room;
}
extern "C" void* __fastcall StringCopy(long* self, int, const long* other) { *self = *other + 1000; ++g_copies; return self; }        // a copied string is told by the 1000
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
int main()
{
    static const long value[5] = { 77, 5, 6, 0x4433227F, 1234 }; Node* n; g_on = true;
    n = Row(0, 0, (const unsigned long*)value); g_on = false;
    CHECK((void*)n == g_room && g_mallocs == 1 && g_copies == 2);
    CHECK(n->Key == 77 && n->Start == 1005 && n->End == 1006 && n->Loaded == 0x7F && n->Size == 1234);
    CHECK(n->Color == (long)0xCDCDCDCD && n->Parent == (Node*)0xCDCDCDCD && n->Left == n->Parent && n->Right == n->Parent && n->pad[0] == 0xCD);
    g_on = g_full = true; n = Row(0, 0, (const unsigned long*)value);       // the place of the value is null: nothing is copied
    g_on = false; CHECK(n == (Node*)((char*)0 - 0x10) && g_mallocs == 2 && g_copies == 2);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009f0de0_TEST PASS\n");
    return 0;
}
