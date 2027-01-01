// Behaviour test for 0x00477428 vector<float>::vector(const vector<float>&): links the row's object. _Vector_base 0x00450E3A is asked for as many floats as the other one holds; __uninitialized_copy 0x0045EFE5 copies them there, and what it returns is the end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@IABV?$allocator@M@1@@Z=@Base@16")
#pragma comment(linker, "/alternatename:@Row@12=??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct List { float *start, *finish, *room; }; static float g_from[16], g_to[16]; static List g_other, g_self; static int g_steps;
extern "C" void* __fastcall Base(List* self, int, unsigned int count, const void* allocator) { WANT(self == &g_self && count == (unsigned int)(g_other.finish - g_other.start) && allocator != 0 && g_steps++ == 0); self->start = self->finish = g_to + 2; self->room = g_to + 2 + count; return self; }
namespace std { struct __true_type { }; template<class I, class F> F __fastcall __uninitialized_copy(I first, I last, F result, const __true_type&)
{ WANT(first == g_other.start && last == g_other.finish && result == g_to + 2 && g_steps++ == 1); while (first != last) *result++ = *first++; return result; }
template float* __fastcall __uninitialized_copy<const float*, float*>(const float*, const float*, float*, const __true_type&); }
extern "C" void* __fastcall Row(List* self, int, const List* other);
int main()
{
    for (int n = 0; n < 10; ++n) for (int spare = 0; spare < 3; ++spare) {
        int i; for (i = 0; i < 16; ++i) { g_from[i] = 100.0f + i; g_to[i] = -1; } g_other.start = g_from + 1; g_other.finish = g_from + 1 + n; g_other.room = g_from + 1 + n + spare; List before = g_other; memset(&g_self, 0xCD, sizeof g_self); g_steps = 0;
        WANT(Row(&g_self, 0, &g_other) == &g_self && g_steps == 2 && g_self.start == g_to + 2 && g_self.finish == g_to + 2 + n && g_self.room == g_to + 2 + n && memcmp(&before, &g_other, sizeof before) == 0); for (i = 0; i < 16; ++i) WANT(g_to[i] == (i >= 2 && i < 2 + n ? 99.0f + i : -1.0f));
    }
    printf(g_bad ? "00477428_TEST FAIL\n" : "00477428_TEST PASS\n");
    return g_bad ? 1 : 0;
}
