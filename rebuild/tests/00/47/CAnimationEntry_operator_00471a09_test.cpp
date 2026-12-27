// Behaviour test for 0x00471A09, CAnimationEntry::operator=(other). It links the row's object.
// The three words are copied. When the component map differs, the old one gives back a count and is deleted at zero, and the new one gets a count; the same map keeps its count.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Assign@12=??4CAnimationEntry@@QAEAAV0@ABV0@@Z")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Components { void** Table; long Count; int Deleted; };
struct Entry { long BankIndex, AnimName, GroupName; Components* Parts; };
extern "C" Entry* __fastcall Assign(Entry* to, int, const Entry* from);

static int g_bad;
static void __fastcall NotCalled(Components*) { g_bad = 1; }
static void __fastcall Delete(Components* parts) { if (parts->Count != 0) g_bad = 1; ++parts->Deleted; }
static void* g_parts[] = { (void*)&NotCalled, (void*)&Delete };

// old and now: the counts before; -1 = no map; same: both entries hold the old map
static bool Run(long old, long now, bool same)
{
    Components a = { g_parts, old, 0 }, b = { g_parts, now, 0 };
    Entry e[4];
    std::memset(e, 0xCD, sizeof e);
    Entry to = { 1, 2, 3, old < 0 ? 0 : &a }, from = { 10, 20, 30, same ? to.Parts : now < 0 ? 0 : &b };
    e[1] = to; e[2] = from;
    if (Assign(&e[1], 0, &e[2]) != &e[1] || g_bad) return false;
    if (std::memcmp(&e[1], &from, sizeof from) || std::memcmp(&e[2], &from, sizeof from)) return false;
    if (old >= 0 && (a.Count != (same ? old : old - 1) || a.Deleted != (!same && old == 1 ? 1 : 0))) return false;
    if (now >= 0 && (b.Count != (same ? now : now + 1) || b.Deleted != 0)) return false;
    for (unsigned i = 0; i < sizeof e[0]; ++i) if (((unsigned char*)&e[0])[i] != 0xCD || ((unsigned char*)&e[3])[i] != 0xCD) return false;
    return true;
}

int main()
{
    static const struct { long Old, Now; bool Same; } cases[] = {
        { 1, 1, false }, { 2, 1, false }, { 1, 5, false }, { 1, 1, true }, { 3, -1, true }, { 1, -1, false }, { 2, -1, false }, { -1, 1, false }, { -1, -1, false } };
    for (int i = 0; i < 9; ++i)
        if (!Run(cases[i].Old, cases[i].Now, cases[i].Same)) { std::printf("00471a09_TEST FAIL case %d\n", i); return 1; }
    std::printf("00471a09_TEST PASS\n");
    return 0;
}
