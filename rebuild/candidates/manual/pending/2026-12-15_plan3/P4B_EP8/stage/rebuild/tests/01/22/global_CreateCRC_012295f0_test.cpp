// Behaviour model of `dynamic atexit destructor for 'COpinionReactionManager::AttitudeStrings'' (row 0x012295F0, _$E2): the static array that the
// initializer 0x0121E480 constructs is destroyed at exit, element by element from the last to the first (retail's 32-byte loop). Self-contained
// model of the shape (the row object is the initializer's TU, an Option S thin row; its leaf bytes and relocations are graded against retail).
#include <cstdio>
static int g_order[3]; static int g_count = 0;
struct StaticStringModel { int id; ~StaticStringModel() { if (g_count < 3) g_order[g_count] = id; ++g_count; } };
static StaticStringModel g_array[3] = { {0}, {1}, {2} };
int main()
{
    int ok = (g_count == 0);
    for (StaticStringModel* p = g_array + 3; p != g_array; ) { --p; p->~StaticStringModel(); }   // what `_$E2` does at exit
    ok = ok && g_count == 3 && g_order[0] == 2 && g_order[1] == 1 && g_order[2] == 0;
    std::printf(ok ? "AUTO_TINY_012295f0_TEST PASS\n" : "AUTO_TINY_012295f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
