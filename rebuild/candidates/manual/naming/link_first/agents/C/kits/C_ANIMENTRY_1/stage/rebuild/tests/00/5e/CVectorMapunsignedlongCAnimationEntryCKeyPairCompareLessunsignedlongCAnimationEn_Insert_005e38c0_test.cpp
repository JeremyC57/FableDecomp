// Behaviour test for 0x005E38C0, CVectorMap<unsigned long, CAnimationEntry>::Insert(key, entry). It links the row's object.
// A pair of key and entry comes behind the last one and the map is marked as not sorted; a full map moves to twice the room, an empty one to room for one.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Insert@16=?Insert@?$CVectorMap@KVCAnimationEntry@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@@QAEXABKABVCAnimationEntry@@@Z")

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
struct Map { Entry *First, *Last, *End; unsigned char Compare, Dirty, Rest[2]; };
extern "C" void __fastcall Insert(Map* map, int, const unsigned long* key, const long* entry);
static int g_destroyed;
class CAnimationEntry { public: long BankIndex, AnimName, GroupName; Components* Parts; };
namespace std {
    template<class A, class B> struct pair { A first; B second; };
    struct __false_type { };
    template<class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);
}
typedef std::pair<unsigned long, CAnimationEntry> Pair;
template<> void __fastcall std::__destroy_aux(Pair* from, Pair* to, const std::__false_type&)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to;
    for (; first != last; ++first) { ++g_destroyed; if (first->Parts && --first->Parts->Count == 0) Delete(first->Parts); }
}

static int Run()
{
    Map map; std::memset(&map, 0xCD, sizeof map); map.First = map.Last = map.End = 0;
    static const int room[] = { 1, 2, 4, 4, 8, 8, 8, 8, 16 };
    Fresh(); g_destroyed = 0; int moved = 0;
    for (int n = 0; n < 9; ++n) {
        Entry given = Make(0, n == 3 ? 39 : n); const unsigned long key = 0xF0000000UL - n;
        int full = map.Last == map.End ? n : 0; moved += full; map.Dirty = 0;
        Insert(&map, 0, &key, &given.BankIndex);
        if (map.Dirty != 1 || map.Compare != 0xCD || map.Rest[0] != 0xCD || map.Last != map.First + n + 1 || map.End != map.First + room[n] || g_destroyed != moved) return 1 + n;
        for (int i = 0; i <= n; ++i) if (!Is(map.First[i], 0xF0000000UL - i, i == 3 ? 39 : i) || (i != 3 && !Held(i, 2, 0))) return 11 + n;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e38c0_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e38c0_TEST PASS\n");
    return 0;
}
