// Behaviour test for 0x009E6FA0 std::__linear_insert over the CSymbolMap entries: a by-value entry goes to the front when it is smaller than
// the first one (the range moves up by one), else through __unguarded_linear_insert; every string reference taken is given back.
// The function is declared by the shared header, not defined: the test links the row object, and defines its string callees and
// __unguarded_linear_insert (0x009E66F0) here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include <cstdio>
#include <cstring>
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Entry;
typedef CCompareString<CSymbolMap::CSymbolInfo> Compare;
struct Text { char text[8]; unsigned long length; long owners; };            // the test's own string block
static Text g_text[64]; static int g_texts = 0, g_copies = 0, g_inserts = 0;
static Text*& Block(const CCharString& s) { return *(Text**)&s; }
static void Set(CCharString& s, const char* t) { Text* d = &g_text[g_texts++]; std::strcpy(d->text, t); d->length = (unsigned long)std::strlen(t); d->owners = 1; Block(s) = d; }
CCharString::CCharString(const CCharString& other) { Block(*this) = Block(other); ++Block(other)->owners; ++g_copies; }
CCharString::~CCharString() { --Block(*this)->owners; }
const CCharString& CCharString::operator=(const CCharString& other) { ++Block(other)->owners; --Block(*this)->owners; Block(*this) = Block(other); return *this; }
bool CCharString::FastCompare(const CCharString& other) const
{   // shorter first, then by the bytes
    Text* a = Block(*this); Text* b = Block(other); return a->length != b->length ? a->length < b->length : std::strcmp(a->text, b->text) < 0;
}
namespace std {
template <> void __fastcall __unguarded_linear_insert<Entry*, Entry, Compare>(Entry* last, Entry value, Compare)
{
    ++g_inserts;
    for (Entry* next = last - 1; value.first.FastCompare(next->first); --next) { *last = *next; last = next; }
    *last = value;
}
}
static void Fill(Entry& e, const char* name, long value) { Set(e.first, name); Set(e.second.GroupName, "def"); Set(e.second.EntryName, "value"); e.second.Val = value; }
int main()
{
    static long raw[5 * 4], rawValue[4]; Entry* a = (Entry*)raw; Entry& v = *(Entry*)rawValue; Compare compare; bool ok = sizeof(Entry) == 16;
    Fill(a[0], "b", 2); Fill(a[1], "d", 4); Fill(a[2], "z", 26); Fill(a[3], "q", 17); Fill(a[4], "q", 17);
    Fill(v, "a", 1); std::__linear_insert(a, a + 2, v, compare);
    ok = ok && a[0].second.Val == 1 && a[1].second.Val == 2 && a[2].second.Val == 4 && g_inserts == 0;
    Fill(v, "c", 3); std::__linear_insert(a, a + 3, v, compare);
    ok = ok && a[0].second.Val == 1 && a[1].second.Val == 2 && a[2].second.Val == 3 && a[3].second.Val == 4 && g_inserts == 1;
    Fill(v, "c", 30); std::__linear_insert(a, a + 4, v, compare);               // equal keys: the new one goes behind
    ok = ok && a[2].second.Val == 3 && a[3].second.Val == 30 && a[4].second.Val == 4 && g_inserts == 2;
    ok = ok && std::strcmp(Block(a[3].first)->text, "c") == 0 && std::strcmp(Block(a[3].second.GroupName)->text, "def") == 0 && std::strcmp(Block(a[3].second.EntryName)->text, "value") == 0 && g_copies > 0;
    int held = 0, owners = 0;                                                    // each live string holds exactly one reference
    for (int i = 0; i < g_texts; ++i) owners += (int)g_text[i].owners;
    held = 5 * 3 + 3 * 3 - 0;                                                    // the array, and the three values the test still holds
    ok = ok && owners == held;
    std::printf("009e6fa0_TEST %s\n", ok ? "PASS" : "FAIL"); return ok ? 0 : 1;
}
