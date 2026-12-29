// Behaviour test for 0x00CB94D0: std::__copy_backward over pair<unsigned __int64, CPersistInfo> -- copies the range from its end, returns the start of the copy
// Ranges of 0 to 6, moved up by one and by three places inside the same storage; the padding is left alone.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
// a string of the test is one long, its number; the live ones are counted
static int g_live;
extern "C" void* __fastcall CopyString(long* self, void*, const long* other) { CHECK(*other > 0); *self = *other; ++g_live; return self; }
extern "C" void __fastcall EndString(long* self) { CHECK(*self > 0); *self = -1; --g_live; }
extern "C" const void* __fastcall AssignString(long* self, void*, const long* other) { CHECK(*self > 0 && *other > 0); *self = *other; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
struct Entry { unsigned __int64 Key; unsigned __int64 Uid; long Text; long Pad; };

extern "C" Entry* __fastcall Function(Entry* first, Entry* last, Entry* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy_backward@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@PAU12@H@std@@YIPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z")
int main()
{
    for (int n = 0; n <= 6; ++n) for (int by = 1; by <= 3; by += 2) {
        Entry e[12], want[12]; int i; for (i = 0; i < 12; ++i) { e[i].Key = 0x100000000ui64 * (i + 1) + i; e[i].Uid = 0x200000000ui64 * (i + 1) + i; e[i].Text = 10 + i; e[i].Pad = 90 + i; } memcpy(want, e, sizeof e); for (i = n - 1; i >= 0; --i) { long pad = want[1 + i + by].Pad; want[1 + i + by] = want[1 + i]; want[1 + i + by].Pad = pad; }
        CHECK((FillStack(), Function)(e + 1, e + 1 + n, e + 1 + n + by, 0, 0) == e + 1 + by); CHECK(!memcmp(e, want, sizeof e));
    }
    printf(g_fails ? "00cb94d0_TEST FAIL\n" : "00cb94d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
