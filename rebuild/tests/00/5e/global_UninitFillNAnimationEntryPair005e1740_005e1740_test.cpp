// Behaviour test for 0x005E1740, std::__uninitialized_fill_n over pair<unsigned long, CAnimationEntry>. It links the row's object.
// n copies of the value are built in raw memory (what stood there is not looked at), each holds one count; the end of the copies comes back.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Fill@16=??$__uninitialized_fill_n@PAU?$pair@KVCAnimationEntry@@@std@@IU12@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@IABU10@ABU__false_type@0@@Z")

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
extern "C" Entry* __fastcall Fill(Entry* first, unsigned n, const Entry* value, const char* tag);

static int Run()
{
    for (unsigned n = 0; n < 5; ++n) for (int id = 1; id < 40; id += 38) {
        Entry e[7]; char tag = 0; Fresh(); std::memset(e, 0xCD, sizeof e);
        Entry value = Make(0x90000000UL, id);
        if (Fill(&e[1], n, &value, &tag) != &e[1] + n) return 1;
        for (unsigned i = 0; i < n; ++i) if (!Is(e[1 + i], 0x90000000UL, id)) return 2;
        if (!Is(value, 0x90000000UL, id) || (id != 39 && !Held(id, 1 + (long)n, 0))) return 3;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n], (6 - n) * sizeof e[0])) return 4;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e1740_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e1740_TEST PASS\n");
    return 0;
}
