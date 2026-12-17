// Behaviour model of the dynamic atexit destructor of the temporary bound to NFire::OPINION_SOURCE_DEF_NAME (row 0x01229B40, _$E3): the
// lifetime-extended temporary that the initializer 0x0121EF70 constructs is destroyed once at exit. Self-contained model of the shape (the row
// object is the initializer's TU, an Option S thin row; its leaf bytes and relocations are graded against retail).
#include <cstdio>
static int g_destroyed = 0;
struct StaticStringModel { const char* text; StaticStringModel(const char* s) : text(s) { } ~StaticStringModel() { ++g_destroyed; text = 0; } };
static StaticStringModel g_temporary("OPINION_SOURCE_SCARY_FIRE");
static const StaticStringModel& g_reference = g_temporary;
int main()
{
    int ok = (g_destroyed == 0 && g_reference.text != 0);
    g_temporary.~StaticStringModel();                  // what `_$E3` does at exit: the destructor on the temporary, once
    ok = ok && g_destroyed == 1 && g_temporary.text == 0;
    std::printf(ok ? "AUTO_TINY_01229b40_TEST PASS\n" : "AUTO_TINY_01229b40_TEST FAIL\n");
    return ok ? 0 : 1;
}
