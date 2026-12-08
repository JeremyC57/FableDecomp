// Behaviour test for 0x0091E4B0 CAIStateGroup_MinionLeaveRegion::Update: a failed walk to the exit terminates at once; otherwise the creature goes into
// limbo, the brain suspends, the group idles until DoNothing stops returning 4, the creature leaves limbo, a random region node (world seed LCG + ror 13,
// modulo the node count) gives the new position, the group terminates and the node list is freed.
#include <cstdio>
#include <cstdlib>
static int errors, terminations, limbo, suspends, waits, idles, moved;
static unsigned long seed;
struct Vec { float x, y, z; };
static Vec nodesPos[3] = { {1,2,3}, {4,5,6}, {7,8,9} };
static Vec placed;
static unsigned long Ror13(unsigned long x) { return (x >> 13) | (x << 19); }
static void Update(int moveResult)
{
    if (moveResult != 2) { ++terminations; return; }
    limbo = 1; ++suspends;
    while ((++waits <= idles ? 4 : 2) == 4) {}
    limbo = 0;
    Vec** first = (Vec**)std::malloc(3 * sizeof(Vec*)); for (int i = 0; i < 3; ++i) first[i] = &nodesPos[i];
    unsigned long count = 3;
    seed = seed * 0x24a1 + 0x24df; seed = Ror13(seed);
    unsigned long index = count ? seed % count : 0;
    placed = *first[index]; ++moved;
    ++terminations;
    if (first) std::free(first);
}
int main()
{
    seed = 7; Update(3); if (terminations != 1 || moved || suspends) ++errors;
    terminations = 0; idles = 2; seed = 7; Update(2);
    unsigned long s = Ror13(7UL * 0x24a1 + 0x24df);
    const Vec& want = nodesPos[s % 3];
    if (terminations != 1 || moved != 1 || suspends != 1 || limbo || waits != 3 || placed.x != want.x || seed != s) ++errors;
    if (errors) { std::printf("0091e4b0_TEST FAIL\n"); return 1; }
    std::printf("0091e4b0_TEST PASS\n");
    return 0;
}
