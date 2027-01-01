"""t12D.py : tests of part 12D. 17 rows whose text was changed by hand run on the row's own object. Four rows read UnitSet of an unnamed namespace, whose symbol changes with the path: their test
includes the row's source. 00aeaab0: HEAD's test with the name of today. Writes w/12D/rebuild/tests/.."""
import sys,os,glob
src=open(os.environ['S']+'/keep/ED6/e/t12A.py').read(); exec(src[:src.index("for a in ('006ddcd0'")].replace("P='w/12A'","P='w/12D'"))
EHS=('___CxxFrameHandler','__except_list','__fltused')
WANT='#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\\n", __LINE__, #x); } } while (0)\nstatic int g_bad;\n'
def END(a): return '    printf(g_bad ? "%s_TEST FAIL\\n" : "%s\\n");\n    return g_bad ? 1 : 0;\n}\n'%(a,ent[a]['PassPattern'])
def T(a,name,say,row,OWN,body,crt=()):
    U=undefined(P+'/on/obj/%s.obj'%a); O={}
    for k,v in OWN.items():
        m=[s for s in U if s==k or (k[-1]=='*' and s.startswith(k[:-1]))]; assert len(m)==1,(a,k,m)
        if v is None: crt=tuple(crt)+(m[0],)     # a function template: /alternatename does not bind it, the test defines the instance
        else: O[m[0]]=v
    leaf=next(l.split()[2] for l in open(glob.glob(P+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1') if l.startswith('// Leaf:'))
    own(a,row+'='+leaf,O,'// Behaviour test for 0x%s %s: links the row\'s object. %s\n'%(a.upper(),name,say)+'#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n@@LINKS@@\n'+WANT+body+END(a),crt=EHS+tuple(crt))
PAIR="""template<class T> class CCountedPointer;
namespace std { template<class A, class B> struct pair; }
"""
ENT=PAIR+"""class CActiveEntityScriptBase; template<class K, class V> class CKeyPairCompareLess { public: unsigned char less; };
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TEntry; typedef CKeyPairCompareLess<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TCompare;
"""
BND=PAIR+"""class CCharString; class CEntityScriptBindingBase; template<class V> class CCompareString { public: unsigned char less; };
typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > TEntry; typedef CCompareString<CCountedPointer<CEntityScriptBindingBase> > TCompare;
"""
PER="""namespace std { template<class A, class B> struct pair; } namespace NScript { class CRuntimeScriptedEntityPersist { public: class CPersistInfo; }; } template<class K, class V> class CKeyPairCompareLess { public: unsigned char less; };
namespace std { template<> struct pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> { unsigned long words[6]; }; }
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry; typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;
"""
SORTDEF="""namespace std { template<class I, class C> void __fastcall sort(I first, I last, C less); template<> void __fastcall sort(TEntry* first, TEntry* last, TCompare less) { SortAll((@T@*)first, (@T@*)last, less.less); } }
"""
def heapdef(n,to): return """namespace std { template<class I, class D, class T, class C> void __fastcall %s(I first, D hole, D end, T value, C less);
template<> void __fastcall %s(TEntry* first, int hole, int end, TEntry value, TCompare less) { %s((Entry*)first, hole, end, *(Entry*)&value, less.less); } }
"""%(n,n,to)
SORT='''struct Map { char* first; char* last; char* room; unsigned char less; unsigned char dirty; unsigned char rest[2]; };
extern "C" void __fastcall @ROW@(void* self);
static Map* g_map; static int g_sorted;
extern "C" void __fastcall SortAll(char* first, char* last, unsigned long less)
{
    WANT(first == g_map->first && last == g_map->last && (less & 0xff) == 0x5a); ++g_sorted;
    WANT(g_map->dirty == g_want);                     // the mark goes only after the sort
}
'''
def sorter(a,name,update,off=0):
    T(a,name,('The pairs are sorted only when the map is marked; ' if update else 'The pairs are sorted whether or not the map is marked; ')+'the mark is taken off afterwards, nothing else changes.','@SortRow@4',{'??$sort@*':None},
     'static unsigned char g_want;\n'+SORT.replace('@ROW@','SortRow')+(BND if a in ('00cbdff0','00cbe030','00cb8930') else ENT)+SORTDEF.replace('@T@','char')+'''int main()
{
    unsigned char raw[64]; char pairs[64]; Map* map = (Map*)(raw + %d); g_map = map;
    for (int mark = 0; mark < 2; ++mark) {
        memset(raw, 0x11, sizeof raw); map->first = pairs; map->last = pairs + 48; map->room = pairs + 64; map->less = 0x5a; map->dirty = (unsigned char)mark; g_want = map->dirty; g_sorted = 0;
        unsigned char before[64]; memcpy(before, raw, 64); before[%d + 13] = 0;
        SortRow(raw);
        WANT(g_sorted == %s); WANT(memcmp(before, raw, 64) == 0);
    }
'''%(off,off,'mark' if update else '1'))
sorter('00cbdfd0','CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Sort',0)
sorter('00cbdff0','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::Sort',0)
sorter('00cbe010','CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Update',1)
sorter('00cbe030','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::Update',1)
sorter('00cb8930','CScriptBase::PostAddScriptedEntities (Update of EntityScriptBindings at +0x18)',1,0x18)

T('00cbdef0','std::sort over the pairs of the entity scripts','Introsort with twice the rounded-down logarithm as depth, then insertion over the first 16 pairs and the unguarded pass over the rest.',
 '@SortRow@12',{'??$__introsort_loop@*':None,'??$__insertion_sort@*':None,'??$__unguarded_insertion_sort_aux@*':None},ENT+'''struct Pair { unsigned __int64 key; void* data; long* info; };
extern "C" void __fastcall SortRow(Pair* first, Pair* last, unsigned long less);
static Pair g_pairs[128]; static char g_log[200];
static int At(Pair* p) { return (int)(p - g_pairs); }
extern "C" {
void __fastcall Intro(Pair* a, Pair* b, Pair* none, long depth, unsigned long less) { WANT(none == 0 && (less & 0xff) == 0x5a); sprintf(g_log + strlen(g_log), "intro %d %d %ld;", At(a), At(b), depth); }
void __fastcall Insertion(Pair* a, Pair* b, unsigned long less) { WANT((less & 0xff) == 0x5a); sprintf(g_log + strlen(g_log), "ins %d %d;", At(a), At(b)); }
void __fastcall Unguarded(Pair* a, Pair* b, Pair* none, unsigned long less) { WANT(none == 0 && (less & 0xff) == 0x5a); sprintf(g_log + strlen(g_log), "rest %d %d;", At(a), At(b)); }
}
namespace std {
template<class I, class T, class D, class C> void __fastcall __introsort_loop(I, I, T*, D, C); template<class I, class C> void __fastcall __insertion_sort(I, I, C); template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I, I, T*, C);
template<> void __fastcall __introsort_loop(TEntry* a, TEntry* b, TEntry* none, int depth, TCompare less) { Intro((Pair*)a, (Pair*)b, (Pair*)none, depth, less.less); }
template<> void __fastcall __insertion_sort(TEntry* a, TEntry* b, TCompare less) { Insertion((Pair*)a, (Pair*)b, less.less); }
template<> void __fastcall __unguarded_insertion_sort_aux(TEntry* a, TEntry* b, TEntry* none, TCompare less) { Unguarded((Pair*)a, (Pair*)b, (Pair*)none, less.less); }
}
static const char* Run(int a, int b) { g_log[0] = 0; SortRow(g_pairs + a, g_pairs + b, 0x5a); return g_log; }
int main()
{
    WANT(strcmp(Run(3, 3), "") == 0);
    WANT(strcmp(Run(0, 1), "intro 0 1 0;ins 0 1;") == 0);
    WANT(strcmp(Run(2, 5), "intro 2 5 2;ins 2 5;") == 0);
    WANT(strcmp(Run(0, 16), "intro 0 16 8;ins 0 16;") == 0);
    WANT(strcmp(Run(1, 18), "intro 1 18 8;ins 1 17;rest 17 18;") == 0);
    WANT(strcmp(Run(0, 127), "intro 0 127 12;ins 0 16;rest 16 127;") == 0);
''')

T('00cba190','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::LowerBound','The first pair whose name is not less than the key, by CCharString::FastCompare; the mark of the map is not looked at.',
 '@FindRow@12',{'?FastCompare@CCharString@@QBE_NABV1@@Z':'@Less@12'},'''struct Pair { long name; void* data; long* info; }; struct Map { Pair* first; Pair* last; Pair* room; unsigned char less, dirty; };
extern "C" Pair* __fastcall FindRow(Map* self, int, const long* key);
static int g_asked; static const long* g_key;
extern "C" bool __fastcall Less(const long* self, int, const long* other) { WANT(other == g_key); ++g_asked; return *self < *other; }
int main()
{
    Pair pairs[9]; Map map = { pairs, pairs, pairs + 9, 0, 1 };
    for (int n = 0; n <= 9; ++n) {
        for (int i = 0; i < n; ++i) pairs[i].name = 10 * (i < 5 ? i : i - 1);     // the fifth and sixth pair have one name
        map.last = pairs + n;
        for (long key = -5; key < 95; key += 5) {
            int want = 0; while (want < n && pairs[want].name < key) ++want;
            g_key = &key; g_asked = 0; WANT(FindRow(&map, 0, &key) == pairs + want); WANT(g_asked <= 4);
        }
    }
    WANT(map.first == pairs && map.dirty == 1);
''')

T('00cbd5d0','CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Insert','The pair goes to the end, the script is counted once more, the map is marked and not sorted.',
 '@InsertRow@16',{},'''struct Info { long count; void (__fastcall* gone)(void*); void* data; }; struct Script { void* data; Info* info; };
struct Pair { unsigned __int64 key; Script script; }; struct Map { Pair* first; Pair* last; Pair* room; unsigned char less, dirty; };
extern "C" void __fastcall InsertRow(Map* self, int, const unsigned __int64* key, const Script* script);
static void __fastcall Gone(void*) { ++g_bad; }
int main()
{
    Map map; memset(&map, 0, sizeof map); map.less = 0x5a; Info info[2] = { { 1, Gone, 0 }, { 1, Gone, 0 } }; int seen[2];
    for (int i = 0; i < 40; ++i) {
        unsigned __int64 key = ((unsigned __int64)(40 - i) << 32) + i; Script s = { &seen[i & 1], i % 5 == 4 ? 0 : &info[i & 1] };
        map.dirty = 0; Pair* room = map.room; InsertRow(&map, 0, &key, &s);
        WANT(map.last - map.first == i + 1 && map.last <= map.room && map.dirty == 1 && map.less == 0x5a); WANT(room == map.room || i == 0 || (i & (i - 1)) == 0);
        long counted[2] = { 1, 1 };
        for (int k = 0; k <= i; ++k) {
            const Pair& p = map.first[k]; WANT(p.key == ((unsigned __int64)(40 - k) << 32) + k && p.script.data == &seen[k & 1] && p.script.info == (k % 5 == 4 ? 0 : &info[k & 1]));
            if (k % 5 != 4) ++counted[k & 1];
        }
        WANT(info[0].count == counted[0] && info[1].count == counted[1]);
    }
''',crt=('??3@YAXPAX@Z','_free','_malloc'))

STR='''static int g_live;
struct Entry { unsigned long lo, hi; long a, b; long name; long pad; };
extern "C" {
long* __fastcall CopyText(long* s, int, const long* from) { *s = *from; ++g_live; return s; }
long* __fastcall SetText(long* s, int, const long* from) { *s = *from; return s; }
void __fastcall DropText(long* s) { *s = -1; --g_live; }
}
static Entry Make(unsigned long hi, unsigned long lo) { Entry e = { lo, hi, (long)(lo * 3), (long)(lo * 5), (long)(hi * 1000 + lo), 0 }; return e; }
static bool Whole(const Entry& e) { return e.a == (long)(e.lo * 3) && e.b == (long)(e.lo * 5) && e.name == (long)(e.hi * 1000 + e.lo); }
'''
STRN={'??0CCharString@@QAE@ABV0@@Z':'@CopyText@12','??1CCharString@@QAE@XZ':'@DropText@4','??4CCharString@@QAEABV0@ABV0@@Z':'@SetText@12'}
T('00cb9fa0','std::__adjust_heap over the pairs of the persisted entities','The larger child moves up until the hole is at the bottom, then __push_heap takes the value there; keys are compared as 64-bit numbers without sign.',
 '@AdjustRow@40',dict(STRN,**{'??$__push_heap@*':None}),PER+STR+'''extern "C" void __fastcall AdjustRow(Entry* first, int hole, int len, Entry value, unsigned long less);
static Entry g_heap[8]; static int g_hole, g_top, g_pushed; static unsigned long g_lo, g_hi;
extern "C" void __fastcall Push(Entry* first, int hole, int top, Entry value, unsigned long less)
{
    WANT(first == g_heap && (less & 0xff) == 0x5a && Whole(value) && g_live == 2); g_hole = hole; g_top = top; g_lo = value.lo; g_hi = value.hi; ++g_pushed; DropText(&value.name);
}
'''+heapdef('__push_heap','Push')+'''static void Run(int hole, int len) { Entry v = Make(7, 7); g_live = 1; g_pushed = 0; AdjustRow(g_heap, hole, len, v, 0x5a); WANT(g_pushed == 1 && g_live == 0 && g_lo == 7 && g_hi == 7 && g_top == hole); }
static void Fill() { static const unsigned long k[8][2] = { { 9, 9 }, { 2, 1 }, { 1, 900 }, { 0, 5 }, { 0, 0xf0000000u }, { 1, 30 }, { 1, 30 }, { 0x80000000u, 1 } }; for (int i = 0; i < 8; ++i) g_heap[i] = Make(k[i][0], k[i][1]); }
static bool Is(int i, unsigned long hi, unsigned long lo) { return g_heap[i].hi == hi && g_heap[i].lo == lo && Whole(g_heap[i]); }
int main()
{
    Fill(); Run(0, 7); WANT(g_hole == 4 && Is(0, 2, 1) && Is(1, 0, 0xf0000000u) && Is(2, 1, 900) && Is(4, 0, 0xf0000000u));
    Fill(); Run(2, 7); WANT(g_hole == 6 && Is(2, 1, 30) && Is(0, 9, 9) && Is(1, 2, 1));                 // equal children: the right one
    Fill(); Run(2, 6); WANT(g_hole == 5 && Is(2, 1, 30));                                               // one child only
    Fill(); Run(1, 8); WANT(g_hole == 4 && Is(1, 0, 0xf0000000u) && Is(3, 0, 5));
    Fill(); Run(3, 8); WANT(g_hole == 7 && Is(3, 0x80000000u, 1));
    Fill(); Run(5, 8); WANT(g_hole == 5 && Is(5, 1, 30));
''')
T('00cbb9d0','std::sort_heap over the pairs of the persisted entities','The largest pair goes behind the rest again and again until one is left; the whole pair moves, no string is lost.',
 '@SortRow@12',dict(STRN,**{'??$__adjust_heap@*':None}),PER+STR+'''extern "C" void __fastcall SortRow(Entry* first, Entry* last, unsigned long less);
static Entry g_heap[12]; static int g_len, g_calls;
static bool Below(const Entry& x, const Entry& y) { return x.hi < y.hi || (x.hi == y.hi && x.lo < y.lo); }
static void Sift(Entry* first, int hole, int len, const Entry& value)
{
    for (int child = 2 * hole + 1; child < len; child = 2 * hole + 1) { if (child + 1 < len && Below(first[child], first[child + 1])) ++child; if (!Below(value, first[child])) break; first[hole] = first[child]; hole = child; }
    first[hole] = value;
}
extern "C" void __fastcall Adjust(Entry* first, int hole, int len, Entry value, unsigned long less)
{
    WANT(first == g_heap && hole == 0 && len == --g_len && (less & 0xff) == 0x5a && Whole(value)); ++g_calls; Sift(first, hole, len, value); DropText(&value.name);
}
'''+heapdef('__adjust_heap','Adjust')+'''int main()
{
    for (int n = 0; n <= 12; ++n) {
        for (int i = 0; i < n; ++i) g_heap[i] = Make((i * 7) % 4, (i * 5 + 3) % 12);
        for (int k = n / 2 - 1; k >= 0; --k) { Entry v = g_heap[k]; Sift(g_heap, k, n, v); }
        g_len = n; g_calls = 0; g_live = 0; SortRow(g_heap, g_heap + n, 0x5a);
        WANT(g_live == 0 && g_calls == (n > 1 ? n - 1 : 0));
        for (int j = 0; j < n; ++j) WANT(Whole(g_heap[j]) && (j == 0 || !Below(g_heap[j], g_heap[j - 1])));
    }
''')

REG='''struct Text { const char* data; unsigned long length; };
struct Thread { char pad[0x24]; Text* region; }; struct Node { Node* next; Node* prev; Thread* data; long* info; }; struct Scripts { void* vft; Node* threads; };
extern "C" void __fastcall RegionRow(Scripts* self, int, Text* const* region);
static Thread g_threads[7]; static int g_paused[7];
extern "C" {
long __fastcall CompareText(const char* a, const char* b) { return strcmp(a, b); }
void __fastcall Pause(Thread* t, int, bool paused) { WANT(t >= g_threads && t < g_threads + 7); WANT(paused == @P@); ++g_paused[t - g_threads]; }
}
int main()
{
    Text oak = { "Oakvale", 7 }, oak2 = { "Oakvale", 7 }, bow = { "Bowerst", 7 }, longer = { "Oakvale2", 8 }, lying = { "Oakvale", 6 };
    Text* of[7] = { &oak, &bow, &oak2, 0, &longer, &oak, &lying }; Node head, n[7]; Scripts s = { 0, &head }; Text* none = 0; Text* here = &oak;
    head.next = head.prev = &head; RegionRow(&s, 0, &here); for (int i = 0; i < 7; ++i) WANT(g_paused[i] == 0);
    for (int j = 0; j < 7; ++j) { g_threads[j].region = of[j]; n[j].data = &g_threads[j]; n[j].next = j < 6 ? &n[j + 1] : &head; }
    head.next = n; RegionRow(&s, 0, &here);
    static const int want[7] = { 1, 0, 1, 0, 0, 1, 0 }; for (int k = 0; k < 7; ++k) WANT(g_paused[k] == want[k]);
    RegionRow(&s, 0, &none); for (int m = 0; m < 7; ++m) WANT(g_paused[m] == (m == 3 ? 1 : want[m]));      // a thread without a region belongs to no region
'''
for a,n,p in (('00cb7b00','CScriptBase::OnRegionLoaded','false'),('00cb7b60','CScriptBase::OnRegionUnloaded','true')):
    T(a,n,'Every thread of this region, and no other, is '+('set going.' if p=='false' else 'paused.'),'@RegionRow@12',{'?Compare@?$CBasicString@D@@KIJPBD0@Z':'@CompareText@8','?SetFuncAsPaused@CSpawnedFuncBase@@QAEX_N@Z':'@Pause@12'},REG.replace('@P@',p))

T('00cb8960','CScriptBase::OnScriptedEntityActivated','A script that runs is set going; one that waits is started and loaded; a new entity gets its script from the binding of its name, goes into the sorted map, is counted once and loaded. The entity\\\'s counter goes up each time.'.replace("\\\\'","'").replace("\\'","'"),
 '@ActivateRow@20',{'??$sort@*':None,'?FastCompare@CCharString@@QBE_NABV1@@Z':'@Less@12','?LoadEntityScript@CScriptBase@@IAEX_KAAVCActiveEntityScriptBase@@@Z':'@Load@20','?SetFuncAsPaused@CSpawnedFuncBase@@QAEX_N@Z':'@Pause@12'},
'''struct Info { long count; void (__fastcall* gone)(void*); void* data; };
struct Started { void** vft; }; struct Script { char pad[0x34]; Started* started; Info* info; unsigned char flags; };
struct Ref { Script* data; Info* info; }; struct Pair { unsigned __int64 key; Ref script; }; struct Map { Pair* first; Pair* last; Pair* room; unsigned char less, dirty, rest[2]; };
struct Binding { void** vft; }; struct Bound { long name; Binding* data; Info* info; }; struct Bounds { Bound* first; Bound* last; Bound* room; unsigned char less, dirty, rest[2]; };
struct Scripts { void* vft; void* threads; Map scripts; Bounds bindings; }; struct Entity { void** vft; long name; };
extern "C" void __fastcall ActivateRow(Scripts* self, int, unsigned __int64 id, Entity* entity);
static Scripts g_s; static Entity g_entity; static char g_log[300]; static Script g_new; static Info g_newinfo; static Bound g_bound[3]; static Binding g_binding[3];
static void Say(const char* what, long n) { sprintf(g_log + strlen(g_log), "%s%ld;", what, n); }
static void __fastcall Gone(void*) { ++g_bad; }
static long* __fastcall Name(Entity* e) { return &e->name; }
static void __fastcall KeepOnUnload(Entity* e, int, bool kill) { WANT(e == &g_entity && !kill); Say("keep", 0); }
static void __fastcall Count(Entity* e) { WANT(e == &g_entity); Say("count", 0); }
static void __fastcall Init(Started*) { Say("init", 0); }
static Ref* __fastcall Create(Binding* b, int, Ref* out, Entity* e, unsigned __int64 id) { WANT(e == &g_entity); Say("create", (long)(b - g_binding)); Say("for", (long)(id >> 32)); g_newinfo.count = 1; out->data = &g_new; out->info = &g_newinfo; return out; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
extern "C" {
bool __fastcall Less(const long* a, int, const long* b) { return *a < *b; }
void __fastcall Load(Scripts* s, int, unsigned __int64 id, Script* script) { WANT(s == &g_s); Say("load", (long)(id >> 32)); WANT(script != 0 && g_s.scripts.dirty == 0); }
void __fastcall Pause(Script* script, int, bool paused) { WANT(!paused && (script->flags & 1)); Say("go", 0); }
void __fastcall SortAll(Pair* a, Pair* b, unsigned long less) { WANT(a == g_s.scripts.first && b == g_s.scripts.last && (less & 0xff) == 0x5a && g_s.scripts.dirty == 1); for (Pair* p = b - 1; p > a && p->key < p[-1].key; --p) { Pair t = *p; *p = p[-1]; p[-1] = t; } Say("sort", (long)(b - a)); }
}
'''+ENT+SORTDEF.replace('@T@','Pair')+'''static const char* Run(unsigned __int64 id, long name) { g_log[0] = 0; g_entity.name = name; ActivateRow(&g_s, 0, id, &g_entity); return g_log; }
#define ID(hi) (((unsigned __int64)(hi) << 32) + 5)
int main()
{
    static void* entity[80]; static void* started[4]; static void* binding[4]; int i;
    for (i = 0; i < 80; ++i) entity[i] = (void*)NotASlot;
    for (i = 0; i < 4; ++i) started[i] = binding[i] = (void*)NotASlot;
    entity[1] = (void*)Name; entity[70] = (void*)KeepOnUnload; entity[72] = (void*)Count; started[2] = (void*)Init; binding[1] = (void*)Create; g_entity.vft = entity;
    Started st = { started }; g_new.started = &st; g_newinfo.gone = Gone; g_s.scripts.less = 0x5a; g_s.bindings.first = g_bound; g_s.bindings.last = g_bound + 3; g_s.bindings.room = g_bound + 3;
    for (i = 0; i < 3; ++i) { g_bound[i].name = 10 * i; g_bound[i].data = &g_binding[i]; g_binding[i].vft = binding; }
    WANT(strcmp(Run(ID(4), 10), "create1;for4;sort1;load4;count0;") == 0); WANT(g_newinfo.count == 1 && g_s.scripts.last - g_s.scripts.first == 1 && g_s.scripts.first->key == ID(4) && g_s.scripts.first->script.data == &g_new && g_s.scripts.dirty == 0);
    g_new.flags = 1; WANT(strcmp(Run(ID(2), 20), "create2;for2;sort2;keep0;load2;count0;") == 0); WANT(g_newinfo.count == 1 && g_s.scripts.last - g_s.scripts.first == 2 && g_s.scripts.first->key == ID(2));
    WANT(strcmp(Run(ID(4), 0), "go0;count0;") == 0);
    g_new.flags = 2; WANT(strcmp(Run(ID(2), 0), "init0;load2;count0;") == 0);
    WANT(strcmp(Run(ID(2) - 1, 0), "create0;for2;sort3;load2;count0;") == 0); WANT(g_s.scripts.first[0].key == ID(2) - 1 && g_s.scripts.first[2].key == ID(4) && g_s.scripts.dirty == 0);
''',crt=('??3@YAXPAX@Z','_free','_malloc'))

T('00d9fd80','CQ_MinionCampScript::CFadeinSummoner::PhaseMe','The alpha goes up to 0.85 and then down to 0 by the step of GetAlphaChange; at each end the way turns; nothing happens while the thread ends.',
 '@PhaseRow@4',{'?GetAlphaChange@CFadeinSummoner@CQ_MinionCampScript@NScript@@AAEMXZ':'@Step@4','?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ':'@Ending@4'},'''struct Game { void** vft; }; struct Fade { void* vft; Game* game; char me[0x14]; float alpha; long pad; bool top; char rest[3]; };
extern "C" void __fastcall PhaseRow(Fade* self);
static Fade g_f; static Game g_game; static bool g_ending; static float g_step, g_set; static int g_sets;
extern "C" { float __fastcall Step(Fade* f) { WANT(f == &g_f); return g_step; } bool __fastcall Ending(Fade* f) { WANT(f == &g_f); return g_ending; } }
static void __fastcall SetAlpha(Game* g, int, void* me, float alpha, bool now) { WANT(g == &g_game && me == g_f.me && now && alpha == g_f.alpha); g_set = alpha; ++g_sets; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
static void Run(bool top, float alpha, float step) { g_f.top = top; g_f.alpha = alpha; g_step = step; g_sets = 0; PhaseRow(&g_f); WANT(g_sets == (g_ending ? 0 : 1)); }
int main()
{
    static void* table[600]; for (int i = 0; i < 600; ++i) table[i] = (void*)NotASlot;
    table[0x7f8 / 4] = (void*)SetAlpha; g_game.vft = table; g_f.game = &g_game;
    Run(false, 0.25f, 0.5f); WANT(g_set == 0.75f && g_f.alpha == 0.75f && !g_f.top);
    Run(false, 0.5f, 0.5f); WANT(g_set == 1.0f && g_f.alpha > 0.8499f && g_f.alpha < 0.8501f && g_f.top);
    Run(true, 0.75f, 0.5f); WANT(g_set == 0.25f && g_f.alpha == 0.25f && g_f.top);
    Run(true, 0.25f, 0.25f); WANT(g_set == 0.0f && g_f.alpha == 0.0f && !g_f.top);
    Run(true, 0.25f, 0.75f); WANT(g_set == -0.5f && g_f.alpha == 0.5f && !g_f.top);
    g_ending = true; Run(false, 0.5f, 0.5f); WANT(g_f.alpha == 0.5f && !g_f.top); Run(true, 0.25f, 0.75f); WANT(g_f.alpha == 0.25f && g_f.top);
''')

T('00787f29','CTCMeleeTrap::InitialiseStrikeAnimation','The flag at +0x61 is set when one event name of the animation begins with the start identifier or is one of the two old begin names; end names do not clear it.',
 '@StrikeRow@12',{'??1?$vector@VCCharString@@*':'@NamesGone@4','?GetEventNames@*':'@Names@16','?GetGameEventManager@NAnimationEvents@@YIAAVCManager@1@XZ':'@Events@0','?GetWorld@CTCBase@@IBEAAVCWorld@@XZ':'@World@4','?NullChar@CCharString@@1DB':'_g_nul','?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z':'@Animation@12',
  '?STRIKE_EVENT_START_IDENTIFIER@@3VCCharString@@B':'_g_start','?STRIKE_EVENT_END_IDENTIFIER@@3VCCharString@@B':'_g_end','?STRIKE_EVENT_BEGIN_LEGACY@@3VCCharString@@B':'_g_oldbegin','?STRIKE_EVENT_END_LEGACY@@3VCCharString@@B':'_g_oldend','?SECONDARY_STRIKE_EVENT_BEGIN_LEGACY@@3VCCharString@@B':'_g_oldbegin2','?SECONDARY_STRIKE_EVENT_END_LEGACY@@3VCCharString@@B':'_g_oldend2'},
'''struct Text { const char* data; long length; }; struct Names { Text** first; Text** last; Text** room; };
extern "C" void __fastcall StrikeRow(unsigned char* self, int, const long* entry);
static Text g_t[6] = { { "STRIKE_START", 12 }, { "STRIKE_END", 10 }, { "Hit", 3 }, { "HitEnd", 6 }, { "Hit2", 4 }, { "HitEnd2", 7 } };
static unsigned char g_self[0x80]; static long g_entry[4] = { 77, 1, 2, 3 }; static Text** g_names; static int g_count, g_gone; static char g_manager, g_bank; static void* g_world[0x40];
extern "C" {
extern const char g_nul[1] = { 0 }; Text* g_start = &g_t[0]; Text* g_end = &g_t[1]; Text* g_oldbegin = &g_t[2]; Text* g_oldend = &g_t[3]; Text* g_oldbegin2 = &g_t[4]; Text* g_oldend2 = &g_t[5];
void* __fastcall Events() { return &g_manager; }
void __fastcall Names_(void*, int, unsigned long, Names*);
void __fastcall Names(void* m, int, unsigned long animation, struct Names* out) { WANT(m == &g_manager && animation == 77 && out->first == 0 && out->last == 0 && out->room == 0); out->first = g_names; out->last = out->room = g_names + g_count; }
void* __fastcall World(void* self) { WANT(self == g_self && g_self[0x61] == 0); return g_world; }
const void* __fastcall Animation(void* bank, int, unsigned long index) { WANT(bank == &g_bank && index == 77); return 0; }
void __fastcall NamesGone(struct Names* names) { WANT(names->first == g_names && names->last == g_names + g_count); ++g_gone; }
}
static int Run(const char* a, const char* b = 0)
{
    Text t[2] = { { a, a ? (long)strlen(a) : 0 }, { b, b ? (long)strlen(b) : 0 } }; Text* list[2] = { a ? &t[0] : 0, &t[1] }; g_names = list; g_count = b ? 2 : 1; g_gone = 0;
    memset(g_self, 0xee, sizeof g_self); StrikeRow(g_self, 0, g_entry); WANT(g_gone == 1 && g_self[0x60] == 0xee && g_self[0x62] == 0xee); return g_self[0x61];
}
int main()
{
    g_world[0x3c / 4] = &g_bank;
    WANT(Run("STRIKE_START") == 1); WANT(Run("STRIKE_START_LEFT") == 1); WANT(Run("STRIKE_STAR") == 0); WANT(Run("Hit") == 1); WANT(Run("Hit2") == 1); WANT(Run("Hit3") == 0); WANT(Run("HitEnd") == 0);
    WANT(Run("STRIKE_END") == 0); WANT(Run("HitEnd2") == 0); WANT(Run(0) == 0); WANT(Run("Hit", "HitEnd") == 1); WANT(Run("Step", "Hit2") == 1); WANT(Run("STRIKE_START", "STRIKE_END_LEFT") == 1);
    g_names = 0; g_count = 0; g_gone = 0; g_self[0x61] = 1; StrikeRow(g_self, 0, g_entry); WANT(g_self[0x61] == 0 && g_gone == 1);
'''.replace('void __fastcall Names_(void*, int, unsigned long, Names*);\n',''),crt=('_free','_strncmp'))

UI='''struct Node { Node* next; Node* prev; void* data; }; struct Object { void** vft; };
static char g_log[300]; static Node* g_head; static Object g_manager; static char g_player, g_players; static Object g_part[3]; static void* g_parts[3];
static void Say(const char* what, long n) { sprintf(g_log + strlen(g_log), "%s%ld;", what, n); }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
static void __fastcall PartGone(Object* p, int, int flag) { WANT(flag == 1); Say("part", (long)(p - g_part)); }
static void __fastcall Observers(Object* m) { WANT(m == &g_manager); Say("observers", 0); }
static void __fastcall Params(Object* m) { WANT(m == &g_manager); Say("params", 0); }
static void __fastcall Child(Object* m) { WANT(m == &g_manager && g_head->next == g_head && g_head->prev == g_head); Say("child", 0); }
static void* g_managertable[64]; static void* g_parttable[2];
static Node* Fill() { static Node head; head.next = head.prev = &head; for (int i = 0; i < 3; ++i) { Node* n = (Node*)malloc(sizeof(Node)); n->next = head.next; n->prev = &head; head.next->prev = n; head.next = n; } return &head; }
static void Setup()
{
    int i; for (i = 0; i < 64; ++i) g_managertable[i] = (void*)NotASlot;
    g_managertable[6] = (void*)Observers; g_managertable[29] = (void*)Params; g_managertable[37] = (void*)Child; g_manager.vft = g_managertable; g_parttable[0] = (void*)PartGone;
    for (i = 0; i < 3; ++i) { g_part[i].vft = g_parttable; g_parts[i] = i == 1 ? 0 : &g_part[i]; }
}
extern "C" {
Node* g_previous;
Object* __fastcall Manager() { return &g_manager; }
'''
UIN={'?GPreviousSelected@CList@NUISystem@@*':'_g_previous','?GetInstance@CManager@NUISystem@@SIPAV12@XZ':'@Manager@0','?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ':'@Players@4','?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ':'@Player@4','?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z':'@RemoveMode@12','?PMainGameComponent@CMainGameComponent@@1PAV1@A':'_g_component'}
T('00625ed0','CTCQuickAccessMenu::GlobalUpdate','A quitting menu deletes its parts, empties the list of selected lists, leaves mode 0x24, empties both icon maps, plays the exit sound and shows the ability buttons; an active one quits when a region loads (status not 0 and not 9) or the quest screen is active.',
 '@UpdateRow@12',dict(UIN,**{'?PClass@*':'_g_gui','?SetSpecialAbilityButtonsAsDisplaying@CPlayerGui@@QAEX_N0@Z':'@Buttons@16','?_M_erase@*':'@EraseTree@12'}),UI+'''struct Tree { Node* head; unsigned long count; long less; };
struct Entry { long type; void* data; }; struct Thing { char a[0x20]; unsigned long bits[9]; Entry* first; Entry* last; Entry* room; char less, dirty; };
struct Menu { void* vft; Thing* thing; long flags; bool active; char p0[3]; void** first; void** last; void** room; bool quitting; char p1[3]; };
static Menu g_menu; static Thing g_thing; static char g_world[0x200], g_main[0x30], g_guiobject; static unsigned char g_bag[0x220], g_quest[0x10]; static long g_def[0x200 / 4]; static long g_root[2];
void* g_component = g_main; void* g_gui[2] = { &g_guiobject, 0 };
void* __fastcall Players(Menu* m) { WANT(m == &g_menu && !m->active && !m->quitting); return &g_players; }
void* __fastcall Player(void* m) { WANT(m == &g_players); return &g_player; }
void __fastcall RemoveMode(void* p, int, long mode) { WANT(p == &g_player); Say("mode", mode); }
void __fastcall Buttons(void* g, int, bool a, bool b) { WANT(g == &g_guiobject); Say("buttons", a * 2 + b); }
void __fastcall EraseTree(Tree* t, int, void* root) { WANT(root == &g_root[(unsigned char*)t != g_bag + 0x1fc]); Say("erase", (long)((unsigned char*)t - g_bag)); }
void __fastcall UpdateRow(Menu* self, int, bool paused);
}
static void** __fastcall MiscDef(Object* m, int, void** out) { WANT(m == &g_manager); ++g_def[1]; *out = g_def; return out; }
static void __fastcall Sound(Object* m, int, void* name, long times) { WANT(m == &g_manager && name == (char*)g_def + 0x1a8 && times == 1 && g_def[1] == 2); Say("sound", 0); }
static void __fastcall DefGone(void* d) { WANT(d == g_def); Say("gone", 0); }
static void Load(long status) { *(long*)(g_world + 0x104) = status; }
static const char* Run() { g_log[0] = 0; UpdateRow(&g_menu, 0, false); return g_log; }
static bool Quits(long status, bool known, bool quest) { Load(status); g_quest[0xc] = quest; if (known) g_thing.bits[7] |= 1u << 28; else g_thing.bits[7] = 0; g_menu.active = true; g_menu.quitting = false; WANT(Run()[0] == 0 && g_menu.active); return g_menu.quitting; }
int main()
{
    Setup(); static void* deftable[2] = { (void*)NotASlot, (void*)DefGone }; g_def[0] = (long)deftable; g_managertable[42] = (void*)MiscDef; g_managertable[40] = (void*)Sound;
    *(void**)(g_main + 0x24) = g_world; static Entry tc[2] = { { 0x11, g_bag }, { 0xfc, g_quest } }; g_thing.first = tc; g_thing.last = g_thing.room = tc + 2; g_thing.bits[0] = 1u << 17; g_menu.thing = &g_thing;
    Tree* items = (Tree*)(g_bag + 0x1fc); Tree* icons = (Tree*)(g_bag + 0x208); static Node top[2];
    for (int round = 0; round < 2; ++round) {
        g_head = g_previous = Fill(); g_menu.first = g_parts; g_menu.last = g_menu.room = g_parts + 3; g_menu.active = g_menu.quitting = true; g_def[1] = 1;
        items->head = &top[0]; icons->head = &top[1]; items->count = 3; icons->count = round ? 0 : 2; top[0].prev = (Node*)&g_root[0]; top[1].prev = (Node*)&g_root[1];
        WANT(strcmp(Run(), round ? "part0;part2;observers0;params0;child0;mode36;erase508;sound0;buttons1;" : "part0;part2;observers0;params0;child0;mode36;erase508;erase520;sound0;buttons1;") == 0);
        WANT(g_menu.first == g_parts && g_menu.last == g_parts && g_def[1] == 1 && items->count == 0 && icons->count == 0 && top[0].prev == 0 && (round || top[1].prev == 0) && ((void**)&top[0])[2] == &top[0] && ((void**)&top[0])[3] == &top[0]);
    }
    WANT(!Quits(0, true, false)); WANT(!Quits(9, true, false)); WANT(Quits(1, true, false)); WANT(Quits(8, true, false)); WANT(Quits(10, true, false)); WANT(Quits(0, true, true)); WANT(Quits(9, true, true));
    g_menu.active = false; g_menu.quitting = false; Load(1); g_quest[0xc] = 1; WANT(Run()[0] == 0 && !g_menu.quitting);
'''.replace('static Node top[2];','static struct Top { Node* a; Node* prev; void* left; void* right; } top[2];').replace('items->head = &top[0]; icons->head = &top[1];','items->head = (Node*)&top[0]; icons->head = (Node*)&top[1];').replace('((void**)&top[0])[2]','top[0].left').replace('((void**)&top[0])[3]','top[0].right'),crt=('_abort','_free','_memmove','_puts'))

T('0056be00','CTCBoastUI::GlobalUpdate','A quitting screen deletes its parts, empties the list of selected lists and leaves mode 0x20; a wanted one opens when it is allowed, or, when it is open, moves the camera to the thing named BoastingCamera unless the camera stands on a point already.',
 '@UpdateRow@12',dict(UIN,**{'??$GetDef@*':None,'??0CCharString@@QAE@ABV0@@Z':'@CopyText@12','??0CCharString@@QAE@PBDJ@Z':'@MakeText@16','??1CCharString@@QAE@XZ':'@DropText@4','??0CSnapToPoint@*':'@Snap@20','??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z':'@HasName@12','?Activate@CTCBoastUI@@QAEXXZ':'@Open@4',
  '?Get@CGameDefinitionManager@@SIAAV1@XZ':'@Defs@0','?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z':'@DefIndex@12','?PeekClassList@*':'@Classes@4','?PushCameraMode@*':'@Push@16'}),UI+'''struct Info { long count; void (__fastcall* gone)(void*); void* data; }; struct Counted { Object* data; Info* info; };
struct Screen { void* vft; void* thing; char p0[0x10]; bool active; char p1[3]; void** first; void** last; void** room; bool quitting, allowed, wanted, later; };
static Screen g_screen; static char g_main[0x30], g_world[0x80], g_camera[0xa0], g_tools, g_defs; static Object g_mode; static long g_type, g_def[2]; static int g_texts; static Node g_things; static char g_thing[3][0xa0]; static Node* g_list = &g_things; static bool g_known;
void* g_component = g_main;
void* __fastcall Players(Screen* s) { WANT(s == &g_screen && !s->active && !s->quitting && !s->wanted); return &g_players; }
void* __fastcall Player(void* m) { WANT(m == &g_players); return &g_player; }
void __fastcall RemoveMode(void* p, int, long mode) { WANT(p == &g_player); Say("mode", mode); }
const char** __fastcall MakeText(const char** s, int, const char* text, long length) { WANT(length == -1); *s = text; ++g_texts; return s; }
const char** __fastcall CopyText(const char** s, int, const char* const* from) { *s = *from; ++g_texts; return s; }
void __fastcall DropText(const char** s) { *s = 0; --g_texts; }
Node** __fastcall Classes(void* tools) { WANT(tools == &g_tools); return &g_list; }
bool __fastcall HasName(const char* const* filter, int, const char* thing) { WANT(strcmp(*filter, "BoastingCamera") == 0); return thing[0] == 'c'; }
void* __fastcall Defs() { return &g_defs; }
long __fastcall DefIndex(void* m, int, const char* const* name) { WANT(m == &g_defs && strcmp(*name, "CAMERA_MODE_MODE_NULL") == 0); return 77; }
bool __fastcall GetDef(void* m, int, long index, long** out) { WANT(m == &g_defs && index == 77 && *out == 0); if (!g_known) return false; *out = g_def; ++g_def[1]; return true; }
Object* __fastcall Snap(Object* self, int, void* camera, long* const* def, char* point) { WANT(camera == g_camera && *def == (g_known ? g_def : 0)); Say("point", (long)(point - g_thing[0]) / 0xa0); self->vft = g_mode.vft; return self; }
void __fastcall Push(void* camera, int, Counted mode) { WANT(camera == g_camera && mode.info->count == 2 && mode.data->vft == g_mode.vft && g_texts == 0); --mode.info->count; Say("push", 0); }
void __fastcall Open(Screen* s) { WANT(s == &g_screen); Say("open", 0); }
void __fastcall UpdateRow(Screen* self, int, bool paused);
}
class CCameraModeDef; template<class T> class CDefPointer; class CDefinitionManager { public: template<class T> bool GetDef(long index, CDefPointer<const T>* out) const; };
template<> bool CDefinitionManager::GetDef<CCameraModeDef>(long index, CDefPointer<const CCameraModeDef>* out) const { return ::GetDef((void*)this, 0, index, (long**)out); }
static void __fastcall ModeGone(void* m, int, int flag) { WANT(flag == 1); Say("modegone", 0); free(m); }
static long __fastcall ModeType(Object* m) { WANT(m == &g_mode); return g_type; }
static void __fastcall DefGone(void* d) { WANT(d == g_def); Say("defgone", 0); }
static const char* Run(bool active, bool quitting, bool allowed, bool wanted) { g_screen.active = active; g_screen.quitting = quitting; g_screen.allowed = allowed; g_screen.wanted = wanted; g_log[0] = 0; UpdateRow(&g_screen, 0, false); WANT(g_texts == 0); return g_log; }
int main()
{
    Setup(); static void* mode[3] = { (void*)ModeGone, (void*)NotASlot, (void*)ModeType }; g_mode.vft = mode; static void* deftable[2] = { (void*)NotASlot, (void*)DefGone }; g_def[0] = (long)deftable;
    *(void**)(g_main + 0x24) = g_world; *(void**)(g_world + 0x20) = &g_tools; *(void**)(g_world + 0x34) = g_camera; *(void**)(g_camera + 0x98) = &g_mode;
    static Node n[3]; for (int i = 0; i < 3; ++i) { n[i].data = g_thing[i]; n[i].next = i < 2 ? &n[i + 1] : &g_things; g_thing[i][0] = i ? 'c' : 'x'; g_thing[i][0x91] = 0x0c; } g_things.next = n;
    g_head = g_previous = Fill(); g_screen.first = g_parts; g_screen.last = g_screen.room = g_parts + 3;
    WANT(strcmp(Run(true, true, true, true), "part0;part2;observers0;params0;child0;mode32;") == 0); WANT(g_screen.last == g_parts && !g_screen.active && !g_screen.quitting && !g_screen.wanted && g_screen.allowed);
    WANT(Run(false, false, true, false)[0] == 0); WANT(Run(false, false, false, true)[0] == 0); WANT(strcmp(Run(false, false, true, true), "open0;") == 0);
    g_type = 2; WANT(Run(true, false, true, true)[0] == 0); g_type = 3; g_known = true; g_def[1] = 1;
    WANT(strcmp(Run(true, false, true, true), "point1;push0;modegone0;") == 0); WANT(g_def[1] == 1);
    g_def[1] = 0; WANT(strcmp(Run(true, false, false, true), "point1;push0;modegone0;defgone0;") == 0);
    g_known = false; WANT(strcmp(Run(true, false, false, true), "point1;push0;modegone0;") == 0);
    g_thing[1][0x91] = 0x2c; WANT(strcmp(Run(true, false, false, true), "point2;push0;modegone0;") == 0); g_thing[2][0] = 'x'; WANT(Run(true, false, false, true)[0] == 0);
''',crt=('??2@YAPAXI@Z','??3@YAXPAX@Z','_free','_memmove'))

# Rows that read UnitSet of an unnamed namespace (its symbol changes with the path): the test includes the row's source, as the tests of 005af64e and 00869020 do.
UNIT='''namespace { extern const C3DVector UnitSet[4] = { C3DVector(0,0,0), C3DVector(1,0,0), C3DVector(0,1,0), C3DVector(0,0,1) }; }
'''
OLDU='''extern const C3DVector UnitSet[4] = {
    C3DVector(0,0,0), C3DVector(1,0,0), C3DVector(0,1,0), C3DVector(0,0,1)
};
'''
def swap(t,*subs):
    for o,n in subs: assert t.count(o)==1,(o,t.count(o)); t=t.replace(o,n)
    return t
def cut(t,a,b): i=t.index(a); return t[:i]+t[t.index(b,i):]
RAWCAMERA=lambda n: 'static unsigned char cameraImage[0x400], worldImage[0x400]; CGameCameraManager& %s = *(CGameCameraManager*)cameraImage; *(void**)(cameraImage + 0x74) = worldImage;'%n
CTOR='CGameCameraManager::CGameCameraManager(const CWorld& world) : World(world) {}\n'
RAWOWNER='static unsigned char ownerImage[0x400]; NCameraModes::CBase& owner = *(NCameraModes::CBase*)ownerImage;'
t=head('008faf70'); i=t.index('#define FABLE_RETAIL_C3DVECTOR\n'); j=t.index(OLDU)
t='// Behaviour test of 0x008FAF70, which includes the source of the row (it reads a table of an unnamed namespace, whose symbol changes with the path).\n'+t[:i]+'#include "008faf70.cpp"\n'+UNIT+t[j+len(OLDU):]
t=cut(t,'CBase::~CBase() {}\n','void CTools::GetStandardThings')
write('008faf70',swap(t,('CWorld world; EvasionOwner owner; CGameCameraManager camera(world);',RAWOWNER+' '+RAWCAMERA('camera')),(CTOR,''),
    ('template<> void CPhysicsForceModelBase::UpdateScan(CPhysicsCollisionPointsObject& points, std::list<CPhysicsMeshObject>& meshes,','template<class T> void CPhysicsForceModelBase::UpdateScan(CPhysicsCollisionPointsObject& points, T& meshes,'),
    ('namespace std {\ntemplate<class Input,','namespace std {\ntemplate<class T, class A> template<class Predicate> void list<T, A>::remove_if(Predicate gone)\n{\n    for (iterator i = begin(); i != end(); ) { iterator at = i++; if (gone(*at)) erase(at); }\n}\ntemplate<class Input,')))
t=head('008fc050')
t=swap(t,('#define FABLE_SCAN_LINK_PRODUCTION\n','// Behaviour test of 0x008FC050, which includes the source of the row (it reads a table of an unnamed namespace, whose symbol changes with the path).\n#define FABLE_SCAN_LINK_PRODUCTION\n'),
    ('#include "engine/C3DVector.h"\n#include "engine/CMeshIntersectionData.h"\n','#include "008fc050.cpp"\n'),(OLDU,UNIT),('CWorld world; ScanOwner owner; CGameCameraManager manager(world);',RAWOWNER+' '+RAWCAMERA('manager')),(CTOR,''))
write('008fc050',cut(t,'namespace NCameraModes {\nCBase::~CBase() {}\n','static bool near(float a'))
re_('00aeaab0',('extern "C" const CMeshDataBank* g_GFPreMainMemoryUsed;\nconst CMeshDataBank* g_GFPreMainMemoryUsed = 0;\n\nnamespace NParticleEngine { const','namespace NParticleEngine { extern const CMeshDataBank* PMeshDataBank; const CMeshDataBank* PMeshDataBank = 0; const',1),
    ('    g_GFPreMainMemoryUsed = &bank;','    NParticleEngine::PMeshDataBank = &bank;',1))
WANTS='static int g_bad;\n#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\\n", __LINE__, #x); } } while (0)\n'
write('008faa80','''// Behaviour test of 0x008FAA80 NCameraModes::CPhysicsForceModelBase::DoCreatureEvasion, which includes the source of the row (it reads a table of an unnamed
// namespace, whose symbol changes with the path): the thing the camera looks at pushes the camera away. Its point (focal X and Y at the camera's height) gives
// 50 / distance at the camera and a tenth of a unit along each axis; the answer is ten times each difference. Images at retail offsets: model LinkedState
// +0x04, Owner +0xA4, thing +0x64 appearance.
#include "008faa80.cpp"
#include <stdio.h>
#include <math.h>
#include <string.h>
'''+UNIT+WANTS+'''static unsigned char g_model[0x100], g_state[0x80], g_owner[0x80], g_thing[0x200], g_look[0x80];
static C3DVector g_focal(0, 0, 0); static int g_asked, g_focals;
namespace NCameraModes { const CThingGameObject* CBase::GetObservedThing() const { ++g_asked; WANT((const void*)this == g_owner); return (const CThingGameObject*)g_thing; } }
C3DVector NGraphicAppearance::CTCGraphicAppearance::GetCameraFocalPos(float at) const { ++g_focals; WANT((const void*)this == g_look && at == 1.0f); return g_focal; }
static double At(const C3DVector& p, int axis, const C3DVector& c)
{
    double x = p.X + (axis == 1 ? 0.1 : 0) - c.X, y = p.Y + (axis == 2 ? 0.1 : 0) - c.Y, z = p.Z + (axis == 3 ? 0.1 : 0) - c.Z; return 50.0 / sqrt(x * x + y * y + z * z);
}
static void Run(const C3DVector& camera, const C3DVector& focal)
{
    memset(g_model, 0x33, sizeof g_model); *(void**)(g_model + 4) = g_state; *(void**)(g_model + 0xa4) = g_owner; *(void**)(g_thing + 0x64) = g_look;
    memcpy(g_state, &camera, 12); g_focal = focal; g_asked = g_focals = 0;
    NCameraModes::CPhysicsForceModelBase* model = (NCameraModes::CPhysicsForceModelBase*)g_model;
    C3DVector push = model->NCameraModes::CPhysicsForceModelBase::DoCreatureEvasion();
    C3DVector point(focal.X, focal.Y, camera.Z); const float got[3] = { push.X, push.Y, push.Z };
    for (int i = 0; i < 3; ++i) { double want = 10 * (At(camera, i + 1, point) - At(camera, 0, point)); WANT(fabs(got[i] - want) <= 1e-3 * (fabs(want) + 1)); }
    WANT(g_asked == 1 && g_focals == 1);
}
int main()
{
    Run(C3DVector(10, 20, 5), C3DVector(13, 24, 50)); Run(C3DVector(-3, 2, 1), C3DVector(-1, -4, -7)); Run(C3DVector(0, 0, 0), C3DVector(2, 0, 0)); Run(C3DVector(1, 1, 9), C3DVector(1, -2, 9));
'''+END('008faa80'))
write('008fc430','''// Behaviour test of 0x008FC430 NCameraModes::CPhysicsForceModelBase::UpdateScan<const CWorldMap>, which includes the source of the row (it reads a table of an
// unnamed namespace, whose symbol changes with the path): per frame, each latitude from StartTheta to a half whose ring is due (frame % (density / count) == 0,
// count = density * (1 - 14.3 (theta - 1/4)^2)) loses its oldest point when it is full and gets the point of this frame at the end; a latitude without a ring
// goes to the last ring.
#include "008fc430.cpp"
#include <stdio.h>
#include <math.h>
#include <string.h>
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
'''+UNIT+WANTS+'''static long g_frame, g_frames;
long FABLE_FASTCALL CWorld::GetFrame() { ++g_frames; return g_frame; }
namespace NCameraModes {
CPhysicsCollisionPointsObject::CPhysicsCollisionPointsObject(long density, float start, float delta, long r, long g, long b)
    : ScanDensity(density), StartTheta(start), DeltaTheta(delta), DebugGraphicsRed(r), DebugGraphicsGreen(g), DebugGraphicsBlue(b) {}
class Probe : public CPhysicsForceModelBase { public: using CPhysicsForceModelBase::UpdateScan; };
}
static unsigned char g_model[0x200], g_map[16];
static const double TWOPI = 6.2831854820251465;
static long Quota(float theta, long density) { double d = (double)theta - 0.25; return (long)((1.0 - 14.300000190734863 * d * d) * density); }
static bool Near(const C3DVector& a, const C3DVector& b) { return fabs(a.X - b.X) < 2e-5 && fabs(a.Y - b.Y) < 2e-5 && fabs(a.Z - b.Z) < 2e-5; }
static C3DVector Old(int ring, int n) { return C3DVector((float)(100 + ring), (float)n, 2); }
typedef std::pair<float, std::list<C3DVector> > Ring;
static void Run(long frame, long density, float radius, int fill, int rings)   // rings: 5 = each latitude has its own, 1 = only one, at a latitude that never comes
{
    NCameraModes::CPhysicsCollisionPointsObject points(density, 0, 0.125f, 1, 2, 3); const C3DVector centre(4, -2, 0.375f);
    int had[5], now[5], lost[5] = { 0 }, more[5] = { 0 }; C3DVector added[5][5]; int b;
    for (b = 0; b < rings; ++b) {
        Ring ring; ring.first = rings == 5 ? b * 0.125f : 7.0f; points.SmartPointList.push_back(ring); std::list<Ring>::iterator at = points.SmartPointList.end(); --at;
        had[b] = now[b] = (int)Quota(b * 0.125f, density) + fill; for (int n = 0; n < had[b]; ++n) at->second.push_back(Old(b, n));
    }
    for (b = 0; b < 5; ++b) {
        float theta = b * 0.125f; long quota = Quota(theta, density); if ((unsigned long)frame % (density / quota)) continue;
        int to = rings == 5 ? b : 0; if (now[to] == quota) { ++lost[to]; --now[to]; }
        double turn = (double)((unsigned long)frame % density) / density * TWOPI, up = theta * TWOPI;
        added[to][more[to]++] = C3DVector((float)(centre.X + radius * sin(turn) * sin(up)), (float)(centre.Y + radius * cos(turn) * sin(up)), (float)(centre.Z + radius * cos(up))); ++now[to];
    }
    memset(g_model, 0x33, sizeof g_model); g_frame = frame; g_frames = 0; NCameraModes::Probe* model = (NCameraModes::Probe*)g_model;
    model->UpdateScan(points, *(const CWorldMap*)g_map, centre, 9, radius);
    WANT(g_frames == 1 && *(long*)(g_model + 0x9c) == frame);
    b = 0;
    for (std::list<Ring>::iterator r = points.SmartPointList.begin(); r != points.SmartPointList.end(); ++r, ++b) {
        int n = 0, old = had[b] - lost[b]; WANT((int)r->second.size() == now[b]); if ((int)r->second.size() != now[b]) return;
        for (std::list<C3DVector>::iterator p = r->second.begin(); p != r->second.end(); ++p, ++n) WANT(Near(*p, n < old ? Old(b, n + lost[b]) : added[b][n - old]));
    }
    WANT(b == rings);
}
int main()
{
    const long frames[] = { 0, 1, 2, 7, 16, 31, 1000003 }; const float radii[] = { 0, -3, 2.5f };
    for (int f = 0; f < 7; ++f) for (long d = 16; d <= 32; d += 16) for (int r = 0; r < 3; ++r) for (int fill = -1; fill <= 1; ++fill) { Run(frames[f], d, radii[r], fill, 5); Run(frames[f], d, radii[r], fill, 1); }
'''+END('008fc430'))
T('0096a7a0','CAIStateGroup_WhisperRetreat::IsRunnableLeaf','A new hit is stamped with the frame and counted; when the count reaches the number of the battle definition the count starts again, the arena centre becomes the first live thing with the script name "WhisperArenaCentre" (none when there is none) and the answer is yes. The definition is given back on both ways.',
 '@RetreatRow@4',{'??0CBaseIntelligentPointer@@QAE@XZ':'@NewPointer@4','??0CCharString@@QAE@ABV0@@Z':'@CopyText@12','??0CCharString@@QAE@PBDJ@Z':'@MakeText@16','??1CBaseIntelligentPointer@@UAE@XZ':'@DropPointer@4','??1CCharString@@QAE@XZ':'@DropText@4',
  '??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z':'@HasName@12','??_G*':'_Never','?FindHitEvent@*':'@FindHit@4','?GetFrame@CWorld@@SIJXZ':'@Frame@0','?GetPDefFromGlobalIndex@*':'@DefOf@16','?GetPItem@*':'@Item@4','?GetWorld@*':'@World@4',
  '?PeekClassList@*':'@Classes@4','?PeekThingSearchTools@*':'@Tools@4','?SetPItem@*':'@SetItem@12'},
'''struct Pointer { const void* table; void* item; }; struct Node { Node* next; Node* prev; unsigned char* data; }; struct Def { void** table; long users; char rest[0x3c - 8]; long hits; };
struct Group { void* table; void** brain; char p0[0x1c - 8]; Pointer centre; char ranged[4]; long hits; long frame; };
extern "C" int __fastcall RetreatRow(Group* self);
static Group g_group; static void* g_brain[8]; static void* g_creature[0x20]; static void* g_base[8]; static void* g_basetable[16]; static void* g_deftable[2]; static Def g_def; static long g_info[2] = { 31, 0 };
static unsigned char g_thing[3][0x100]; static Node g_end; static Node* g_list = &g_end; static char g_world, g_tools, g_manager; static bool g_hit; static long g_now; static int g_texts, g_pointers, g_gone;
extern "C" {
void Never() { WANT(!"called"); }
bool __fastcall FindHit(Group* s) { WANT(s == &g_group); return g_hit; }
void* __fastcall World(Group* s) { WANT(s == &g_group); return &g_world; }
long __fastcall Frame() { return g_now; }
void* __fastcall Tools(Group* s) { WANT(s == &g_group && s->hits == 0); return &g_tools; }
Node** __fastcall Classes(void* tools) { WANT(tools == &g_tools); return &g_list; }
const char** __fastcall MakeText(const char** s, int, const char* text, long length) { WANT(length == -1); *s = text; ++g_texts; return s; }
const char** __fastcall CopyText(const char** s, int, const char* const* from) { *s = *from; ++g_texts; return s; }
void __fastcall DropText(const char** s) { *s = 0; --g_texts; }
bool __fastcall HasName(const char* const* filter, int, const unsigned char* thing) { WANT(strcmp(*filter, "WhisperArenaCentre") == 0); return thing[0] == 'c'; }
Def** __fastcall DefOf(void* manager, int, Def** out, long index) { WANT(manager == &g_manager && index == 31); *out = &g_def; ++g_def.users; return out; }
Pointer* __fastcall NewPointer(Pointer* p) { p->table = 0; p->item = 0; ++g_pointers; return p; }
void __fastcall DropPointer(Pointer* p) { p->item = 0; --g_pointers; }
void* __fastcall Item(const Pointer* p) { return p->item; }
void __fastcall SetItem(Pointer* p, int, void* item) { p->item = item; }
}
static const long* __fastcall SubDef(void* self, int, const char* const* name) { WANT(self == g_base && strcmp(*name, "CWhisperBattleDef") == 0); return g_info; }
static void __fastcall DefGone(Def* d) { WANT(d == &g_def); ++g_gone; }
static bool Run(bool hit, long hits, long needed)
{
    g_hit = hit; ++g_now; g_def.users = 1; g_def.hits = needed; g_group.hits = hits; g_group.frame = -5; g_group.centre.item = (void*)7; bool yes = (RetreatRow(&g_group) & 0xff) != 0;
    WANT(g_def.users == 1 && g_texts == 0 && g_pointers == 0 && g_gone == 0); WANT(g_group.frame == (hit ? g_now : -5)); return yes;
}
int main()
{
    g_basetable[14] = (void*)SubDef; g_base[0] = g_basetable; g_base[7] = &g_manager; g_creature[0x1c] = g_base; g_brain[6] = g_creature; g_group.brain = g_brain; g_deftable[0] = (void*)Never; g_deftable[1] = (void*)DefGone; g_def.table = g_deftable;
    static Node n[3]; for (int i = 0; i < 3; ++i) { n[i].data = g_thing[i]; n[i].next = i < 2 ? &n[i + 1] : &g_end; g_thing[i][0] = i ? 'c' : 'x'; g_thing[i][0x91] = 0x0c; } g_end.next = n;
    WANT(!Run(false, 9, 1) && g_group.hits == 9 && g_group.centre.item == (void*)7); WANT(!Run(true, 1, 3) && g_group.hits == 2 && g_group.centre.item == (void*)7);
    WANT(Run(true, 2, 3) && g_group.hits == 0 && g_group.centre.item == g_thing[1]); WANT(Run(true, 5, 3) && g_group.hits == 0);
    g_thing[1][0x91] = 0x2c; WANT(Run(true, 2, 3) && g_group.centre.item == g_thing[2]); g_thing[2][0] = 'x'; WANT(Run(true, 2, 3) && g_group.centre.item == 0);
''',crt=('??3@YAXPAX@Z',))
