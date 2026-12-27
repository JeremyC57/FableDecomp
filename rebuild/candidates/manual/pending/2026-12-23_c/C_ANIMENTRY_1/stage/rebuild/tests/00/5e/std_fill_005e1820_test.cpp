// Behaviour test for 0x005E1820, std::fill over pair<unsigned long, CAnimationEntry>. It links the row's object.
// Every entry of [first, last) is assigned the value: its old component map gives back a count, the value's gets one; an entry that holds the value's map keeps it.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Fill@12=??$fill@PAU?$pair@KVCAnimationEntry@@@std@@U12@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0ABU10@@Z")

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
extern "C" void __fastcall Fill(Entry* first, Entry* last, const Entry* value);

static int Run()
{
    for (int n = 0; n < 5; ++n) for (int id = 1; id < 40; id += 38) {
        Entry e[7]; Fresh(); std::memset(e, 0xCD, sizeof e);
        for (int i = 0; i < 6; ++i) e[1 + i] = Make(i, i == 1 ? id : i == 2 ? 39 : 10 + i);
        Entry value = Make(77, id); long before = id == 39 ? 0 : g_parts[id].Count;
        Fill(&e[1], &e[1] + n, &value);
        for (int i = 0; i < 6; ++i) if (!(i < n ? Is(e[1 + i], 77, id) : Is(e[1 + i], i, i == 1 ? id : i == 2 ? 39 : 10 + i))) return 1;
        for (int i = 0; i < 6; ++i) if (i != 1 && i != 2 && !Held(10 + i, i < n ? 0 : 1, i < n ? 1 : 0)) return 2;
        if (id != 39 && !Held(id, before + (n > 1 ? n - 1 : n), 0)) return 3;
        if (!Is(value, 77, id) || !Untouched(&e[0], sizeof e[0])) return 4;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e1820_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e1820_TEST PASS\n");
    return 0;
}
