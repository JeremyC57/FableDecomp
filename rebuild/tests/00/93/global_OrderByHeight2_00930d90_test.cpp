// Behaviour model of OrderByHeight2 (row 0x00930D90): strict "lower Z first" ordering of two things for the door sort; equal heights
// compare false both ways. Self-contained model (the row object is the Update TU's; leaf bytes are graded against retail).
#include <cstdio>
struct Pos { float x, y, z; };
static bool __fastcall OrderByHeight(const Pos* a, const Pos* b) { return a->z < b->z; }
int main()
{
    Pos lo = { 0, 0, 1.0f }, hi = { 0, 0, 2.0f }, same = { 5, 5, 1.0f };
    if (!OrderByHeight(&lo, &hi) || OrderByHeight(&hi, &lo)) { std::printf("00930d90 FAIL order\n"); return 1; }
    if (OrderByHeight(&lo, &same) || OrderByHeight(&same, &lo)) { std::printf("00930d90 FAIL equal\n"); return 1; }
    std::printf("00930d90_TEST PASS\n");
    return 0;
}