// Behaviour test for 0x00655828, std::__copy for pair<C3DVector, CCharString>, linked with the row's object: the items are assigned from the first to the last, and the end of the copy comes back.
// The string class is the shared one; its members are the test's own and write down each call.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static char g_log[1024];                                               // every call as text, compared with what is wanted
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}
struct Item { unsigned pos[3]; unsigned name; };                       // the pair as words: C3DVector X Y Z, the string's data pointer
static Item g_a[9], g_b[9];                                            // one item more than used, so that no end is another's begin
static const char* Place(const void* p)                                // a0+12 is the string of the first item of g_a, ? is no place in the two arrays
{
    static char text[8][24]; static int turn = 0; char* t = text[turn++ & 7];
    const char* q = (const char*)p; const char* s[2] = { (const char*)g_a, (const char*)g_b };
    for (int i = 0; i < 2; ++i) if (q >= s[i] && q < s[i] + sizeof g_a) { int d = (int)(q - s[i]); sprintf(t, d % 16 ? "%c%d+%d" : "%c%d", 'a' + i, d / 16, d % 16); return t; }
    return "?";
}
CCharString::CCharString(const CCharString& other) { Note("copy %s from %s; ", Place(this), Place(&other)); *(unsigned*)this = *(const unsigned*)&other + 0x1000; }
CCharString::~CCharString() { Note("destroy %s; ", Place(this)); *(unsigned*)this = 0xDDDDDDDD; }
const CCharString& CCharString::operator=(const CCharString& other) { Note("assign %s from %s; ", Place(this), Place(&other)); *(unsigned*)this = *(const unsigned*)&other + 0x2000; return *this; }
static void Fill()                                                     // words that no other place has; the first is a signalling NaN, which a copy through the FPU would change
{
    for (int i = 0; i < 9; ++i) for (int k = 0; k < 4; ++k) { ((unsigned*)&g_a[i])[k] = 0x7F800001 + 0x10 * i + k; ((unsigned*)&g_b[i])[k] = 0x7F900001 + 0x10 * i + k; }
    g_log[0] = 0;
}
static bool Same(const Item* items, unsigned base, int at, int n)      // the items from at on still have their words
{
    for (int i = at; i < at + n; ++i) for (int k = 0; k < 4; ++k) if (((const unsigned*)&items[i])[k] != base + 0x10 * i + k) return false;
    return true;
}
static bool Is(const Item& item, unsigned base, int from, unsigned step)   // item has the words of base's item "from", its string word raised by step
{
    for (int k = 0; k < 4; ++k) if (((const unsigned*)&item)[k] != base + 0x10 * from + k + (k == 3 ? step : 0)) return false;
    return true;
}
enum { A = 0x7F800001, B = 0x7F900001 };
#define CHECK(where, want, state) if (strcmp(g_log, want) != 0 || !(state)) { printf("FAIL %s: got '%s', wanted '%s'\n", where, g_log, want); return 1; }
extern "C" Item* __fastcall Copy(const Item* first, const Item* last, Item* to, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Copy@20=??$__copy@PAU?$pair@VC3DVector@@VCCharString@@@std@@PAU12@H@std@@YIPAU?$pair@VC3DVector@@VCCharString@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z")

int main()
{
    char tag = 0;
    Fill(); Item* r = Copy(g_b + 2, g_b + 5, g_a + 1, &tag, 0);
    CHECK("three", "assign a1+12 from b2+12; assign a2+12 from b3+12; assign a3+12 from b4+12; ", r == g_a + 4 && Is(g_a[1], B, 2, 0x2000) && Is(g_a[2], B, 3, 0x2000) && Is(g_a[3], B, 4, 0x2000) && Same(g_a, A, 0, 1) && Same(g_a, A, 4, 5) && Same(g_b, B, 0, 9));
    Fill(); r = Copy(g_a + 2, g_a + 4, g_a + 1, &tag, 0);              // one down inside one array: the first item goes first
    CHECK("down by one", "assign a1+12 from a2+12; assign a2+12 from a3+12; ", r == g_a + 3 && Is(g_a[1], A, 2, 0x2000) && Is(g_a[2], A, 3, 0x2000) && Same(g_a, A, 3, 6));
    Fill(); r = Copy(g_b + 2, g_b + 2, g_a + 1, &tag, 0); CHECK("none", "", r == g_a + 1 && Same(g_a, A, 0, 9));
    Fill(); r = Copy(g_b + 3, g_b + 2, g_a + 1, &tag, 0); CHECK("last before first", "", r == g_a + 1 && Same(g_a, A, 0, 9));
    printf("00655828_TEST PASS\n");
    return 0;
}
