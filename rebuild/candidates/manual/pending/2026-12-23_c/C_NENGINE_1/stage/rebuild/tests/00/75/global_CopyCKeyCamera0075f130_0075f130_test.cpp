// Behaviour test for 0x0075F130: std::__copy over CKeyCamera
// Every key is assigned in its place, first to last; the end is the answer; a range that runs backwards copies nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Key { long Numbers[14]; };
extern "C" Key* __fastcall Function(Key* first, Key* last, Key* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy@PAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@H@std@@YIPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z")
static int g_copies; extern "C" Key* __fastcall Assign(Key* self, void*, const Key* x) { ++g_copies; *self = *x; return self; }
#pragma comment(linker, "/alternatename:??4CKeyCamera@CTCCameraPointScriptedSpline@@QAEAAV01@ABV01@@Z=@Assign@12")
int main()
{
    for (int n = -1; n < 5; ++n) { Key a[5], b[5]; int i, k; for (i = 0; i < 5; ++i) for (k = 0; k < 14; ++k) { a[i].Numbers[k] = 100 * i + k; b[i].Numbers[k] = -1; } g_copies = 0; Poison(); CHECK(Function(a, a + n, b, 0, 0) == b + (n > 0 ? n : 0)); CHECK(g_copies == (n > 0 ? n : 0)); for (i = 0; i < 5; ++i) for (k = 0; k < 14; ++k) CHECK(b[i].Numbers[k] == (i < n ? 100 * i + k : -1)); }
    printf(g_fails ? "0075f130_TEST FAIL\n" : "0075f130_TEST PASS\n");
    return g_fails ? 1 : 0;
}
