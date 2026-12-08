// Behaviour test for CTCCrateStack::FillStacks (0x007B6B10): a copy of the row's logic on stand-alone types. The village markers are
// filtered by crate-stack type (copy_if into a vector); for each kept marker, in order, the stack is filled with GFRandom(2, seed) + 1
// crates (seed * 0x24A1 + 0x24DF, rotated right by 13, modulo 2) at the marker's position along its physics forward vector.
#include <stdio.h>
#include <list>
#include <vector>
struct Vec { float x, y, z; };
struct Marker { long stackType; Vec pos; Vec up; Vec forward; long filledHeight; Vec filledPos; Vec filledDir; int fills; };
static unsigned long Ror13(unsigned long v) { return (v >> 13) | (v << 19); }
static unsigned long GFRandom(unsigned long range, unsigned long* seed)
{
    *seed *= 0x24a1; *seed += 0x24df; *seed = Ror13(*seed);
    return range ? *seed % range : 0;
}
static unsigned long g_seed;
class IsCrateStackOfType { public: long Type; IsCrateStackOfType(long t) : Type(t) { } bool operator()(Marker* m) const { return m->stackType == Type; } };
static void FillStack(Marker* m, long height, const Vec& pos, const Vec& dir) { m->filledHeight = height; m->filledPos = pos; m->filledDir = dir; ++m->fills; }
static void FillStacks(const std::list<Marker*>& markers, long type)
{
    std::vector<Marker*> crate_stacks;
    IsCrateStackOfType pred(type);
    for (std::list<Marker*>::const_iterator i = markers.begin(); i != markers.end(); ++i)
        if (pred(*i)) crate_stacks.push_back(*i);
    for (std::vector<Marker*>::iterator crate_stack = crate_stacks.begin(); crate_stack != crate_stacks.end(); ++crate_stack)
        FillStack(*crate_stack, (long)GFRandom(2, &g_seed) + 1, (*crate_stack)->pos, (*crate_stack)->forward);
}
int main()
{
    int fails = 0;
    Marker a = { 2, { 1, 2, 3 }, { 0, 1, 0 }, { 1, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0, 0 }, 0 };
    Marker b = { 1, { 4, 5, 6 }, { 0, 1, 0 }, { 0, 0, 1 }, 0, { 0, 0, 0 }, { 0, 0, 0 }, 0 };
    Marker c = { 2, { 7, 8, 9 }, { 0, 1, 0 }, { 0, -1, 0 }, 0, { 0, 0, 0 }, { 0, 0, 0 }, 0 };
    std::list<Marker*> markers; markers.push_back(&a); markers.push_back(&b); markers.push_back(&c);
    g_seed = 12345;
    unsigned long s = 12345; long ha = (long)GFRandom(2, &s) + 1; long hc = (long)GFRandom(2, &s) + 1;
    FillStacks(markers, 2);
    if (a.fills != 1 || c.fills != 1 || b.fills != 0) ++fails;
    if (a.filledHeight != ha || c.filledHeight != hc) ++fails;
    if (ha < 1 || ha > 2 || hc < 1 || hc > 2) ++fails;
    if (a.filledPos.x != 1 || c.filledPos.z != 9 || a.filledDir.x != 1 || c.filledDir.y != -1) ++fails;
    if (g_seed != s) ++fails;
    // no matching type: nothing filled, the seed untouched
    unsigned long before = g_seed; FillStacks(markers, 7);
    if (a.fills != 1 || b.fills != 0 || c.fills != 1 || g_seed != before) ++fails;
    // the other type
    FillStacks(markers, 1);
    if (b.fills != 1 || b.filledPos.y != 5 || b.filledDir.z != 1) ++fails;
    if (fails) { printf("007b6b10_TEST FAIL %d\n", fails); return 1; }
    printf("007b6b10_TEST PASS\n");
    return 0;
}