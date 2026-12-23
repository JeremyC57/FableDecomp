// The initializer constructs the whole GDefStringTable, once, before main, and registers its destructor for the exit.
#include "../src/compiled/01/22/staticinit_GDefStringTable_012240a0.cpp"
#include <cstdio>
#include <cstdlib>
static int made, gone; static void* object; static bool ready;
CWideString::CWideString() { }
CWideString::~CWideString() { }
CDefStringTable::CDefStringTable() { ++made; object = this; Locked = true; ReadOnly = true; }
CDefStringTable::~CDefStringTable() { ++gone; if (!ready || gone != 1 || this != object) { std::printf("FAIL: destructor\n"); std::fflush(stdout); std::abort(); } }
int main()
{
    if (made != 1 || gone != 0 || object != &GDefStringTable) { std::printf("FAIL: constructor\n"); return 1; }
    if (sizeof(GDefStringTable) != 0x38) { std::printf("FAIL: size\n"); return 1; }
    ready = true;
    std::printf("012240a0_TEST PASS\n");
    return 0;
}
