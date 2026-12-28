// Behaviour test for 0x004EBCA9, vector<CCardPositionsDef>::operator=, linked with the row's object. The functions that it calls are the test's own and write down their arguments.
// To itself, to a vector with too little room, to one with room for a longer, a shorter, an equal and an empty one.
// The headers with the switches of the row.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCardPositionsDef.h"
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
template<> CCardPositionsDef* __fastcall std::__copy_ptrs<const CCardPositionsDef*,CCardPositionsDef*>(const CCardPositionsDef* first, const CCardPositionsDef* last, CCardPositionsDef* to, const std::__false_type& tag)
{
    Note("copy %s to %s onto %s; ", Place(first), Place(last), Place(to)); if (&tag == 0) Note("no tag; ");
    return (CCardPositionsDef*)((char*)to + ((const char*)last - (const char*)first));
}
template<> template<> CCardPositionsDef* std::vector<CCardPositionsDef>::_M_allocate_and_copy<const CCardPositionsDef*>(unsigned int n, const CCardPositionsDef* first, const CCardPositionsDef* last)
{
    Note("block of %u, %s to %s, by %s; ", n, Place(first), Place(last), Place(((Vector*)this)->first)); return (CCardPositionsDef*)g_c;
}
extern "C" void* __fastcall Assign(Vector* self, int, const Vector* other);
#pragma comment(linker, "/alternatename:@Assign@12=??4?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEAAV01@ABV01@@Z")

static bool Try(int size, int room, int others)                        // a vector of size elements in g_a takes one of others elements in g_b
{
    static Vector v, w; Vector before;
    v.first = g_a; v.last = g_a + size; v.end = g_a + room; w.first = g_b; w.last = g_b + others; w.end = g_b + 8; before = w;
    g_log[0] = 0;
    if (Assign(&v, 0, &w) != &v || memcmp(&w, &before, sizeof w) != 0) return false;
    return others > room ? Is(v, g_c, others, others) : Is(v, g_a, others, room);
}
int main()
{
    Vector v = { g_a, g_a + 2, g_a + 4 };
    CHECK("itself", "", Assign(&v, 0, &v) == &v && Is(v, g_a, 2, 4));
    bool ok = Try(2, 4, 5); CHECK("too little room", "block of 5, b0 to b5, by a0; clear a0 to a2; ", ok);
    ok = Try(2, 5, 5); CHECK("room for all", "copy b0 to b2 onto a0; construct a2 from b2; construct a3 from b3; construct a4 from b4; ", ok);
    ok = Try(4, 5, 2); CHECK("shorter", "copy b0 to b2 onto a0; destroy a2 0; destroy a3 0; ", ok);
    ok = Try(3, 5, 3); CHECK("same length", "copy b0 to b3 onto a0; ", ok);
    ok = Try(2, 5, 0); CHECK("empty", "copy b0 to b0 onto a0; destroy a0 0; destroy a1 0; ", ok);
    printf("004ebca9_TEST PASS\n");
    return 0;
}
