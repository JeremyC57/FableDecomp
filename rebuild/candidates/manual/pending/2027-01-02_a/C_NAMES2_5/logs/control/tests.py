"""tests.py : the behaviour tests of C_NAMES2_5, each run on the row's own object. The string functions are stubs that write down every call; a model of its own writes down what has to come."""
from src import LEAF,N
ALT='#pragma comment(linker, "/alternatename:%s=%s")\n'
BASE='''#include <cstdio>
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
'''+ALT%('??0CWideString@@QAE@ABV0@@Z','@Copy@12')+ALT%('??1CWideString@@QAE@XZ','@Destroy@4')+ALT%('??4CWideString@@QAEABV0@ABV0@@Z','@Assign@12')+ALT%('?GetAsCharArray@CWideString@@QBEPBGXZ','@Characters@4')+'''
// The model. An Item is a string and its place.
struct Item { int At; Text Value; };
static Item At(int place) { Item i = { place, g_want[place] }; return i; }
static bool Less(Item a, Item b) { Add(g_wanted, 't', b.At, b.Value, 0, 0); Add(g_wanted, 't', a.At, a.Value, 0, 0); Add(g_wanted, 'w', 0, a.Value, 0, b.Value); return Compare(a.Value, b.Value) < 0; }
static Item Take(Item from) { Item i = { -1, from.Value }; Add(g_wanted, 'c', -1, from.Value, from.At, 0); return i; }
static void Store(int to, Item from) { Add(g_wanted, 'a', to, from.Value, from.At, 0); g_want[to] = from.Value; }
static void Drop(Item i) { Add(g_wanted, 'd', i.At, i.Value, 0, 0); }
'''
MODEL={
'__median':((),'''static Item Median(Item a, Item b, Item c)
{
    if (Less(a, b)) return Less(b, c) ? b : Less(a, c) ? c : a;
    return Less(a, c) ? a : Less(b, c) ? c : b;
}
'''),
'__unguarded_linear_insert':((),'''static void InsertDown(int place, Item value)
{
    for (; Less(value, At(place - 1)); --place) Store(place, At(place - 1));
    Store(place, value); Drop(value);
}
'''),
'__push_heap':((),'''static void HeapUp(int first, int hole, int top, Item value)
{
    while (hole > top && Less(At(first + (hole - 1) / 2), value)) { Store(first + hole, At(first + (hole - 1) / 2)); hole = (hole - 1) / 2; }
    Store(first + hole, value); Drop(value);
}
'''),
'__unguarded_insertion_sort_aux':(('__unguarded_linear_insert',),'static void InsertEach(int first, int last) { for (int i = first; i != last; ++i) InsertDown(i, Take(At(i))); }\n'),
'__adjust_heap':(('__push_heap',),'''static void HeapDown(int first, int hole, int length, Item value)
{
    int top = hole, child = 2 * hole + 2;
    for (; child < length; child = 2 * hole + 2) { if (Less(At(first + child), At(first + child - 1))) --child; Store(first + hole, At(first + child)); hole = child; }
    if (child == length) { Store(first + hole, At(first + length - 1)); hole = length - 1; }
    HeapUp(first, hole, top, Take(value)); Drop(value);
}
'''),
'__unguarded_partition':((),'''static int Partition(int first, int last, Item pivot)
{
    for (;;) {
        while (Less(At(first), pivot)) ++first;
        do --last; while (Less(pivot, At(last)));
        if (first >= last) { Drop(pivot); return first; }
        Item held = Take(At(first)); Store(first, At(last)); Store(last, held); Drop(held); ++first;
    }
}
'''),
'__pop_heap':(('__adjust_heap',),'static void PopHeap(int first, int last, int result, Item value) { Store(result, At(first)); HeapDown(first, 0, last - first, Take(value)); Drop(value); }\n'),
'__make_heap':(('__adjust_heap',),'static void MakeHeap(int first, int last) { for (int parent = (last - first) / 2 - 1; parent >= 0; --parent) HeapDown(first, parent, last - first, Take(At(first + parent))); }\n'),
'copy_backward':((),'static void CopyBackward(int first, int last, int result) { while (last > first) Store(--result, At(--last)); }\n'),
'__linear_insert':(('__unguarded_linear_insert','copy_backward'),'''static void Insert(int first, int last, Item value)
{
    if (Less(value, At(first))) { CopyBackward(first, last, last + 1); Store(first, value); }
    else InsertDown(last, Take(value));
    Drop(value);
}
'''),
'sort_heap':(('__pop_heap',),'static void SortHeap(int first, int last) { for (; last - first > 1; --last) PopHeap(first, last - 1, last - 1, Take(At(last - 1))); }\n'),
'__insertion_sort':(('__linear_insert',),'static void InsertionSort(int first, int last) { for (int i = first + 1; i < last; ++i) Insert(first, i, Take(At(i))); }\n'),
'__partial_sort':(('__make_heap','__pop_heap','sort_heap'),'''static void PartialSort(int first, int middle, int last)
{
    MakeHeap(first, middle);
    for (int i = middle; i < last; ++i) if (Less(At(i), At(first))) PopHeap(first, middle, i, Take(At(i)));
    SortHeap(first, middle);
}
'''),
'__introsort_loop':(('__median','__unguarded_partition','__partial_sort'),'''static void SortLoop(int first, int last, int depth)
{
    for (; last - first > 16; --depth) {
        if (!depth) { PartialSort(first, last, last); return; }
        int cut = Partition(first, last, Take(Median(At(first), At(first + (last - first) / 2), At(last - 1))));
        SortLoop(cut, last, depth - 1); last = cut;
    }
}
'''),
'sort':(('__introsort_loop','__insertion_sort','__unguarded_insertion_sort_aux'),'''static void Sort(int first, int last)
{
    int depth = 0; if (first == last) return;
    for (int n = last - first; n > 1; n /= 2) depth += 2;
    SortLoop(first, last, depth);
    if (last - first > 16) { InsertionSort(first, first + 16); InsertEach(first + 16, last); } else InsertionSort(first, last);
}
''')}
MODEL['__unguarded_insertion_sort']=(('__unguarded_insertion_sort_aux',),'')
def need(n,seen):
    for m in MODEL[n][0]: need(m,seen)
    if n not in seen: seen.append(n)
    return seen
