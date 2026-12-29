// Behaviour test for 0x0067C980 CBlurredAttitudesDef::Copy(const CDefClassBase*), linked with the row object.
// The row is called through its linker name on raw storage; what it calls is a function of the test.
#include <stdio.h>
#include <string.h>

struct CEvent { char What; const void* Self; const void* Other; };
static CEvent g_events[8];
static int g_count = 0;
static void Log(char what, const void* self, const void* other) { CEvent e = { what, self, other }; if (g_count < 8) g_events[g_count] = e; ++g_count; }
extern "C" void* __fastcall AssignBase(void* self, void*, const void* other) { Log('B', self, other); return self; }           // CDefClassBase::operator= 0x00431F10
extern "C" void* __fastcall AssignMap(void* self, void*, const void* other) { Log('M', self, other); return self; }            // the pair vector's operator= 0x00431F90
extern "C" void* __fastcall AssignAttitudes(void* self, void*, const void* other) { Log('A', self, other); return self; }      // std::vector<EOpinionAttitudeType>::operator= 0x00471E44
extern "C" void __fastcall Row(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:@Row@12=?Copy@CBlurredAttitudesDef@@UAEXPBVCDefClassBase@@@Z")
#pragma comment(linker, "/alternatename:??4?$vector@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$allocator@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=@AssignMap@12")
#pragma comment(linker, "/alternatename:??4?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAEAAV01@ABV01@@Z=@AssignAttitudes@12")
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@AssignBase@12")

#define CHECK(x) if (!(x)) { printf("0067c980_TEST FAIL: %s\n", #x); return 1; }

int main()
{
    static unsigned char to[0x48], from[0x48];
    int i;
    for (i = 0; i < 0x48; ++i) { to[i] = (unsigned char)(0x80 + i); from[i] = (unsigned char)(1 + i); }
    Row(to, 0, from);
    CHECK(g_count == 3);
    CHECK(g_events[0].What == 'B' && g_events[0].Self == to && g_events[0].Other == from);
    CHECK(g_events[1].What == 'M' && g_events[1].Self == to + 0x29 && g_events[1].Other == from + 0x29);
    CHECK(g_events[2].What == 'A' && g_events[2].Self == to + 0x3c && g_events[2].Other == from + 0x3c);
    for (i = 0; i < 0x48; ++i) {                                              // InstantiationName and the Dirty byte of the map; the rest belongs to the three calls or is not copied
        bool own = (i >= 0x25 && i < 0x29) || i == 0x36;
        CHECK(to[i] == (unsigned char)(own ? 1 + i : 0x80 + i) && from[i] == (unsigned char)(1 + i));
    }
    printf("0067c980_TEST PASS\n");
    return 0;
}
