// Behaviour test for 0x005E3C60, vector<pair<unsigned long, CAnimationEntry> >::resize(n). It links the row's object.
// A shorter vector gives its last entries to __destroy_aux; a longer one gets entries with key 0, both names -1 and no component map (the bank index is left as it is).
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Resize@12=?resize@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXI@Z")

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
struct Vector { Entry *First, *Last, *End; };
extern "C" void __fastcall Resize(Vector* vector, int, unsigned n);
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
    for (int size = 0; size < 5; ++size) for (int room = 0; room < 4; ++room) for (int n = 0; n < 9; ++n) {
        Fresh(); g_destroyed = 0;
        Entry* e = (Entry*)std::malloc((size + room + 1) * sizeof(Entry)); std::memset(e, 0xCD, (size + room + 1) * sizeof(Entry));
        for (int i = 0; i < size; ++i) e[i] = Make(70 + i, i == 1 ? 39 : i);
        Vector v = { e, e + size, e + size + room };
        Resize(&v, 0, n);
        bool moved = n > size + room; int more = n - size;
        if (v.Last != v.First + n || v.End != v.First + (moved ? size + (size > more ? size : more) : size + room)) return 1;
        if (!moved && v.First != e) return 2;
        if (g_destroyed != (moved ? size : n < size ? size - n : 0)) return 3;
        for (int i = 0; i < n; ++i) {
            const Entry& x = v.First[i];
            if (i < size ? !Is(x, 70 + i, i == 1 ? 39 : i) : x.Key != 0 || x.AnimName != -1 || x.GroupName != -1 || x.Parts != 0) return 4;
        }
        for (int i = 0; i < size; ++i) if (i != 1 && !Held(i, i < n ? 1 : 0, i < n ? 0 : 1)) return 5;
        std::free(v.First);
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e3c60_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e3c60_TEST PASS\n");
    return 0;
}
