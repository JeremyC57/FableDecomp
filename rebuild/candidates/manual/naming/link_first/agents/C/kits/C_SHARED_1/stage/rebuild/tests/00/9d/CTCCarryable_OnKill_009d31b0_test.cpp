// Behaviour test for 0x009D31B0: std::multimap<CCharString, unsigned long>::clear()
// It links the row's own object. Expected from the code of Fable.exe: with nodes: they are erased from the root, the header is reset and the count is 0; without: nothing is written.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?clear@?$multimap@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXXZ")
extern "C" void __fastcall EraseNodes(void* tree, void*, void* root) { Say("erase", tree); Say("root", root); }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@K@std@@@2@@Z=@EraseNodes@12")
int main()
{
    g_on = true;
    for (int count = 0; count < 3; ++count) {
        memset(g_object, 0, sizeof g_object); char* header = g_object + 0x40; At<void*>(g_object, 0) = header; At<long>(g_object, 4) = count; At<long>(header, 0) = 0x77;
        At<long>(header, 4) = 0x11; At<long>(header, 8) = 0x22; At<long>(header, 0xC) = 0x33; if (count) At<void*>(header, 4) = g_object + 0x80;
        Function(g_object); EXPECT(count ? "erase@0 root@80 " : "");
        CHECK(At<void*>(g_object, 0) == header && !At<long>(g_object, 4)); CHECK(!At<long>(header, 0) || At<long>(header, 0) == 0x77);
        if (count) CHECK(!At<void*>(header, 4) && At<void*>(header, 8) == header && At<void*>(header, 0xC) == header);
        else CHECK(At<long>(header, 4) == 0x11 && At<long>(header, 8) == 0x22 && At<long>(header, 0xC) == 0x33);
    }
    g_on = false;
    printf(g_fails ? "009d31b0_TEST FAIL\n" : "PASS_009d31b0\n");
    return g_fails ? 1 : 0;
}
