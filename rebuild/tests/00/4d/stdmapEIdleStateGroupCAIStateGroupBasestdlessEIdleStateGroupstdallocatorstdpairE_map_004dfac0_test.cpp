// Behaviour test for 0x004DFAC0 std::map<EIdleStateGroup, CAIStateGroupBase*>::~map: the whole body is the member tree's destructor, run
// once on the same object (model: a map whose only member is a logging tree).
// Pass: 004dfac0_TEST PASS
#include <cstdio>
static int g_calls = 0; static const void* g_this = 0;
struct Tree { long header[3]; ~Tree() { ++g_calls; g_this = this; } };
struct Map { Tree _M_t; };                          // implicit ~Map: jmp ~Tree
int main()
{
    Map* m = new Map; const void* t = &m->_M_t;
    delete m;
    if (g_calls != 1 || g_this != t) { std::printf("004dfac0_TEST FAIL\n"); return 1; }
    std::printf("004dfac0_TEST PASS\n"); return 0;
}