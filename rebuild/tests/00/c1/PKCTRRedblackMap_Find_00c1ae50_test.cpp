// Behaviour test of 0x00C1AE50, run on the object of the unit: finds the value of a key (unsigned order), remembers the node and returns 0; an unknown key returns 3 and changes nothing.
#define ROW "00c1ae50"
#define PASS "00c1ae50_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    for (int run = 0; run < 500; ++run) {
        int n = run % 40; bool known = n && run % 3; Tree(n); Node* f = known ? &g_node[Random(n)] : 0; unsigned long key = known ? f->Key : NewKey(); unsigned long asked = key; SOpenFile* value = (SOpenFile*)0x77; Node* before = g_map.LastFound = n ? &g_node[0] : 0; Take(0);
        long r = Dirty(&g_map)->Find(&asked, &value); CHECK(r == (known ? 0 : 3) && asked == key && value == (known ? f->Value : (SOpenFile*)0x77) && g_map.LastFound == (known ? f : before)); g_map.LastFound = before; Take(1); CHECK(Same(0, 1)); ORDER("");
    }
}
