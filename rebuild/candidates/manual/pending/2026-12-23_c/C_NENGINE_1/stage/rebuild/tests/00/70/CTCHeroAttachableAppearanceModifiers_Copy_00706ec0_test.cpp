// Behaviour test for 0x00706EC0: CTCHeroAttachableAppearanceModifiers::Copy
// The lists of the other component are assigned, the change is flagged, the frame stamped.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static char g_self[0x50], g_other[0x50]; static int g_world, g_copies;
extern "C" void __fastcall Function(void* self, void*, void* other);
#pragma comment(linker, "/alternatename:@Function@12=?Copy@CTCHeroAttachableAppearanceModifiers@@UAEXABVCTCBase@@@Z")
extern "C" void* __fastcall Assign(void* self, void*, void* x) { ++g_copies; CHECK(self == g_self + 0x30 && x == g_other + 0x30); return self; }
extern "C" void* __fastcall World(void* self) { CHECK(self == g_self); return &g_world; }
extern "C" long __cdecl Frame() { return 0x123456; }
#pragma comment(linker, "/alternatename:??4?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=_Frame")
int main()
{
    g_self[0x14] = 0x40; Poison(); Function(g_self, 0, g_other); CHECK(g_copies == 1 && g_self[0x14] == 0x41 && At<long>(g_self, 0x10) == 0x123456); CHECK(g_other[0x14] == 0 && At<long>(g_other, 0x10) == 0);
    printf(g_fails ? "00706ec0_TEST FAIL\n" : "00706ec0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
