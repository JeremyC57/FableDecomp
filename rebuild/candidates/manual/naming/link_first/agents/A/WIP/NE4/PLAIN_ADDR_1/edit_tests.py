"""edit_tests.py: the tests of 0x0088FC40, 0x0088FC50 and 0x012240A0; each includes the row's own source"""
W = lambda p, t: open(p, 'w', newline='').write(t)
for a, m, n, o in (('0088fc40', 'GetActiveGossipCategories', 'ActiveGossipCategories', 'IsGossipForPlayer'), ('0088fc50', 'GetIsGossipForPlayer', 'IsGossipForPlayer', 'ActiveGossipCategories')):
    f = '00/88/CGameScriptInterface_%s_%s' % (m, a)
    W('rebuild/tests/%s_test.cpp' % f, '''// %(m)s returns the static map CTCAIScratchpad::%(n)s, not the other gossip map, whatever object it is called on.
#include "../src/compiled/%(f)s.cpp"
#include <cstdio>
#include <cstdlib>
extern "C" void* __cdecl malloc(unsigned int);
CCharString::~CCharString() { }
std::map<CCharString, bool> CTCAIScratchpad::ActiveGossipCategories;
std::map<CCharString, bool> CTCAIScratchpad::IsGossipForPlayer;
int main()
{
    static double first[16], second[16];
    CGameScriptInterface* a = reinterpret_cast<CGameScriptInterface*>(first);
    CGameScriptInterface* b = reinterpret_cast<CGameScriptInterface*>(second);
    const std::map<CCharString, bool>* found = &a->CGameScriptInterface::%(m)s();
    if (found != &CTCAIScratchpad::%(n)s || found == &CTCAIScratchpad::%(o)s) { std::printf("FAIL: another map\\n"); return 1; }
    if (&b->CGameScriptInterface::%(m)s() != found) { std::printf("FAIL: depends on the object\\n"); return 1; }
    std::printf("AUTO_TINY_%(a)s_TEST PASS\\n");
    return 0;
}
''' % dict(m=m, n=n, o=o, f=f, a=a))
W('rebuild/tests/01/22/staticinit_GDefStringTable_012240a0_test.cpp', '''// The initializer constructs the whole GDefStringTable, once, before main, and registers its destructor for the exit.
#include "../src/compiled/01/22/staticinit_GDefStringTable_012240a0.cpp"
#include <cstdio>
#include <cstdlib>
static int made, gone; static void* object; static bool ready;
CWideString::CWideString() { }
CWideString::~CWideString() { }
CDefStringTable::CDefStringTable() { ++made; object = this; Locked = true; ReadOnly = true; }
CDefStringTable::~CDefStringTable() { ++gone; if (!ready || gone != 1 || this != object) { std::printf("FAIL: destructor\\n"); std::fflush(stdout); std::abort(); } }
int main()
{
    if (made != 1 || gone != 0 || object != &GDefStringTable) { std::printf("FAIL: constructor\\n"); return 1; }
    if (sizeof(GDefStringTable) != 0x38) { std::printf("FAIL: size\\n"); return 1; }
    ready = true;
    std::printf("012240a0_TEST PASS\\n");
    return 0;
}
''')
