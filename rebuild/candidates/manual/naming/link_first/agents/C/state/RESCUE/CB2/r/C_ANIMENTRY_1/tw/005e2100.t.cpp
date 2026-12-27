// Behaviour test for 0x005E2100, std::__unguarded_partition over pair<unsigned long, CAnimationEntry>. It links the row's object.
// The entries below the pivot come in front (keys without a sign), the place where the rest begins comes back; the pivot's own count is given back, all others stay.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Partition@32=??$__unguarded_partition@PAU?$pair@KVCAnimationEntry@@@std@@U12@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@0U10@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z")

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
extern "C" Entry* __fastcall Partition(Entry* first, Entry* last, Entry pivot, int less);

static int Run()
{
    static const unsigned long keys[4] = { 0, 5, 0x80000000UL, 0xF0000000UL };
    for (int n = 3; n < 7; ++n) for (int c = 0; c < (1 << 2 * n); ++c) {
        Entry e[8]; Fresh(); std::memset(e, 0xCD, sizeof e);
        int count[4] = { 0, 0, 0, 0 }, low = 0;
        for (int i = 0; i < n; ++i) { int k = c >> 2 * i & 3; ++count[k]; e[1 + i] = Make(keys[k], i); }
        int p = c >> 2 & 3;                       // the pivot is the key of entry 1; the scan needs one entry on each side that stops it
        if (count[p] + (p == 3 ? 0 : p == 2 ? count[3] : p == 1 ? count[2] + count[3] : count[1] + count[2] + count[3]) < 1) continue;
        for (int k = 0; k < p; ++k) low += count[k];
        Entry pivot = Make(keys[p], 20);
        Entry* cut = Partition(&e[1], &e[1 + n], pivot, 0);
        if (cut < &e[1] || cut > &e[1 + n] || cut - &e[1] < low || cut - &e[1] > low + count[p]) return 1;
        int seen = 0;
        for (int i = 0; i < n; ++i) {
            int id = e[1 + i].BankIndex - 100;
            if (id < 0 || id >= n || !Is(e[1 + i], keys[c >> 2 * id & 3], id) || !Held(id, 1, 0)) return 2;
            if (&e[1 + i] < cut ? e[1 + i].Key > keys[p] : e[1 + i].Key < keys[p]) return 3;
            seen |= 1 << id;
        }
        if (seen != (1 << n) - 1 || !Held(20, 0, 1)) return 4;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n], sizeof e[0])) return 5;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e2100_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e2100_TEST PASS\n");
    return 0;
}
