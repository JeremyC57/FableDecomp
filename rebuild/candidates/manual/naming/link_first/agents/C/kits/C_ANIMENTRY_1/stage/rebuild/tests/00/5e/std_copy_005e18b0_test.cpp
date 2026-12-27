// Behaviour test for 0x005E18B0, std::__copy over pair<unsigned long, CAnimationEntry>. It links the row's object.
// [first, last) is assigned forward to result, also over itself further down (erase does that); the entries written over give back their count.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Copy@20=??$__copy@PAU?$pair@KVCAnimationEntry@@@std@@PAU12@H@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z")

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
extern "C" Entry* __fastcall Copy(Entry* first, Entry* last, Entry* result, const char* tag, int*);

static int Run()
{
    for (int gap = 1; gap < 4; ++gap) for (int n = 0; n + gap < 8; ++n) {
        Entry e[10]; char tag = 0; Fresh(); std::memset(e, 0xCD, sizeof e);
        for (int i = 0; i < n + gap; ++i) e[1 + i] = Make(50 + i, i == 3 ? 39 : i);
        if (Copy(&e[1 + gap], &e[1 + gap + n], &e[1], &tag, 0) != &e[1 + n]) return 1;
        int held[40] = { 0 };
        for (int i = 0; i < n + gap; ++i) {
            int from = i < n ? i + gap : i;
            if (!Is(e[1 + i], 50 + from, from == 3 ? 39 : from)) return 2;
            ++held[from];
        }
        for (int i = 0; i < n + gap; ++i) if (i != 3 && !Held(i, held[i], held[i] ? 0 : 1)) return 3;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n + gap], sizeof e[0])) return 4;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e18b0_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e18b0_TEST PASS\n");
    return 0;
}
