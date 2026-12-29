// Behaviour test for 0x0065D533: CCountedPointer<CVillageTaskPickCrops>::ReleaseData()
// One reference less; at zero the delete function gets the object and the count block is freed; the pointer is empty afterwards, also when it was empty before.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Info { long Count; void (__fastcall* Delete)(void*); void* Data; }; struct Counted { void* Data; Info* Block; }; static Info g_info; static int g_object;
extern "C" void __fastcall Function(Counted* self);
#pragma comment(linker, "/alternatename:@Function@4=?ReleaseData@?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEXXZ")
static void __fastcall Destroy(void* p) { CHECK(p == &g_object && g_info.Count == 0); Log("object"); }
void __cdecl operator delete(void* p) { CHECK(p == &g_info); Log("block"); }
int main()
{
    for (long count = 1; count < 5; ++count) { g_info.Count = count; g_info.Delete = Destroy; g_info.Data = &g_object; Counted c = { &g_object, &g_info }; Poison(); Function(&c); EXPECT(count == 1 ? "object block " : ""); CHECK(g_info.Count == count - 1 && c.Data == 0 && c.Block == 0); }
    Counted e = { (void*)7, 0 }; Poison(); Function(&e); EXPECT(""); CHECK(e.Data == 0 && e.Block == 0);
    printf(g_fails ? "0065d533_TEST FAIL\n" : "PASS_0065d533\n");
    return g_fails ? 1 : 0;
}
