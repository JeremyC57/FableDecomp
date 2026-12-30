// Behaviour test for 0x0048BD00: CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer(CThingPlayerCreature*) -- the base constructor, then the class table, then the item through SetPItem
// The table that is written holds the deleting destructor of this class in slot 0.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* self, void*, void* item);
#pragma comment(linker, "/alternatename:@Function@12=??0?$CIntelligentPointer@VCThingPlayerCreature@@@@QAE@PAVCThingPlayerCreature@@@Z")
static long g_pointer[4], g_item;
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_pointer); g_pointer[0] = 1; g_pointer[1] = 0; Log("base"); return self; }
extern "C" void __fastcall SetItem(void* self, void*, void* item) { CHECK(self == g_pointer && item == &g_item && g_pointer[0] != 1 && g_pointer[1] == 0); g_pointer[1] = (long)item; Log("set"); }
extern "C" void* __fastcall DestroyBase(void* self) { CHECK(self == g_pointer); Log("destroy"); return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DestroyBase@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
int main()
{
    char* const level = Here();
    g_pointer[2] = 0x5A5A5A5A; CHECK((Dirty(), Function(g_pointer, 0, &g_item)) == g_pointer); EXPECT("base set "); CHECK(g_pointer[1] == (long)&g_item && g_pointer[2] == 0x5A5A5A5A && g_pointer[0] != 1);
    typedef void* (__fastcall* Slot)(void*, void*, unsigned int); void** table = (void**)g_pointer[0]; CHECK(((Slot)table[0])(g_pointer, 0, 0) == g_pointer); EXPECT("destroy ");
    CHECK(Here() == level);
    printf(g_fails ? "0048bd00_TEST FAIL\n" : "0048bd00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
