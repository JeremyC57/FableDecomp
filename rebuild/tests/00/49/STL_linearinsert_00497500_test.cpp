// Behaviour test of 0x00497500, std::__linear_insert of the CWideString sort, run on the row's own object.
// Expected from the code of Fable.exe: a value less than the first string goes to the front and the others go up one place, the last one first; any other value goes down from `last` to its place. Its copy on the stack is destroyed.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
typedef const unsigned short* Text;
struct Word { Text Value; };                      // CWideString: one pointer
struct Event { char What; int To; Text Value; int From; Text Other; };
struct Log { int Count; Event At[20000]; };
static Log g_done, g_wanted;                      // the calls that the row made, and the calls that have to come
static Word g_real[56]; static Text g_want[56];   // the strings before and after the range have to stay
static int g_fails; static jmp_buf g_before, g_after;
static void Add(Log& log, char what, int to, Text value, int from, Text other) { Event e = { what, to, value, from, other }; if (log.Count < 20000) log.At[log.Count] = e; ++log.Count; }
static int Place(const Word* w) { return w >= g_real && w < g_real + 56 ? (int)(w - g_real) : -1; }   // -1: a string on the stack
static int Compare(Text a, Text b) { for (;; ++a, ++b) { int x = *a >= 'A' && *a <= 'Z' ? *a + 32 : *a, y = *b >= 'A' && *b <= 'Z' ? *b + 32 : *b; if (x != y || !x) return x - y; } }
extern "C" Word* __fastcall Copy(Word* self, int, const Word* from) { Add(g_done, 'c', Place(self), from->Value, Place(from), 0); self->Value = from->Value; return self; }
extern "C" void __fastcall Destroy(Word* self) { Add(g_done, 'd', Place(self), self->Value, 0, 0); self->Value = 0; }
extern "C" Word* __fastcall Assign(Word* self, int, const Word* from) { Add(g_done, 'a', Place(self), from->Value, Place(from), 0); self->Value = from->Value; return self; }
extern "C" Text __fastcall Characters(const Word* self) { Add(g_done, 't', Place(self), self->Value, 0, 0); return self->Value; }
extern "C" int __cdecl _wcsicmp(Text a, Text b) { Add(g_done, 'w', 0, a, 0, b); return Compare(a, b); }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?GetAsCharArray@CWideString@@QBEPBGXZ=@Characters@4")

// The model. An Item is a string and its place.
struct Item { int At; Text Value; };
static Item At(int place) { Item i = { place, g_want[place] }; return i; }
static bool Less(Item a, Item b) { Add(g_wanted, 't', b.At, b.Value, 0, 0); Add(g_wanted, 't', a.At, a.Value, 0, 0); Add(g_wanted, 'w', 0, a.Value, 0, b.Value); return Compare(a.Value, b.Value) < 0; }
static Item Take(Item from) { Item i = { -1, from.Value }; Add(g_wanted, 'c', -1, from.Value, from.At, 0); return i; }
static void Store(int to, Item from) { Add(g_wanted, 'a', to, from.Value, from.At, 0); g_want[to] = from.Value; }
static void Drop(Item i) { Add(g_wanted, 'd', i.At, i.Value, 0, 0); }
static void InsertDown(int place, Item value)
{
    for (; Less(value, At(place - 1)); --place) Store(place, At(place - 1));
    Store(place, value); Drop(value);
}
static void CopyBackward(int first, int last, int result) { while (last > first) Store(--result, At(--last)); }
static void Insert(int first, int last, Item value)
{
    if (Less(value, At(first))) { CopyBackward(first, last, last + 1); Store(first, value); }
    else InsertDown(last, Take(value));
    Drop(value);
}

static unsigned long g_seed = 1;
static int Number(int below) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) % below); }
static const unsigned short g_texts[14][4] = { L"", L"a", L"A", L"aB", L"Ab", L"b", L"B", L"ba", L"C", L"c", L"Z", L"_", L"z1", L"Z0" };
static void Fill(int kind) { for (int i = 0; i < 56; ++i) g_real[i].Value = g_want[i] = g_texts[kind == 0 ? Number(14) : kind == 1 ? i / 4 : kind == 2 ? 13 - i / 4 : Number(3)]; g_done.Count = g_wanted.Count = 0; }
static void Check(int run, bool result)   // the calls in their order, every string, the result and the registers
{
    bool same = result && g_done.Count == g_wanted.Count && g_done.Count <= 20000; int i;
    for (i = 0; same && i < g_done.Count; ++i) { const Event& a = g_done.At[i]; const Event& b = g_wanted.At[i]; same = a.What == b.What && a.To == b.To && a.Value == b.Value && a.From == b.From && a.Other == b.Other; }
    for (int k = 0; k < 56; ++k) same = same && g_real[k].Value == g_want[k];
    if (!same || memcmp(g_before, g_after, 20)) { ++g_fails; printf("run %d: differs (%d calls, %d expected, first difference at %d)\n", run, g_done.Count, g_wanted.Count, i); }
}

extern "C" void __fastcall Function(Word* first, Word* last, Text value, int compare);
#pragma comment(linker, "/alternatename:@Function@16=??$__linear_insert@PAVCWideString@@V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIXPAVCWideString@@0V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z")
int main()
{
    for (int run = 0; run < 200; ++run) {
        int first = 4, last = first + 1 + run % 20; Fill(run % 4); Text value = g_texts[Number(14)];
        Item item = { -1, value }; Insert(first, last, item);
        setjmp(g_before); Function(g_real + first, g_real + last, value, run); setjmp(g_after);
        Check(run, true);
    }
    printf(g_fails ? "00497500_TEST FAIL\n" : "00497500_TEST PASS\n"); return g_fails ? 1 : 0;
}
