// Behaviour test of 0x004977D0, std::sort of the CWideString sort, run on the row's own object.
// Expected from the code of Fable.exe: the strings from first to last are sorted without regard to case: quicksort down to parts of 16 (twice the base-2 logarithm of the count is the depth), then insertion; over 16 strings the later
// ones without the test for the front. Nothing happens for an empty range.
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
static Item Median(Item a, Item b, Item c)
{
    if (Less(a, b)) return Less(b, c) ? b : Less(a, c) ? c : a;
    return Less(a, c) ? a : Less(b, c) ? c : b;
}
static int Partition(int first, int last, Item pivot)
{
    for (;;) {
        while (Less(At(first), pivot)) ++first;
        do --last; while (Less(pivot, At(last)));
        if (first >= last) { Drop(pivot); return first; }
        Item held = Take(At(first)); Store(first, At(last)); Store(last, held); Drop(held); ++first;
    }
}
static void HeapUp(int first, int hole, int top, Item value)
{
    while (hole > top && Less(At(first + (hole - 1) / 2), value)) { Store(first + hole, At(first + (hole - 1) / 2)); hole = (hole - 1) / 2; }
    Store(first + hole, value); Drop(value);
}
static void HeapDown(int first, int hole, int length, Item value)
{
    int top = hole, child = 2 * hole + 2;
    for (; child < length; child = 2 * hole + 2) { if (Less(At(first + child), At(first + child - 1))) --child; Store(first + hole, At(first + child)); hole = child; }
    if (child == length) { Store(first + hole, At(first + length - 1)); hole = length - 1; }
    HeapUp(first, hole, top, Take(value)); Drop(value);
}
static void MakeHeap(int first, int last) { for (int parent = (last - first) / 2 - 1; parent >= 0; --parent) HeapDown(first, parent, last - first, Take(At(first + parent))); }
static void PopHeap(int first, int last, int result, Item value) { Store(result, At(first)); HeapDown(first, 0, last - first, Take(value)); Drop(value); }
static void SortHeap(int first, int last) { for (; last - first > 1; --last) PopHeap(first, last - 1, last - 1, Take(At(last - 1))); }
static void PartialSort(int first, int middle, int last)
{
    MakeHeap(first, middle);
    for (int i = middle; i < last; ++i) if (Less(At(i), At(first))) PopHeap(first, middle, i, Take(At(i)));
    SortHeap(first, middle);
}
static void SortLoop(int first, int last, int depth)
{
    for (; last - first > 16; --depth) {
        if (!depth) { PartialSort(first, last, last); return; }
        int cut = Partition(first, last, Take(Median(At(first), At(first + (last - first) / 2), At(last - 1))));
        SortLoop(cut, last, depth - 1); last = cut;
    }
}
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
static void InsertionSort(int first, int last) { for (int i = first + 1; i < last; ++i) Insert(first, i, Take(At(i))); }
static void InsertEach(int first, int last) { for (int i = first; i != last; ++i) InsertDown(i, Take(At(i))); }
static void Sort(int first, int last)
{
    int depth = 0; if (first == last) return;
    for (int n = last - first; n > 1; n /= 2) depth += 2;
    SortLoop(first, last, depth);
    if (last - first > 16) { InsertionSort(first, first + 16); InsertEach(first + 16, last); } else InsertionSort(first, last);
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
static bool Sorted(int first, int last) { for (int i = first + 1; i < last; ++i) if (Compare(g_real[i].Value, g_real[i - 1].Value) < 0) return false; return true; }

extern "C" void __fastcall Function(Word* first, Word* last, int compare);
#pragma comment(linker, "/alternatename:@Function@12=??$sort@PAVCWideString@@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIXPAVCWideString@@0VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z")
int main()
{
    for (int run = 0; run < 180; ++run) {
        int count = run % 45, first = 3; Fill(run / 45);
        Sort(first, first + count);
        setjmp(g_before); Function(g_real + first, g_real + first + count, run); setjmp(g_after);
        Check(run, Sorted(first, first + count));
    }
    printf(g_fails ? "004977d0_TEST FAIL\n" : "004977d0_TEST PASS\n"); return g_fails ? 1 : 0;
}
