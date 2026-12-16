// Behaviour model of `anonymous namespace'::`dynamic atexit destructor for 'DEFAULT_SLEEP_ANIM_NAME'' (row 0x0122A1D0, _$E2): the static that the
// initializer 0x0121F760 constructs is destroyed once by its atexit destructor. Self-contained model of the shape (the row object is the
// initializer's TU, an Option S thin row; its leaf bytes and relocations are graded against retail).
#include <cstdio>
static int g_destroyed = 0;
struct StaticStringModel { const char* text; StaticStringModel(const char* s) : text(s) { } ~StaticStringModel() { ++g_destroyed; text = 0; } };
static StaticStringModel g_static("x");
int main()
{
    int ok = (g_destroyed == 0 && g_static.text != 0);
    g_static.~StaticStringModel();                     // what `_$E2` does at exit: the destructor on the static, once
    ok = ok && g_destroyed == 1 && g_static.text == 0;
    std::printf(ok ? "AUTO_TINY_0122a1d0_TEST PASS\n" : "AUTO_TINY_0122a1d0_TEST FAIL\n");
    return ok ? 0 : 1;
}
