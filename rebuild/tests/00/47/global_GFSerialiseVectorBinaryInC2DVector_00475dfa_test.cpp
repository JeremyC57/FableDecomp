// Behaviour test for 0x00475DFA: GFSerialiseVectorBinaryIn<C2DVector>(stream, vector)
// It links the row's own object. Expected from the code of Fable.exe: the count comes from the stream: from the block in memory when it holds four bytes more, else by ReadWithSrcChunkOverflow; the vector is made that long; each element is read by Read2DVector, in order.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* stream, void* vector);
#pragma comment(linker, "/alternatename:@Function@8=??$GFSerialiseVectorBinaryIn@VC2DVector@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@Z")
struct Vector2 { float X, Y; };
static Vector2 g_elements[16]; static int g_overflows, g_read, g_count, g_inserted, g_erased;
extern "C" Vector2* __fastcall Erase(Vector2** vector, void*, Vector2* first, Vector2* last) { CHECK(last == vector[1] && first < last); g_erased += last - first; vector[1] = first; return first; }
extern "C" void __fastcall Insert(Vector2** vector, void*, Vector2* position, unsigned int n, const Vector2*) { CHECK(position == vector[1]); g_inserted += n; vector[1] += n; }
extern "C" void __fastcall Overflow(void* stream, void*, unsigned char* buffer, long size) { CHECK(stream == g_object && size == 4); ++g_overflows; memcpy(buffer, &g_count, 4); }
extern "C" Vector2* __fastcall Read2(void* stream, void*, Vector2* result) { CHECK(stream == g_object); result->X = 1.5f + g_read; result->Y = -2.0f * g_read; ++g_read; return result; }
#pragma comment(linker, "/alternatename:?erase@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEPAVC2DVector@@PAV3@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXPAVC2DVector@@IABV3@@Z=@Insert@20")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:?Read2DVector@CDataInputStream@@QAE?AVC2DVector@@XZ=@Read2@12")
int main()
{
    g_on = true;
    static const int left[] = { 0, 3, 4, 5, 40 };
    for (int size = 0; size < 5; ++size) for (g_count = 0; g_count < 9; ++g_count) for (int l = 0; l < 5; ++l) {
        long block[2]; block[0] = g_count; block[1] = 0x77; memset(g_object, 0, sizeof g_object); int i; for (i = 0; i < 16; ++i) g_elements[i].X = g_elements[i].Y = 99.0f;
        At<long>(g_object, 4) = 100; At<void*>(g_object, 0xC) = block; At<long>(g_object, 0x14) = left[l]; Vector2* vector[3] = { g_elements, g_elements + size, g_elements + 16 };
        g_overflows = g_read = g_inserted = g_erased = 0; Function(g_object, vector); bool here = left[l] >= 4;
        CHECK(g_overflows == (here ? 0 : 1)); CHECK(At<long>(g_object, 4) == (here ? 104 : 100) && At<char*>(g_object, 0xC) == (char*)block + (here ? 4 : 0) && At<long>(g_object, 0x14) == left[l] - (here ? 4 : 0));
        CHECK(vector[0] == g_elements && vector[1] == g_elements + g_count && vector[2] == g_elements + 16); CHECK(g_read == g_count);
        CHECK(g_inserted == (g_count > size ? g_count - size : 0) && g_erased == (g_count < size ? size - g_count : 0));
        for (i = 0; i < 16; ++i) CHECK(i < g_count ? g_elements[i].X == 1.5f + i && g_elements[i].Y == -2.0f * i : g_elements[i].X == 99.0f && g_elements[i].Y == 99.0f);
    }
    g_on = false;
    printf(g_fails ? "00475dfa_TEST FAIL\n" : "00475dfa_TEST PASS\n");
    return g_fails ? 1 : 0;
}
