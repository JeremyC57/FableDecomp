// Behaviour test for 0x00E54C50 CConversation::operator=(const CConversation&), linked with the row object.
// The row is called through its linker name on raw storage; what it calls is a function of the test.
#include <stdio.h>

struct CEvent { char What; const void* Self; const void* Other; };
static CEvent g_events[8];
static int g_count = 0;
static void Log(char what, const void* self, const void* other) { CEvent e = { what, self, other }; if (g_count < 8) g_events[g_count] = e; ++g_count; }
extern "C" void* __fastcall AssignBase(void* self, void*, const void* other) { Log('B', self, other); return self; }        // CDefClassBase::operator= 0x00431F10
extern "C" void* __fastcall AssignStrings(void* self, void*, const void* other) { Log('S', self, other); return self; }     // std::vector<CCharString>::operator= 0x00432EE9
extern "C" long __fastcall Row(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:@Row@12=??4CConversation@@QAEAAV0@ABV0@@Z")
#pragma comment(linker, "/alternatename:??4?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEAAV01@ABV01@@Z=@AssignStrings@12")
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@AssignBase@12")

#define CHECK(x) if (!(x)) { printf("00e54c50_TEST FAIL: %s\n", #x); return 1; }

int main()
{
    static long to[24], from[24];
    int i;
    for (i = 0; i < 24; ++i) { to[i] = 0x11110000 + i; from[i] = 0x22220000 + i; }
    CHECK(Row(to, 0, from) == (long)to);
    CHECK(g_count == 5 && g_events[0].What == 'B' && g_events[0].Self == to && g_events[0].Other == from);
    static const int at[4] = { 0x2c / 4, 0x38 / 4, 0x44 / 4, 0x50 / 4 };      // Speaker, Dialogue, Animation, AnimLoop
    for (i = 0; i < 4; ++i) CHECK(g_events[1 + i].What == 'S' && g_events[1 + i].Self == to + at[i] && g_events[1 + i].Other == from + at[i]);
    for (i = 0; i < 24; ++i) CHECK(to[i] == (i == 0x28 / 4 ? 0x22220000 : 0x11110000) + i && from[i] == 0x22220000 + i);   // Lines only; no class table is written
    printf("00e54c50_TEST PASS\n");
    return 0;
}
