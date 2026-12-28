// Behaviour test for 0x004F9D7B, vector<CCardPositionsDef>::erase(first, last), linked with the row's object: the tail is copied onto the gap, the surplus elements at the end
// are destroyed through slot 0 with flag 0, and the vector ends behind the copied tail. __copy_ptrs is the test's own.
// The headers with the switches of the row.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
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

template<> CCardPositionsDef* __fastcall std::__copy_ptrs<CCardPositionsDef*,CCardPositionsDef*>(CCardPositionsDef* first, CCardPositionsDef* last, CCardPositionsDef* to, const std::__false_type& tag)
{
    Note("copy %s to %s onto %s; ", Place(first), Place(last), Place(to)); if (&tag == 0) Note("no tag; ");
    return (CCardPositionsDef*)((char*)to + ((const char*)last - (const char*)first));
}
extern "C" Element* __fastcall Erase(Vector* self, int, Element* first, Element* last);
#pragma comment(linker, "/alternatename:@Erase@16=?erase@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEPAVCCardPositionsDef@@PAV3@0@Z")

int main()
{
    Vector v = { g_a, g_a + 6, g_a + 8 };
    bool ok = Erase(&v, 0, g_a + 1, g_a + 3) == g_a + 1; CHECK("two in the middle", "copy a3 to a6 onto a1; destroy a4 0; destroy a5 0; ", ok && Is(v, g_a, 4, 8));
    g_log[0] = 0; ok = Erase(&v, 0, g_a + 3, g_a + 4) == g_a + 3; CHECK("the last", "copy a4 to a4 onto a3; destroy a3 0; ", ok && Is(v, g_a, 3, 8));
    g_log[0] = 0; ok = Erase(&v, 0, g_a + 1, g_a + 1) == g_a + 1; CHECK("none", "copy a1 to a3 onto a1; ", ok && Is(v, g_a, 3, 8));
    g_log[0] = 0; ok = Erase(&v, 0, g_a, g_a + 3) == g_a; CHECK("all", "copy a3 to a3 onto a0; destroy a0 0; destroy a1 0; destroy a2 0; ", ok && Is(v, g_a, 0, 8));
    printf("004f9d7b_TEST PASS\n");
    return 0;
}
