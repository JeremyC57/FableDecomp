"""mktests2b.py : the 32 tests of C_STRONG_2B; the expected numbers come from emurun.txt (Fable.exe in the emulator)"""
import os,re,sys,glob
K=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,K); import points2b as Q
ST=os.environ['L']+'/kit_C_STRONG_2B/st'; kr,_=Q.killer(48)
X=re.findall(r'(?m)^\((\d), (\d+), (\d+)\) compares (\d+) trace (\w+) order (\w+)',open(K+'/emurun.txt').read()); assert len(X)==22
TAB=''.join('    { %s, %2s, %3s, %3s, 0x%s, 0x%s },\n'%x for x in X)
SYM={'00979260':'?ProcessCoverThingList@CAIStateGroup_CreatureAdvanceInCover@@UAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z','0097aae0':'?ProcessCoverThingList@CAIStateGroup_CreatureTakeCover@@MAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z'}
WHAT={'operator':'every comparison of the lists; pairs mirrored about the direction and things at the same place are decided by the rounding of the two weights',
'median':'the three things looked at before each partition (lists of more than 16)','unguardedlinearinsert':'an element that does not go to the front (every list of three or more)','pushheap':'the climb back after each sift (last list)',
'unguardedpartition':'the two walks of each partition (lists of more than 16)','unguardedinsertionsortaux':'the elements behind the first 16 (lists of more than 16)','adjustheap':'each sift of the heap (last list)',
'linearinsert':'each element of the first 16: to the front with one memmove, or on to the unguarded insert','makeheap':'the heap of the part that is left when the depth limit is used up (last list)','insertionsort':'the first 16 elements of every list',
'finalinsertionsort':'the last pass, with up to 16 elements and with more','sortheap':'the heap taken apart (last list)','partialsort':'the part that is left when the depth limit is used up (last list). Its loop over [middle, last) never runs in this sort, its only caller passes middle = last',
'introsortloop':'partitions, recursion and the depth limit (last list)','sort':'the empty list, the depth limit for each length, both passes','ProcessCoverThingList':'creature, target and direction; then the sort'}
def key(f):
    b=os.path.basename(f)
    if 'ProcessCover' in b: return 'ProcessCoverThingList'
    if '_operator_' in b: return 'operator'
    n=re.sub(r'[^a-z]','',re.sub(r'_[0-9a-f]{8}\.cpp$','',b).lower())
    return max((k for k in WHAT if k in n),key=len,default=None)
