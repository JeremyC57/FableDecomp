// Behaviour test for 0x004EBEDB, vector<CCardPositionsDef>::_M_allocate_and_copy, linked with the row's object: a block for n elements, then a copy of each element of the range in it.
// The headers with the switches of the row.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // allocator::allocate expanded in place, as in Fable.exe
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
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
static int g_watch = 0;
static unsigned long g_pool[0x4000];
static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { Note("malloc %u; ", (unsigned)size); return g_c; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" Element* __fastcall Copy(Vector* self, int, unsigned n, const Element* first, const Element* last);
#pragma comment(linker, "/alternatename:@Copy@20=??$_M_allocate_and_copy@PBVCCardPositionsDef@@@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEPAVCCardPositionsDef@@IPBV2@0@Z")

static Vector v = { g_a, g_a + 2, g_a + 4 };
static Element* Try(unsigned n, int first, int last) { g_log[0] = 0; g_watch = 1; Element* r = Copy(&v, 0, n, g_b + first, g_b + last); g_watch = 0; return r; }
int main()
{
    Element* r = Try(3, 1, 4); CHECK("three", "malloc 216; construct c0 from b1; construct c1 from b2; construct c2 from b3; ", r == g_c && Is(v, g_a, 2, 4));
    r = Try(5, 0, 1); CHECK("one in room for five", "malloc 360; construct c0 from b0; ", r == g_c && Is(v, g_a, 2, 4));
    r = Try(2, 3, 3); CHECK("an empty range", "malloc 144; ", r == g_c && Is(v, g_a, 2, 4));
    r = Try(0, 3, 3); CHECK("nothing", "", r == 0 && Is(v, g_a, 2, 4));
    printf("004ebedb_TEST PASS\n");
    return 0;
}
