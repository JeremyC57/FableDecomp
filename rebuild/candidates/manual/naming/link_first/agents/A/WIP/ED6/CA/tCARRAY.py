"""tCARRAY.py DIR : tests of C_CARRAY_1 in DIR/rebuild/tests: HEAD's model test whole, in a namespace of its own, and behind it the lists of lists on the row's object (DIR/on/obj only names the outside calls)"""
import os,sys,re
S=os.environ['S']; X=open(S+'/keep/ED6/e/tLEFT1.py').read(); i=X.index("# ---- the profile manager's display modes"); exec(X[:i].replace("P='w/LEFT1'","P=%r"%sys.argv[1]))
RAND='static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }\n'
VV='?$vector@V?$CArray@J@@V?$allocator@V?$CArray@J@@@std@@@std@@'
BIND={'??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z':'@Assign@12','?_M_clear@'+VV+'IAEXXZ':'@Clear@4','?erase@'+VV+'QAEPAV?$CArray@J@@PAV3@0@Z':'@Erase@16'}
CALL={'@Resize@16':'?resize@'+VV+'QAEXIABV?$CArray@J@@@Z','@Insert@20':'?_M_fill_insert@'+VV+'QAEXPAV?$CArray@J@@IABV3@@Z'}
MODEL='''// The model's lists have an allocator type of their own, so that no function of them has the name of one in the row's object.
template<class T> struct ModelAllocator : std::allocator<T> {
    template<class U> struct rebind { typedef ModelAllocator<U> other; };
    ModelAllocator() {} template<class U> ModelAllocator(const ModelAllocator<U>&) {}
};
typedef std::vector<long, ModelAllocator<long> > ModelLongs;
'''
LISTS='''// ---- The lists of lists (vector<CArray<long> >) in the row's object: resize and _M_fill_insert, which the row reaches through resize.
struct Longs { long *start, *finish, *room; }; struct Lists { Longs *start, *finish, *room; };
static bool Make(Longs* a, int id) { int n = id % 4; a->start = n ? (long*)malloc(4 * n + 8) : 0; a->finish = a->start + n; a->room = n ? a->start + n + 2 : 0; for (int j = 0; j < n; ++j) a->start[j] = id * 16 + j; return true; }
static bool Is(const Longs& a, int id) { int n = id % 4; if (a.finish - a.start != n || a.room < a.finish) return false; for (int j = 0; j < n; ++j) if (a.start[j] != id * 16 + j) return false; return true; }
static int Block(const void* p) { int k = 0; while (k < g_count && !(g_blocks[k].live && g_blocks[k].at == (const char*)p)) ++k; return k; }
// The three functions of other rows that the lists call, as their homes do it: operator= 0x00454886, erase 0x00AF7910, _M_clear 0x00AFE6B0.
extern "C" Longs* __fastcall Assign(Longs* self, int, const Longs* from)
{
    if (self == from) return self; int n = from->finish - from->start;
    if (n > self->room - self->start) { long* p = (long*)malloc(4 * n); free(self->start); self->start = p; self->room = p + n; }
    memmove(self->start, from->start, 4 * n); self->finish = self->start + n; return self;
}
extern "C" Longs* __fastcall Erase(Lists* self, int, Longs* first, Longs* last)
{
    Longs *to = first, *at = last; for (; at != self->finish; ++at, ++to) Assign(to, 0, at); for (at = to; at != self->finish; ++at) free(at->start); self->finish = to; return first;
}
extern "C" void __fastcall Clear(Lists* self) { for (Longs* at = self->start; at != self->finish; ++at) free(at->start); free(self->start); }
extern "C" void __fastcall Resize(Lists* self, int, unsigned int size, const Longs* value);
extern "C" void __fastcall Insert(Lists* self, int, Longs* at, unsigned int count, const Longs* value);
static int g_ids[32], g_next;
static void Start(Lists* v, int n, int spare)
{
    v->start = n + spare ? (Longs*)malloc(12 * (n + spare)) : 0; v->finish = v->start + n; v->room = v->finish + spare;
    for (int i = 0; i < n; ++i) { g_ids[i] = g_next++; Make(v->start + i, g_ids[i]); }
}
// n lists with the numbers in g_ids; every filled list and the outer one have a live block to themselves and nothing else is live but the value's.
static bool Right(const Lists& v, int n, const Longs& value, int id)
{
    if (v.finish - v.start != n || v.room < v.finish || !Is(value, id)) return false; int blocks = (v.start != 0) + (value.start != 0), i, j;
    if (v.start && Block(v.start) == g_count) return false; if (value.start && Block(value.start) == g_count) return false;
    for (i = 0; i < n; ++i) {
        const Longs& a = v.start[i]; if (!Is(a, g_ids[i])) return false; if (!a.start) continue; ++blocks; if (Block(a.start) == g_count || a.start == value.start) return false;
        for (j = 0; j < i; ++j) if (v.start[j].start == a.start) return false;
    }
    return g_wrong == 0 && Live() == blocks;
}
// A write into one list shows in no other.
static bool Apart(const Lists& v, int n)
{
    for (int i = 0; i < n; ++i) { Longs& a = v.start[i]; if (a.start == a.finish) continue; long was = *a.start; *a.start = -1; for (int j = 0; j < n; ++j) if (j != i && !Is(v.start[j], g_ids[j])) return false; *a.start = was; }
    return true;
}
static int g_case[4];                                                        // wrong results: smaller, larger, insert with room, insert without
static void Check(int kind, bool right) { if (!right) ++g_case[kind]; }
static void ListsOfLists()
{
    for (int round = 0; round < 3000; ++round) {
        NewHeap(); g_next = 1 + Random(50); Lists v; Longs value; int n = Random(8), spare = Random(6), i; Start(&v, n, spare); int id = 1000 + Random(8); Make(&value, id);
        if (round & 1) {
            int size = Random(12), smaller = size < n; Resize(&v, 0, size, &value); for (i = n; i < size; ++i) g_ids[i] = id; Check(!smaller, Right(v, size, value, id) && Apart(v, size));
        } else {
            int count = 1 + Random(5), at = Random(n + 1), room = count <= spare; Insert(&v, 0, v.start + at, count, &value);
            for (i = n - 1; i >= at; --i) g_ids[i + count] = g_ids[i]; for (i = 0; i < count; ++i) g_ids[at + i] = id; Check(room ? 2 : 3, Right(v, n + count, value, id) && Apart(v, n + count));
        }
    }
    WANT(g_case[0] == 0); WANT(g_case[1] == 0); WANT(g_case[2] == 0); WANT(g_case[3] == 0);
    if (g_bad) printf("wrong results of 3000: smaller %d, larger %d, insert with room %d, insert without %d\\n", g_case[0], g_case[1], g_case[2], g_case[3]);
}
'''
for a in open(P+'/rows').read().split():
    t=head(a); pas=ent[a]['PassPattern']; U=[s for s in undefined(P+'/on/obj/%s.obj'%a) if s not in CRT and '?A0x' not in s and s not in BIND]
    inc=re.findall(r'(?m)^#include <.*>$',t); k=t.index('#include'); lead,t=t[:k],t[k:]; alg='#include <algorithm>'
    t=re.sub(r'(?m)^#include <(?!algorithm).*>\n','',t); m=re.search(r'(?ms)^#if defined\(_MSC_VER\)\nnamespace std .*?^#endif\n',t); std=''
    if m: std=m.group(0); t=t.replace(std,'')
    assert alg not in t and '#include' not in t,a
    c=t.count('std::vector<std::vector<long> >'); assert c==1,(a,c); t=t.replace('std::vector<std::vector<long> >','std::vector<ModelLongs>')
    c=len(re.findall(r'\bint main\(\)',t)); assert c==1; t=re.sub(r'\bint main\(\)','static int Main()',t)
    o=t
    for x,y in (('puts("%s");return 0;'%pas,'return 0;'),('    printf("%s\\n");\n'%pas,''),('printf(g_fail ? "%s_TEST FAIL\\n" : "%s\\n");'%(a,pas),'if (g_fail) printf("%s_TEST FAIL\\n");'%a)): t=t.replace(x,y)
    assert t!=o and pas not in t,a
    L=['#pragma comment(linker, "/alternatename:%s=%s")'%(s,'_Never') for s in sorted(U)]+['#pragma comment(linker, "/alternatename:%s=%s")'%x for x in [*BIND.items(),*CALL.items()]]
    H=''.join('#include <%s>\n'%h for h in ('stdlib.h','string.h') if '#include <%s>'%h not in inc)
    b=lead.rstrip('\n')+"\n// Links the row's object: behind the model, the lists of lists that the row grows are resized and inserted into there, and no two of them may share memory.\n"
    b+='\n'.join(x for x in inc if x!=alg)+'\n'+H+std+'\n'.join(L)+'\n'+WANT+NEVER+HEAP.replace('g_first[65536]','g_first[1 << 21]')+'void* operator new(size_t size) { return malloc(size); }\nvoid operator delete(void* p) { free(p); }\n'+RAND+MODEL+'namespace model {\n'+t.rstrip('\n')+'\n}\n'+LISTS
    b+='int main()\n{\n    if (model::Main()) return 1;\n    ListsOfLists();\n'+END(a); write(a,b); print(a,len(U),'outside calls bound to Never')
