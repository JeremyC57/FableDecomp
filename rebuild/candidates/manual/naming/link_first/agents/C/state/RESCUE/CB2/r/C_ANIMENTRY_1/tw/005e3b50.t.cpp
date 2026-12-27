// Behaviour test for 0x005E3B50, std::__introsort_loop over pair<unsigned long, CAnimationEntry>. It links the row's object.
// More than 16 entries are cut at the middle one of first, middle and last, the right part first, until 16 are left; at depth zero __partial_sort does the rest.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Loop@20=??$__introsort_loop@PAU?$pair@KVCAnimationEntry@@@std@@U12@HV?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@00HV?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Components { void** Table; long Count; int Deleted; };
struct Entry { unsigned long Key; long BankIndex, AnimName, GroupName; Components* Parts; };
static int g_bad;
static void __fastcall NotCalled(Components*) { g_bad = 1; }
static void __fastcall Delete(Components* parts) { if (parts->Count != 0) g_bad = 1; ++parts->Deleted; }
static void* g_table[] = { (void*)&NotCalled, (void*)&Delete };
static Components g_parts[40];
static void Fresh() { g_bad = 0; for (int i = 0; i < 40; ++i) { Components c = { g_table, 0, 0 }; g_parts[i] = c; } }
// entry number id with this key; it holds one count of component map number id (id 39: an entry without one)
static Entry Make(unsigned long key, int id)
{
    Entry e = { key, 100 + id, 200 + id, 300 + id, id == 39 ? 0 : &g_parts[id] };
    if (e.Parts) ++e.Parts->Count;
    return e;
}
static bool Is(const Entry& e, unsigned long key, int id)
{
    return e.Key == key && e.BankIndex == 100 + id && e.AnimName == 200 + id && e.GroupName == 300 + id && e.Parts == (id == 39 ? 0 : &g_parts[id]);
}
static bool Held(int id, long count, int deleted) { return g_parts[id].Count == count && g_parts[id].Deleted == deleted; }
static bool Untouched(const void* p, unsigned n) { for (unsigned i = 0; i < n; ++i) if (((const unsigned char*)p)[i] != 0xCD) return false; return true; }
extern "C" void __fastcall Loop(Entry* first, Entry* last, Entry*, int depth, int less);

static int g_cuts, g_partial;
static unsigned long Middle(unsigned long a, unsigned long b, unsigned long c) { return a < b ? (b < c ? b : a < c ? c : a) : (a < c ? a : b < c ? c : b); }
class CAnimationEntry { public: long BankIndex, AnimName, GroupName; Components* Parts; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std {
    template<class A, class B> struct pair { A first; B second; };
    template<class I, class T, class C> I __fastcall __unguarded_partition(I first, I last, T pivot, C less);
    template<class I, class T, class C> void __fastcall __partial_sort(I first, I middle, I last, T*, C less);
}
typedef std::pair<unsigned long, CAnimationEntry> Pair;
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> Less;
template<> Pair* __fastcall std::__unguarded_partition(Pair* from, Pair* to, Pair copy, Less)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to; Entry& pivot = (Entry&)copy;
    ++g_cuts;
    if (last - first <= 16 || pivot.Key != Middle(first->Key, first[(last - first) / 2].Key, last[-1].Key) || !pivot.Parts || pivot.Parts->Count != 2) g_bad = 1;
    --pivot.Parts->Count;
    for (;;) {
        while (first->Key < pivot.Key) ++first;
        --last;
        while (pivot.Key < last->Key) --last;
        if (!(first < last)) return (Pair*)first;
        Entry t = *first; *first = *last; *last = t; ++first;
    }
}
template<> void __fastcall std::__partial_sort(Pair* from, Pair* middle, Pair* to, Pair*, Less)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to;
    ++g_partial;
    if (middle != to || last - first <= 16) g_bad = 1;
    for (Entry* i = first; i != last; ++i) for (Entry* j = i; j != first && j->Key < j[-1].Key; --j) { Entry t = *j; *j = j[-1]; j[-1] = t; }
}

static int Run()
{
    static const int sizes[] = { 0, 1, 16, 17, 30, 39 };
    for (int s = 0; s < 6; ++s) for (int depth = 0; depth < 12; depth += depth < 2 ? 1 : 5) for (int step = 1; step < 38; step += 5) {
        Entry e[41]; Fresh(); std::memset(e, 0xCD, sizeof e); g_cuts = g_partial = 0;
        int n = sizes[s];
        for (int i = 0; i < n; ++i) e[1 + i] = Make((unsigned long)(i * step % 13) * 0x13000000UL, i);
        Loop(&e[1], &e[1 + n], 0, depth, 0);
        if (n <= 16 ? g_cuts || g_partial : depth == 0 ? g_cuts != 0 || g_partial != 1 : g_cuts == 0) return 1;
        if (depth == 11 && g_partial) return 2;
        if (n > 16 && depth == 1 && g_cuts != 1) return 6;
        unsigned char seen[40] = { 0 };
        for (int i = 0; i < n; ++i) {
            int id = e[1 + i].BankIndex - 100;
            if (id < 0 || id >= n || seen[id]++ || !Is(e[1 + i], (unsigned long)(id * step % 13) * 0x13000000UL, id) || !Held(id, 1, 0)) return 3;
            for (int j = i + 16; j < n; ++j) if (e[1 + j].Key < e[1 + i].Key) return 4;
        }
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n], sizeof e[0])) return 5;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e3b50_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e3b50_TEST PASS\n");
    return 0;
}
