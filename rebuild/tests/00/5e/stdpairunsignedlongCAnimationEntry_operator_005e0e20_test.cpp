// Behaviour test for 0x005E0E20, the implicit assignment of std::pair<unsigned long, CAnimationEntry>. It links the row's object.
// Key and three words are copied; when the component map differs, the old one gives back a count (deleted at zero) and the new one gets one.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Assign@12=??4?$pair@KVCAnimationEntry@@@std@@QAEAAU01@ABU01@@Z")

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
extern "C" Entry* __fastcall Assign(Entry* to, int, const Entry* from);

static int Run()
{
    Entry e[4]; Fresh(); std::memset(e, 0xCD, sizeof e);
    e[1] = Make(5, 1); e[2] = Make(9, 2);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Is(e[1], 9, 2) || !Is(e[2], 9, 2) || !Held(1, 0, 1) || !Held(2, 2, 0)) return 1;   // the last user goes
    Fresh(); e[1] = Make(5, 1); e[0] = Make(5, 1); e[2] = Make(9, 2);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Held(1, 1, 0) || !Held(2, 2, 0)) return 2;                                      // one of two users goes
    Fresh(); e[1] = Make(5, 1); e[2] = Make(9, 2); e[2].Parts = &g_parts[1]; g_parts[2].Count = 0; g_parts[1].Count = 2;
    if (Assign(&e[1], 0, &e[2]) != &e[1] || e[1].Key != 9 || e[1].BankIndex != 102 || !Held(1, 2, 0)) return 3;                // the same map
    Fresh(); e[1] = Make(5, 39); e[2] = Make(9, 2);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Is(e[1], 9, 2) || !Held(2, 2, 0)) return 4;
    Fresh(); e[1] = Make(5, 1); e[2] = Make(9, 39);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Is(e[1], 9, 39) || !Held(1, 0, 1)) return 5;
    std::memset(e, 0xCD, sizeof e); Fresh(); e[1] = Make(5, 1); e[2] = Make(9, 2); Assign(&e[1], 0, &e[2]);
    return Untouched(&e[0], sizeof e[0]) && Untouched(&e[3], sizeof e[3]) ? 0 : 6;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e0e20_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e0e20_TEST PASS\n");
    return 0;
}
