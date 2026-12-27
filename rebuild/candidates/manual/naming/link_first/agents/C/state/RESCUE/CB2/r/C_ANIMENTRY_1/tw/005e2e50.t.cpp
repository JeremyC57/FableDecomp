// Behaviour test for 0x005E2E50, std::__insertion_sort over pair<unsigned long, CAnimationEntry>. It links the row's object.
// For every entry behind the first, in order, __linear_insert gets the start, the entry's place and a copy of the entry that holds its own count.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Sort@12=??$__insertion_sort@PAU?$pair@KVCAnimationEntry@@@std@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z")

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
extern "C" void __fastcall Sort(Entry* first, Entry* last, int less);

static Entry* g_first;
static int g_next;
class CAnimationEntry { public: long BankIndex, AnimName, GroupName; Components* Parts; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std {
    template<class A, class B> struct pair { A first; B second; };
    template<class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C less);
}
typedef std::pair<unsigned long, CAnimationEntry> Pair;
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> Less;
template<> void __fastcall std::__linear_insert(Pair* from, Pair* to, Pair copy, Less)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to; Entry& value = (Entry&)copy;
    int i = (int)(last - first);
    if (first != g_first || i != g_next++ || !Is(value, 30 - i, i == 2 ? 39 : i) || (i != 2 && !Held(i, 2, 0))) g_bad = 1;
    if (value.Parts) --value.Parts->Count;        // the copy is this function's own
}

static int Run()
{
    for (int n = 0; n < 6; ++n) {
        Entry e[7]; Fresh(); std::memset(e, 0xCD, sizeof e); g_first = &e[1]; g_next = 1;
        for (int i = 0; i < n; ++i) e[1 + i] = Make(30 - i, i == 2 ? 39 : i);
        Sort(&e[1], &e[1 + n], 0);
        if (g_next != (n < 1 ? 1 : n)) return 1 + n;
        for (int i = 0; i < n; ++i) if (!Is(e[1 + i], 30 - i, i == 2 ? 39 : i) || (i != 2 && !Held(i, 1, 0))) return 11 + n;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e2e50_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e2e50_TEST PASS\n");
    return 0;
}