FILL='''
static unsigned long g_seed = 1;
static int Number(int below) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) % below); }
static const unsigned short g_texts[14][4] = { L"", L"a", L"A", L"aB", L"Ab", L"b", L"B", L"ba", L"C", L"c", L"Z", L"_", L"z1", L"Z0" };
static void Fill(int kind) { for (int i = 0; i < 56; ++i) g_real[i].Value = g_want[i] = g_texts[kind == 0 ? Number(14) : kind == 1 ? i / 4 : kind == 2 ? 13 - i / 4 : Number(3)]; g_done.Count = g_wanted.Count = 0; }
static void Check(int run, bool result)   // the calls in their order, every string, the result and the registers
{
    bool same = result && g_done.Count == g_wanted.Count && g_done.Count <= 20000; int i;
    for (i = 0; same && i < g_done.Count; ++i) { const Event& a = g_done.At[i]; const Event& b = g_wanted.At[i]; same = a.What == b.What && a.To == b.To && a.Value == b.Value && a.From == b.From && a.Other == b.Other; }
    for (int k = 0; k < 56; ++k) same = same && g_real[k].Value == g_want[k];
    if (!same || memcmp(g_before, g_after, 20)) { ++g_fails; printf("run %d: differs (%d calls, %d expected, first difference at %d)\\n", run, g_done.Count, g_wanted.Count, i); }
}
'''
CHECKORDER='''static bool Sorted(int first, int last) { for (int i = first + 1; i < last; ++i) if (Compare(g_real[i].Value, g_real[i - 1].Value) < 0) return false; return true; }
'''
R='g_real + '
# name: (what is expected, declaration, stack bytes with the registers, the loop)
def call(x): return 'setjmp(g_before); %s setjmp(g_after);'%x
T={
'sort':('the strings from first to last are sorted without regard to case: quicksort down to parts of 16 (twice the base-2 logarithm of the count is the depth), then insertion; over 16 strings the later\nones without the test for the front. Nothing happens for an empty range.','void __fastcall Function(Word* first, Word* last, int compare);',12,
'''    for (int run = 0; run < 180; ++run) {
        int count = run % 45, first = 3; Fill(run / 45);
        Sort(first, first + count);
        '''+call('Function(g_real + first, g_real + first + count, run);')+'''
        Check(run, Sorted(first, first + count));
    }
'''),
'__median':('the address of the one of the three strings that stands between the two others; the order of the comparisons as in Fable.exe.','Word* __fastcall Function(Word* a, Word* b, Word* c, int compare);',16,
'''    for (int run = 0; run < 343; ++run) {   // every triple of seven texts
        static const int text[7] = { 1, 2, 5, 6, 8, 9, 0 }; Fill(0);
        g_real[4].Value = g_want[4] = g_texts[text[run % 7]]; g_real[9].Value = g_want[9] = g_texts[text[run / 7 % 7]]; g_real[2].Value = g_want[2] = g_texts[text[run / 49]];
        Item want = Median(At(4), At(9), At(2)); Word* result;
        '''+call('result = Function(g_real + 4, g_real + 9, g_real + 2, run);')+'''
        Check(run, result == g_real + want.At);
    }
'''),
'__unguarded_linear_insert':('the strings before `last` that are greater than the value go up one place, the value goes into the gap and its copy on the stack is destroyed. An equal string stops the search.','void __fastcall Function(Word* last, int, Text value, int compare);   // the value stands on the stack, edx is free',16,
'''    for (int run = 0; run < 90; ++run) {
        int last = 2 + run % 20; Fill(run % 4); g_real[1].Value = g_want[1] = g_texts[0]; Text value = g_texts[Number(14)];   // the empty string stops the search
        Item item = { -1, value }; InsertDown(last, item);
        '''+call('Function(g_real + last, 0, value, run);')+'''
        Check(run, true);
    }
'''),
'__push_heap':('while the hole lies over `top` and its parent is less than the value, the parent goes into the hole; the value goes into the last hole and its copy on the stack is destroyed.','void __fastcall Function(Word* first, int hole, int top, Text value, int compare);',20,
'''    for (int run = 0; run < 200; ++run) {
        int hole = run % 30, top = run % 3 ? 0 : hole / 4; Fill(run % 4); Text value = g_texts[Number(14)];
        Item item = { -1, value }; HeapUp(5, hole, top, item);
        '''+call('Function(g_real + 5, hole, top, value, run);')+'''
        Check(run, true);
    }
'''),
'__unguarded_insertion_sort_aux':('each string of the range, from the first on, goes down to its place among those before it. The fourth argument (0) is not used.','void __fastcall Function(Word* first, Word* last, Word* type, int compare);',16,
'''    for (int run = 0; run < 90; ++run) {
        int first = 2 + run % 5, last = first + run % 18; Fill(run % 4); g_real[1].Value = g_want[1] = g_texts[0];   // the empty string stops the search
        InsertEach(first, last);
        '''+call('Function(g_real + first, g_real + last, 0, run);')+'''
        Check(run, true);
    }
'''),
'__adjust_heap':('the greater child goes into the hole until there are no two children (the right one of equal ones), a single last child too; then the value goes up from there, at most to the first hole.','void __fastcall Function(Word* first, int hole, int length, Text value, int compare);',20,
'''    for (int run = 0; run < 300; ++run) {
        int length = 1 + run % 30, hole = Number(length); Fill(run % 4); Text value = g_texts[Number(14)];
        Item item = { -1, value }; HeapDown(5, hole, length, item);
        '''+call('Function(g_real + 5, hole, length, value, run);')+'''
        Check(run, true);
    }
'''),
'__unguarded_partition':('from both ends, the strings that stand on the wrong side of the pivot are exchanged; the start of the second part is returned. An equal string stops the search on both sides.','Word* __fastcall Function(Word* first, Word* last, Text pivot, int compare);',16,
'''    for (int run = 0; run < 200; ++run) {
        int first = 4, last = first + 1 + run % 30; Fill(run % 4); Text pivot = g_want[first + Number(last - first)];   // a string of the range
        Item item = { -1, pivot }; int want = Partition(first, last, item); Word* result;
        '''+call('result = Function(g_real + first, g_real + last, pivot, run);')+'''
        Check(run, result == g_real + want);
    }
'''),
'__unguarded_insertion_sort':('each string of the range, from the first on, goes down to its place among those before it.','void __fastcall Function(Word* first, Word* last, int compare);',12,
'''    for (int run = 0; run < 90; ++run) {
        int first = 2 + run % 5, last = first + run % 18; Fill(run % 4); g_real[1].Value = g_want[1] = g_texts[0];   // the empty string stops the search
        InsertEach(first, last);
        '''+call('Function(g_real + first, g_real + last, run);')+'''
        Check(run, true);
    }
'''),
'__pop_heap':('the first string goes to `result`, then the value goes down from the front of the heap; its copy on the stack is destroyed. The last argument (0) is not used.','void __fastcall Function(Word* first, Word* last, Word* result, Text value, int compare, int* type);',24,
'''    for (int run = 0; run < 200; ++run) {
        int length = 1 + run % 30, result = run % 2 ? 5 + length : 50; Fill(run % 4); Text value = g_want[result];
        Item item = { -1, value }; PopHeap(5, 5 + length, result, item);
        '''+call('Function(g_real + 5, g_real + 5 + length, g_real + result, value, run, 0);')+'''
        Check(run, true);
    }
'''),
'__make_heap':('each parent, the last one first, goes down into the heap; nothing happens for less than two strings. The last two arguments (0) are not used.','void __fastcall Function(Word* first, Word* last, int compare, Word* type, int* distance);',20,
'''    for (int run = 0; run < 160; ++run) {
        int length = run % 40; Fill(run / 40);
        MakeHeap(5, 5 + length);
        '''+call('Function(g_real + 5, g_real + 5 + length, run, 0, 0);')+'''
        bool heap = true; for (int i = 1; i < length; ++i) if (Compare(g_real[5 + (i - 1) / 2].Value, g_real[5 + i].Value) < 0) heap = false;
        Check(run, heap);
    }
'''),
'copy_backward':('the strings go to the places before `result`, the last one first, so that the ranges may overlap; the start of the copy is returned.','Word* __fastcall Function(Word* first, Word* last, Word* result);',12,
'''    for (int run = 0; run < 100; ++run) {
        int first = 6, last = first + run % 20, result = last + run % 7; Fill(0);
        CopyBackward(first, last, result); Word* start;
        '''+call('start = Function(g_real + first, g_real + last, g_real + result);')+'''
        Check(run, start == g_real + result - (last - first));
    }
'''),
'__linear_insert':('a value less than the first string goes to the front and the others go up one place, the last one first; any other value goes down from `last` to its place. Its copy on the stack is destroyed.','void __fastcall Function(Word* first, Word* last, Text value, int compare);',16,
'''    for (int run = 0; run < 200; ++run) {
        int first = 4, last = first + 1 + run % 20; Fill(run % 4); Text value = g_texts[Number(14)];
        Item item = { -1, value }; Insert(first, last, item);
        '''+call('Function(g_real + first, g_real + last, value, run);')+'''
        Check(run, true);
    }
'''),
'sort_heap':('the first string of the heap and the last one change places, the new first one goes down, and the heap is one shorter, until one string is left.','void __fastcall Function(Word* first, Word* last, int compare);',12,
'''    for (int run = 0; run < 160; ++run) {
        int length = run % 40; Fill(run / 40);
        for (int i = length - 1; i > 0; --i) for (int k = 0; k < i; ++k) if (Compare(g_want[5 + k], g_want[6 + k]) < 0) { Text t = g_want[5 + k]; g_want[5 + k] = g_want[6 + k]; g_want[6 + k] = t; }   // falling: a heap
        for (int j = 0; j < 56; ++j) g_real[j].Value = g_want[j];
        SortHeap(5, 5 + length);
        '''+call('Function(g_real + 5, g_real + 5 + length, run);')+'''
        Check(run, Sorted(5, 5 + length));
    }
'''),
'__insertion_sort':('each string from the second on goes to its place among those before it; nothing happens for an empty range.','void __fastcall Function(Word* first, Word* last, int compare);',12,
'''    for (int run = 0; run < 100; ++run) {
        int first = 3, last = first + run % 25; Fill(run / 25);
        InsertionSort(first, last);
        '''+call('Function(g_real + first, g_real + last, run);')+'''
        Check(run, Sorted(first, last));
    }
'''),
'__partial_sort':('a heap of [first, middle); each later string less than its greatest one takes its place; then the heap is sorted. The fourth argument (0) is not used.','void __fastcall Function(Word* first, Word* middle, Word* last, Word* type, int compare);',20,
'''    for (int run = 0; run < 200; ++run) {
        int first = 3, last = first + 1 + run % 40, middle = run % 3 ? first + 1 + Number(last - first) : last; Fill(run % 4);
        PartialSort(first, middle, last);
        '''+call('Function(g_real + first, g_real + middle, g_real + last, 0, run);')+'''
        bool good = Sorted(first, middle); for (int i = middle; i < last; ++i) if (Compare(g_real[i].Value, g_real[middle - 1].Value) < 0) good = false;
        Check(run, good);
    }
'''),
'__introsort_loop':('parts of 16 strings or less stay as they are. A longer one is divided by the median of its first, middle and last string; the second part is done by a call of the function itself with a depth one\nlower, the first part in the loop. At depth 0 the part is sorted by 0x00497620. The third argument (0) is not used.','void __fastcall Function(Word* first, Word* last, Word* type, int depth, int compare);',20,
'''    for (int run = 0; run < 240; ++run) {
        int first = 3, last = first + 11 + run % 35, depth = run % 6; Fill(run % 4);
        SortLoop(first, last, depth);
        '''+call('Function(g_real + first, g_real + last, 0, depth, run);')+'''
        Check(run, last - first <= 16 || depth || Sorted(first, last));
    }
''')}
def tests():
    X={}
    for a,n in N.items():
        e,f,b,body=T[n]; s=''.join(MODEL[m][1] for m in need(n,[]))
        X[a]=("// Behaviour test of 0x%s, std::%s of the CWideString sort, run on the row's own object.\n"%(a.upper(),n)+''.join('// %s\n'%l for l in ('Expected from the code of Fable.exe: '+e).split('\n'))+BASE+s+FILL+(CHECKORDER if 'Sorted(' in body else '')+
        '\nextern "C" %s\n'%f+ALT%('@Function@%d'%b,LEAF[a])+'int main()\n{\n'+body+'''    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''%(a,a))
    X.update(OTHER); return X
OTHER={'00662820':'''// Behaviour test of 0x00662820, CThingCreatureBase::IsAnimCombinationAnim(long) const, run on the row's own object.
// Expected from the code of Fable.exe: an id of 0 or less gives false without any call. A positive id goes to the mesh bank at +0x3C of the creature's world, and the answer of the
// animation that the bank returns is the result.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static char g_creature[4], g_bank[4], g_animation[4]; static void* g_world[16]; static long g_id; static bool g_answer; static char g_calls[8]; static int g_count, g_fails; static jmp_buf g_before, g_after;
static void Did(char what, bool good) { if (g_count < 7) g_calls[g_count++] = good ? what : '!'; g_calls[g_count] = 0; }
extern "C" void* __fastcall World(void* self) { Did('w', self == g_creature); return g_world; }
extern "C" void* __fastcall Animation(void* self, int, unsigned long id) { Did('a', self == g_bank && id == (unsigned long)g_id); return g_animation; }
extern "C" bool __fastcall Combination(void* self) { Did('c', self == g_animation); return g_answer; }
extern "C" bool __fastcall Function(void* self, int, long id);
'''+ALT%('?PeekWorld@CThing@@IBEABVCWorld@@XZ','@World@4')+ALT%('?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z','@Animation@12')+ALT%('?IsCombinationAnimation@C3DAnimationInfo@@QBE_NXZ','@Combination@4')+ALT%('@Function@12',LEAF['00662820'])+'''int main()
{
    static const long ids[7] = { 1, 0, -1, 7, 0x7FFFFFFF, (long)0x80000000, 300 };
    for (int i = 0; i < 16; ++i) g_world[i] = g_creature; g_world[15] = g_bank;
    for (int run = 0; run < 14; ++run) {
        g_id = ids[run % 7]; g_answer = run >= 7; g_count = 0; g_calls[0] = 0; bool result;
        setjmp(g_before); result = Function(g_creature, 0, g_id); setjmp(g_after);
        if (result != (g_id > 0 && g_answer) || strcmp(g_calls, g_id > 0 ? "wac" : "") || memcmp(g_before, g_after, 20)) { ++g_fails; printf("id %ld: %d, calls %s\\n", g_id, result, g_calls); }
    }
    printf(g_fails ? "00662820_TEST FAIL\\n" : "00662820_TEST PASS\\n"); return g_fails ? 1 : 0;
}
''','009c7ef0':'''// Behaviour test of 0x009C7EF0, NGameText::CDataBank::ConvertNarratorNameToIndex(const CCharString&) const, run on the row's own object.
// Expected from the code of Fable.exe: the index of the first name in the array at +0x204 (first) / +0x208 (last) that is the same string data, or data of the same length for which
// Compare 0x00411570 gives 0; else -1. A name without data is equal only to one without data. Nothing is written.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
#pragma pack(push, 1)
struct Data { const char* Text; unsigned long Length; unsigned long Rest; unsigned char Flags; long References; };
#pragma pack(pop)
struct Name { const Data* Value; }; struct Bank { unsigned char Before[0x204]; Name* First; Name* Last; Name* End; };
static int g_fails; static jmp_buf g_before, g_after;
extern "C" long __fastcall Function(const Bank* self, int, const Name* name);
'''+ALT%('@Function@12',LEAF['009c7ef0'])+'''int main()
{
    static const Data data[9] = { { "HERO", 4 }, { "GUARD", 5 }, { "TRADER", 6 }, { "HERO", 4 }, { "HERA", 4 }, { "", 0 }, { "TRADES", 6 }, { "hero", 4 }, { "HERO", 9 } };   // the last one: the same text with another length
    static const int order[9] = { 1, -1, 4, 0, 3, 6, 2, -1, 1 }; static Name names[9]; static Bank bank, was;   // -1: a name without data
    for (int i = 0; i < 9; ++i) names[i].Value = order[i] < 0 ? 0 : &data[order[i]];
    for (int count = 0; count <= 9; ++count) for (int which = -1; which < 9; ++which) for (int other = 0; other < 2; ++other) {
        static Data copy; if (which >= 0) copy = data[which]; Name name = { which < 0 ? 0 : other ? &copy : &data[which] }; long want = -1, result;   // the same data, or other data with the same text
        for (int k = count - 1; k >= 0; --k) if (which < 0 || order[k] < 0 ? which == order[k] : data[which].Length == data[order[k]].Length && !strcmp(data[which].Text, data[order[k]].Text)) want = k;
        memset(&bank, 0x11, sizeof bank); bank.First = names; bank.Last = names + count; was = bank;
        setjmp(g_before); result = Function(&bank, 0, &name); setjmp(g_after);
        if (result != want || memcmp(&bank, &was, sizeof bank) || memcmp(g_before, g_after, 20)) { ++g_fails; printf("%d names, name %d: %ld, expected %ld\\n", count, which, result, want); }
    }
    printf(g_fails ? "009c7ef0_TEST FAIL\\n" : "009c7ef0_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''}
