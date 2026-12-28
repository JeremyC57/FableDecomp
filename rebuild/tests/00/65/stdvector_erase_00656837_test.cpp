// Behaviour test for 0x00656837, vector<pair<C3DVector, CCharString> >::erase(first, last), linked with the row's object: the tail is assigned onto the gap, the strings left behind are destroyed, and the vector ends behind the tail.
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
struct Vector { Item* first; Item* last; Item* end; };
static bool At(const Vector& v, int n) { return v.first == g_a && v.last == g_a + n && v.end == g_a + 8; }
extern "C" Item* __fastcall Erase(Vector* self, int, Item* first, Item* last);
#pragma comment(linker, "/alternatename:@Erase@16=?erase@?$vector@U?$pair@VC3DVector@@VCCharString@@@std@@V?$allocator@U?$pair@VC3DVector@@VCCharString@@@std@@@2@@std@@QAEPAU?$pair@VC3DVector@@VCCharString@@@2@PAU32@0@Z")

int main()
{
    Vector v = { g_a, g_a + 6, g_a + 8 };
    Fill(); Item* r = Erase(&v, 0, g_a + 1, g_a + 3);
    CHECK("two in the middle", "assign a1+12 from a3+12; assign a2+12 from a4+12; assign a3+12 from a5+12; destroy a4+12; destroy a5+12; ", r == g_a + 1 && At(v, 4) && Is(g_a[1], A, 3, 0x2000) && Is(g_a[2], A, 4, 0x2000) && Is(g_a[3], A, 5, 0x2000) && Same(g_a, A, 0, 1) && Same(g_a, A, 6, 3));
    Fill(); r = Erase(&v, 0, g_a + 3, g_a + 4); CHECK("the last", "destroy a3+12; ", r == g_a + 3 && At(v, 3) && Same(g_a, A, 0, 3) && Same(g_a, A, 4, 5));
    Fill(); r = Erase(&v, 0, g_a + 2, g_a + 2); CHECK("none", "assign a2+12 from a2+12; ", r == g_a + 2 && At(v, 3) && Is(g_a[2], A, 2, 0x2000) && Same(g_a, A, 3, 6));
    Fill(); r = Erase(&v, 0, g_a, g_a + 3); CHECK("all", "destroy a0+12; destroy a1+12; destroy a2+12; ", r == g_a && At(v, 0) && Same(g_a, A, 3, 6));
    Fill(); r = Erase(&v, 0, g_a, g_a); CHECK("all of nothing", "", r == g_a && At(v, 0) && Same(g_a, A, 0, 9));
    printf("00656837_TEST PASS\n");
    return 0;
}
