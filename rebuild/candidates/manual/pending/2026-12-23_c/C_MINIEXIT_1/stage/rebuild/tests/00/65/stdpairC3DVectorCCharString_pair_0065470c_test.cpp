// Behaviour test for 0x0065470C, pair<C3DVector, CCharString>::pair(const C3DVector&, const CCharString&), linked with the row's object: the three words of the vector are copied as they are, then the string is copy-constructed; the pair itself comes back.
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
extern "C" Item* __fastcall Construct(Item* self, int, const unsigned* first, const unsigned* second);
#pragma comment(linker, "/alternatename:@Construct@16=??0?$pair@VC3DVector@@VCCharString@@@std@@QAE@ABVC3DVector@@ABVCCharString@@@Z")

int main()
{
    Fill(); Item* r = Construct(&g_a[2], 0, g_b[5].pos, &g_b[1].name);
    CHECK("vector of b5, string of b1", "copy a2+12 from b1+12; ", r == &g_a[2] && memcmp(g_a[2].pos, g_b[5].pos, 12) == 0 && g_a[2].name == g_b[1].name + 0x1000);
    CHECK("the rest", "copy a2+12 from b1+12; ", Same(g_a, A, 0, 2) && Same(g_a, A, 3, 6) && Same(g_b, B, 0, 9));
    printf("0065470c_TEST PASS\n");
    return 0;
}
