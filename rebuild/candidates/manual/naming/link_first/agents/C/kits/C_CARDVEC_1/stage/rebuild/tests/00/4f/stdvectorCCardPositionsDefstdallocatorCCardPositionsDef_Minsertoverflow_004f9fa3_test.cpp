// Behaviour test for 0x004F9FA3, vector<CCardPositionsDef>::_M_insert_overflow, linked with the row's object: a new block of the size plus the larger of the size and the
// number of new elements; the elements before the place, the new ones and the elements behind it are built in it, then the old ones go.
// The headers with the switches of the row.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCardPositionsDef.h"
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}
struct Element {                                                       // stands in the storage in place of a definition: the same size, a class table of its own
    virtual void* Destroy(unsigned flags);
    unsigned char body[72 - 4];
};
static Element g_a[9], g_b[9], g_c[17];                                // the vector's storage, the other vector's storage, a new block; one element more than used, so that no end is another's begin
static const char* Place(const void* p)                                // a0 is the first element of g_a, b2 the third of g_b, ? is no element
{
    static char text[8][16]; static int turn = 0; char* t = text[turn++ & 7];
    const char* q = (const char*)p; const char* s[3] = { (const char*)g_a, (const char*)g_b, (const char*)g_c }; int n[3] = { 8, 8, 16 };
    if (p == 0) return "0";
    for (int i = 0; i < 3; ++i) if (q >= s[i] && q <= s[i] + n[i] * 72 && (q - s[i]) % 72 == 0) { sprintf(t, "%c%d", 'a' + i, (int)((q - s[i]) / 72)); return t; }
    return "?";
}
void* Element::Destroy(unsigned flags) { Note("destroy %s %u; ", Place(this), flags); return this; }
struct Vector { Element* first; Element* last; Element* end; };
static bool Is(const Vector& v, const Element* first, int n, int room) { return v.first == first && v.last == first + n && v.end == first + room; }
static int Wrong(const char* where, const char* want) { printf("FAIL %s: got '%s', wanted '%s'\n", where, g_log, want); return 1; }
#define CHECK(where, want, state) if (strcmp(g_log, want) != 0 || !(state)) return Wrong(where, want)

template<> void __fastcall std::_Construct<CCardPositionsDef,CCardPositionsDef>(CCardPositionsDef* to, const CCardPositionsDef& from) { Note("construct %s from %s; ", Place(to), Place(&from)); }
extern "C" void __fastcall Clear(Vector* v) { Note("clear %s to %s; ", Place(v->first), Place(v->last)); }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEXXZ=@Clear@4")
static int g_watch = 0;
static unsigned long g_pool[0x4000];
static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { Note("malloc %u; ", (unsigned)size); return g_c; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void*) { if (g_watch) Note("free; "); }
extern "C" void __fastcall Overflow(Vector* self, int, Element* place, const Element* value, const void* tag, unsigned n, bool at_end);
#pragma comment(linker, "/alternatename:@Overflow@28=?_M_insert_overflow@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEXPAVCCardPositionsDef@@ABV3@ABU__false_type@2@I_N@Z")

static Vector v;
static void Try(int size, int place, unsigned n, bool at_end)
{
    v.first = g_a; v.last = g_a + size; v.end = g_a + 7; g_log[0] = 0; char tag = 0;     // the end of the storage plays no part
    g_watch = 1; Overflow(&v, 0, g_a + place, g_b, &tag, n, at_end); g_watch = 0;
}
int main()
{
    Try(3, 1, 1, false); CHECK("one in the middle", "malloc 432; construct c0 from a0; construct c1 from b0; construct c2 from a1; construct c3 from a2; clear a0 to a3; ", Is(v, g_c, 4, 6));
    Try(3, 3, 1, true); CHECK("one at the end", "malloc 432; construct c0 from a0; construct c1 from a1; construct c2 from a2; construct c3 from b0; clear a0 to a3; ", Is(v, g_c, 4, 6));
    Try(2, 1, 3, false); CHECK("three in the middle", "malloc 360; construct c0 from a0; construct c1 from b0; construct c2 from b0; construct c3 from b0; construct c4 from a1; clear a0 to a2; ", Is(v, g_c, 5, 5));
    Try(1, 1, 0, true); CHECK("none", "malloc 144; construct c0 from a0; clear a0 to a1; ", Is(v, g_c, 1, 2));
    Try(0, 0, 2, true); CHECK("two into an empty vector", "malloc 144; construct c0 from b0; construct c1 from b0; clear a0 to a0; ", Is(v, g_c, 2, 2));
    Try(0, 0, 0, true); CHECK("nothing at all", "clear a0 to a0; ", Is(v, 0, 0, 0));
    printf("004f9fa3_TEST PASS\n");
    return 0;
}
