// Behaviour test for 0x005E1020, std::swap of two pair<unsigned long, CAnimationEntry>. It links the row's object.
// The two entries change places; every component map ends with the count it had and none is deleted, also when each has one user only.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Swap@8=??$swap@U?$pair@KVCAnimationEntry@@@std@@@std@@YIXAAU?$pair@KVCAnimationEntry@@@0@0@Z")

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
extern "C" void __fastcall Swap(Entry* a, Entry* b);

static int Run()
{
    static const int ids[][2] = { { 1, 2 }, { 39, 2 }, { 1, 39 }, { 39, 39 }, { 3, 3 } };
    for (int i = 0; i < 5; ++i) {
        Entry e[4]; Fresh(); std::memset(e, 0xCD, sizeof e);
        int a = ids[i][0], b = ids[i][1];
        e[1] = Make(7, a); e[2] = Make(0x80000001UL, b);
        Swap(&e[1], &e[2]);
        if (!Is(e[1], 0x80000001UL, b) || !Is(e[2], 7, a)) return 1 + i;
        if (a == b ? a != 39 && !Held(a, 2, 0) : (a != 39 && !Held(a, 1, 0)) || (b != 39 && !Held(b, 1, 0))) return 11 + i;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[3], sizeof e[3])) return 21 + i;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e1020_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e1020_TEST PASS\n");
    return 0;
}
