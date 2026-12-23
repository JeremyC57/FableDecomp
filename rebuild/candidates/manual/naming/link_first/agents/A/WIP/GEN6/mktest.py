import re
SRC22='01/22/CAIStateGroupOpinionReactionRoot_dynamicinitializerforBehavioursobjectsymbolE1ofi_01221d20.cpp'
def mk(a,name,inc,n,shape,strings,before,extra=''):
    return f"""// Behaviour test for the atexit destructor (0x{a.upper()}) of {name}: {shape}
// The row's own source is included, so the compiler generates the initializer and the atexit destructor of the table here too. CExitCheck is
// constructed before the table, so its destructor runs after the table's atexit destructor and sees what that did.
#include <stdio.h>
enum {{ kStrings = {n} }};
static int g_built = 0, g_destroyed = 0;
static const void* g_builtAt[kStrings];             // the table's strings in the order of their construction
static const void* g_destroyedAt[kStrings];
static void Built(const void* string) {{ if (g_built < kStrings) g_builtAt[g_built] = string; ++g_built; }}
static void Destroyed(const void* string) {{ if (g_destroyed < kStrings) g_destroyedAt[g_destroyed] = string; ++g_destroyed; }}
static bool g_mainPassed = false;
struct CExitCheck {{ ~CExitCheck(); }};
static CExitCheck g_exitCheck;
#include "../src/compiled/{inc}"

{strings}
CExitCheck::~CExitCheck()
{{
    bool ok = g_mainPassed && g_built == kStrings && g_destroyed == kStrings;
    for (int index = 0; ok && index < kStrings; ++index)
        ok = g_destroyedAt[index] == g_builtAt[kStrings - 1 - index];
    printf(ok ? "AUTO_TINY_{a}_TEST PASS\\n" : "AUTO_TINY_{a}_TEST FAIL\\n");
}}

int main()
{{
    if (g_built != kStrings || g_destroyed != {before[0]}) return 1;       // {before[1]}
    g_destroyed = 0;
    g_mainPassed = true;
    return 0;
}}
"""
S1='''CCharString::CCharString(const char*, long) : PStringData(0) { Built(this); }
CCharString::~CCharString() { Destroyed(this); }
'''
sh='at exit it destroys the 16 strings of the table,\n// the last one first, each exactly once.'
b=('0','nothing of the table is destroyed before the exit')
open('tests/01/22/global_CreateCRC_01229480_test.cpp','w').write(mk('01229480','CTCWife::WifeAppearanceDialogueGroupStemNames','01/21/CTCWife_EWifeAppearanceDialogueGroupStemNames_0121e260.cpp',16,sh,S1,b))
open('tests/01/22/global_CreateCRC_01229e20_test.cpp','w').write(mk('01229e20','CTCFireheartMinigame::BlockNames','01/21/CTCFireheartMinigame_EBlockNames_0121f2d0.cpp',16,sh,S1,b))
src=open('src/compiled/'+SRC22,encoding='utf-8').read()
h=sorted(set(re.findall(r'&CAIStateGroup_OpinionReactionRoot::(\w+)',src)))
S2='''CCharString::CCharString(const char*, long) : PStringData(0) {}                        // the converted literal, a temporary
CCharString::CCharString(const CCharString&) : PStringData(0) { Built(this); }         // the entry's Name
CCharString::~CCharString() { Destroyed(this); }
// The table stores the addresses of these handlers; the test calls none of them.
#define HANDLER(name) bool CAIStateGroup_OpinionReactionRoot::name() { return false; }
'''+''.join('HANDLER(%s)\n'%x for x in h)
open('tests/01/22/global_CreateCRC_0122a460_test.cpp','w').write(mk('0122a460','CAIStateGroup_OpinionReactionRoot::Behaviours',SRC22,79,'at exit it destroys the Name of\n// the 79 entries, the last one first, each exactly once.',S2,('kStrings','only the 79 temporaries of the converted literals are gone')))
