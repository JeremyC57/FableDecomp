// Behaviour test for 0x009AA880: std::set<CWideString>, _M_erase of its tree
// It links the row's own object. Expected from the code of Fable.exe: for a node: the right branch first, then the string of the node (+10) and the node, then the left branch in the same way; no root, nothing.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* tree, void* edx, void* root);
#pragma comment(linker, "/alternatename:@Function@12=?_M_erase@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCWideString@@@2@@Z")
extern "C" void __fastcall DestroyString(void* p) { Say("string", p); }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DestroyString@4")
extern "C" void __cdecl free(void* p) { if (!g_on) return; Say("free", p); memset(p, 0xDD, 0x14); }
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    Function(0, 0, 0); EXPECT("");
    // 100: left 140 (right 180), right 1C0 (left 200, right 240)
    static const int links[][3] = { { 0x100, 0x140, 0x1C0 }, { 0x140, 0, 0x180 }, { 0x180, 0, 0 }, { 0x1C0, 0x200, 0x240 }, { 0x200, 0, 0 }, { 0x240, 0, 0 } };
    for (int i = 0; i < 6; ++i) { char* n = g_object + links[i][0]; At<void*>(n, 8) = links[i][1] ? g_object + links[i][1] : 0; At<void*>(n, 0xC) = links[i][2] ? g_object + links[i][2] : 0; }
    Function(g_object, 0, g_object + 0x100);
    EXPECT("string@250 free@240 string@1d0 free@1c0 string@210 free@200 string@110 free@100 string@190 free@180 string@150 free@140 ");
    g_on = false;
    printf(g_fails ? "009aa880_TEST FAIL\n" : "009aa880_TEST PASS\n");
    return g_fails ? 1 : 0;
}
