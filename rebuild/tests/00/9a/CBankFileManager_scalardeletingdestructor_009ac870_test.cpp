// Behaviour test for 0x009AC870: the deleting destructor of CBankFileManager
// It links the row's own object. Expected from the code of Fable.exe: Close; then CreatedRetailBanks (+28), BasePath (+24), BankAliasMap (+18), RetailBanks (+10, empty here) and Banks (+4) are destroyed, then the base class; each container frees its header. The object itself is given back only when bit 0 of the flags is set; it is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* object, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCBankFileManager@@UAEPAXI@Z")
extern "C" void __fastcall EraseCreated(void* tree, void*, void* root) { Say("created", tree); Say("root", root); }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCWideString@@@2@@Z=@EraseCreated@12")
extern "C" void __fastcall EraseAlias(void* tree, void*, void* root) { Say("alias", tree); Say("root", root); }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V1@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V1@@std@@@2@@Z=@EraseAlias@12")
extern "C" void __fastcall EraseBanks(void* tree, void*, void* root) { Say("banks", tree); Say("root", root); }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@@2@@Z=@EraseBanks@12")
extern "C" void __fastcall DestroyWide(void* p) { Say("wide", p); }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DestroyWide@4")
extern "C" void __fastcall Close(void* p) { Say("close", p); }
#pragma comment(linker, "/alternatename:?Close@CBankFileManager@@QAEXXZ=@Close@4")
extern "C" void __fastcall DestroyBase(void* p) { Say("base", p); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@DestroyBase@4")
static char g_freed[0x400];                                                                // a freed block as it was at that moment, at its place in the object
extern "C" void __cdecl free(void* p) { if (!g_on) return; Say("free", p); memcpy(g_freed + ((char*)p - g_object), p, 0x10); memset(p, 0xDD, 0x10); }
static unsigned int g_flags;
void __cdecl operator delete(void* p) { CHECK(g_flags & 1); Say("delete", p); }
int main()
{
    g_on = true;
    static const int trees[] = { 0x28, 0x18, 4 };
    for (g_flags = 0; g_flags < 4; ++g_flags) for (int full = 0; full < 8; ++full) {
        memset(g_object, 0, sizeof g_object); int i; for (i = 0; i < 3; ++i) { char* h = g_object + 0x100 + i * 0x40; At<void*>(g_object, trees[i]) = h; if ((full >> i) & 1) { At<long>(g_object, trees[i] + 4) = 5; At<void*>(h, 4) = g_object + 0x300 + i; } }
        { char* h = g_object + 0x200; At<void*>(g_object, 0x10) = At<void*>(h, 0) = At<void*>(h, 4) = h; } CHECK(Function(g_object, 0, g_flags) == g_object); char want[512]; strcpy(want, "close@0 "); if (full & 1) strcat(want, "created@28 root@300 "); strcat(want, "free@100 wide@24 ");
        if (full & 2) strcat(want, "alias@18 root@301 "); strcat(want, "free@140 free@200 "); if (full & 4) strcat(want, "banks@4 root@302 "); strcat(want, "free@180 base@0 "); if (g_flags & 1) strcat(want, "delete@0 "); EXPECT(want);
        for (i = 0; i < 3; ++i) if ((full >> i) & 1) { char* h = g_object + 0x100 + i * 0x40; char* was = g_freed + 0x100 + i * 0x40; CHECK(!At<long>(g_object, trees[i] + 4) && !At<void*>(was, 4) && At<void*>(was, 8) == h && At<void*>(was, 0xC) == h); }
    }
    g_on = false;
    printf(g_fails ? "009ac870_TEST FAIL\n" : "PASS_009ac870\n");
    return g_fails ? 1 : 0;
}