T='''// Behaviour test for 0x@@UP@@, on the object of this row -- @@TITLE@@
// The row's object is called through ProcessCoverThingList, its one public function, so the real sort runs. Every comparison asks two things for their
// position; the test supplies CThing::GetPos and writes down who is asked. The number of comparisons, their sequence and the final order must be those of
// Fable.exe (0x@@HOST@@, run in an emulator with the x87 unit at 53 bits, as CMainGameComponent::Update 0x00418289 sets it).
// This row: @@WHAT@@.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
extern "C" void __fastcall Process(void* group, int, void** things);
#pragma comment(linker, "/alternatename:@Process@12=@@SYM@@")
struct Position { float X, Y, Z; };
struct Thing { void* unused; Position at; };
static Thing g_creature, g_target, g_things[64]; static void* g_slots[64 + 32]; static void** const g_list = g_slots + 16;
static int g_n, g_asked, g_fails, g_normalised; static unsigned long g_trace;
static unsigned long Mix(unsigned long h, int v) { return ((h ^ (unsigned long)(v & 0xff)) * 16777619UL) & 0xffffffffUL; }
static void Stop(const char* why) { printf("%s\\n@@ADDR@@_TEST FAIL\\n", why); exit(1); }
// CThing::GetPos
extern "C" const Position* __fastcall AskPosition(Thing* thing, int)
{
    int who = thing == &g_creature ? -2 : thing == &g_target ? -1 : (int)(thing - g_things);
    if (thing != &g_creature && thing != &g_target && (thing < g_things || thing >= g_things + g_n)) Stop("the sort left the list");
    if (++g_asked > 20000) Stop("the sort does not end");
    static const int first[3] = { -2, -1, -2 };                              // creature, target, creature
    if (g_asked <= 3) { if (who != first[g_asked - 1]) Stop("wrong thing asked before the sort"); }
    else { if (who < 0) Stop("the sort asked the creature or the target"); g_trace = Mix(g_trace, who); }
    return &thing->at;
}
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@AskPosition@8")
// CBaseIntelligentPointer::GetPItem: the pointer at +4
extern "C" void* __fastcall AskItem(void** pointer, int) { return pointer[1]; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@AskItem@8")
// C2DVector::Normalise: the lists put the target two units away on an axis, so halving is exact
extern "C" float* __fastcall Halve(float* v, int) { ++g_normalised; if (v[0] * v[0] + v[1] * v[1] != 4.0f) Stop("wrong direction"); v[0] *= 0.5f; v[1] *= 0.5f; return v; }
#pragma comment(linker, "/alternatename:?Normalise@C2DVector@@QAEAAV1@XZ=@Halve@8")

static unsigned long g_seed;
static int Next() { g_seed = g_seed * 1103515245UL + 12345UL; return (int)(g_seed >> 16 & 0x7fff); }
static void Put(int i, float x, float y) { g_things[i].at.X = x; g_things[i].at.Y = y; g_things[i].at.Z = 0.0f; }
// places on a half circle that drive the sort to its depth limit
static const int g_places[48] = { @@RANKS@@ };
// kind 0: anywhere, 1: pairs mirrored about the direction, 2: each place twice, 3: g_places
static void Make(int kind, int n, unsigned long seed)
{
    static const float axis[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
    g_seed = seed; float x = (float)(Next() % 512), y = (float)(Next() % 512); const float* d = axis[Next() % 4];
    memset(&g_creature, 0, sizeof g_creature); memset(&g_target, 0, sizeof g_target);
    g_creature.at.X = x; g_creature.at.Y = y; g_creature.at.Z = 7.0f; g_target.at.X = x + 2 * d[0]; g_target.at.Y = y + 2 * d[1]; g_target.at.Z = -9.0f;
    for (int i = 0; i < n;) {
        if (kind == 3) { float r = g_places[i] / 32.0f; Put(i++, x + d[0] - d[1] * r, y + d[1] + d[0] * r); continue; }
        float a = (Next() % 2560 - 1280) / 64.0f, b = (Next() % 2560 - 1280) / 64.0f; if (a == 0 && b == 0) a = 1.0f;
        Put(i++, x + d[0] * a - d[1] * b, y + d[1] * a + d[0] * b);
        if (kind == 1 && i < n) Put(i++, x + d[0] * a + d[1] * b, y + d[1] * a - d[0] * b);
        if (kind == 2 && i < n) { Put(i, g_things[i - 1].at.X, g_things[i - 1].at.Y); ++i; }
    }
    g_n = n; for (int s = 0; s < 64 + 32; ++s) g_slots[s] = 0; for (int k = 0; k < n; ++k) g_list[k] = &g_things[k];
}
// kind, length, seed, comparisons, their sequence, the final order: Fable.exe
static const struct { int kind, n, seed, compares; unsigned long trace, order; } g_want[] = {
@@TAB@@};
int main()
{
    _controlfp(_PC_53, _MCW_PC);
    for (int c = 0; c < (int)(sizeof g_want / sizeof g_want[0]); ++c) {
        Make(g_want[c].kind, g_want[c].n, g_want[c].seed);
        // the state group: its brain at +4, the brain's creature at +0x18; the pointer to the target at +0x14
        void* brain[16] = { 0 }; void* group[16] = { 0 }; void* list[3] = { g_list, g_list + g_n, g_list + g_n };
        brain[6] = &g_creature; group[1] = brain; group[6] = &g_target; g_asked = g_normalised = 0; g_trace = 2166136261UL;
        Process(group, 0, list);
        unsigned long order = 2166136261UL; bool whole = true; for (int i = 0; i < g_n; ++i) order = Mix(order, (int)((Thing*)g_list[i] - g_things));
        for (int s = 0; s < 64 + 32; ++s) if ((s < 16 || s >= 16 + g_n) && g_slots[s]) whole = false;
        int compares = (g_asked - 3) / 2;
        if (!whole || g_normalised != 1 || compares != g_want[c].compares || g_trace != g_want[c].trace || order != g_want[c].order) {
            ++g_fails; printf("list %d (kind %d, %d things): %d comparisons %08lx, order %08lx; expected %d %08lx %08lx\\n", c, g_want[c].kind, g_n, compares, g_trace, order, g_want[c].compares, g_want[c].trace, g_want[c].order);
        }
    }
    printf(g_fails ? "@@ADDR@@_TEST FAIL\\n" : "@@ADDR@@_TEST PASS\\n");
    return g_fails ? 1 : 0;
}
'''
for f in sorted(glob.glob(ST+'/rebuild/src/compiled/00/97/*.cpp')):
    a=f[-12:-4]; host='00979260' if a<'0097a000' else '0097aae0'; k=key(f); assert k,f
    title=re.match(r'// (?:[0-9a-f]{8} )?(.*?)(?: -- |\n)',open(f,encoding='latin1').read())[1]; title=re.sub(r'\(.*','',title) if k!='operator' else 'CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator()'
    t=T
    for x,y in(('@@UP@@',a.upper()),('@@TITLE@@',title),('@@HOST@@',host.upper()),('@@WHAT@@',WHAT[k]),('@@SYM@@',SYM[host]),('@@RANKS@@',', '.join(map(str,kr))),('@@TAB@@',TAB),('@@ADDR@@',a)): t=t.replace(x,y)
    p=f.replace('/src/compiled/','/tests/').replace('.cpp','_test.cpp'); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t); print(a,k,'|',title)
