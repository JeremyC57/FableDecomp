"""tA2.py : own-object tests of the 06A rows that moved to the shared headers. The row and its callees are bound by their linker names (names read from the row's object w/06A/on/obj)."""
import sys,os,re,glob,struct; sys.path.insert(0,'.')
from base import *
def ext(a):
    b=open('w/06A/on/obj/%s.obj'%a,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; U=[]
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; n=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0')
        if struct.unpack_from('<h',b,o+12)[0]==0 and b[o+16]==2: U.append(n.decode('latin1'))
        i+=1+b[o+17]
    return U
def leaf(a):
    p,=glob.glob('w/06A/rebuild/src/compiled/*/*/*%s.cpp'%a); return re.search(r'^// Leaf: (\S+)',open(p,encoding='latin1').read(),re.M).group(1)
HEAP='''static void* g_freed[64]; static int g_frees;
extern "C" void __cdecl free(void* p) { if (g_frees < 64) g_freed[g_frees] = p; ++g_frees; }   // the program's only free: it records and keeps the block
static int Freed(const void* p) { int n = 0; for (int i = 0; i < g_frees && i < 64; ++i) if (g_freed[i] == p) ++n; return n; }
'''
CH='#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\\n", g_case, __LINE__); return 1; }\nstatic int g_case;\n'
def T(a,what,own,stubs,body,main,inc='',ownstub='@row@'):
    U=ext(a); L=[]
    for k,s in stubs.items():
        if s is None: U=[u for u in U if not u.startswith(k)]; continue
        m=[u for u in U if u.startswith(k)]; assert len(m)==1,(a,k,m); L.append('#pragma comment(linker, "/alternatename:%s=%s")'%(m[0],s)); U.remove(m[0])
    rest=[u for u in U if u not in('_free','_malloc','__fltused','___security_cookie','@__security_check_cookie@4')]; assert not rest,(a,rest)
    L.append('#pragma comment(linker, "/alternatename:%s=%s")'%(own,leaf(a)))
    x="// Behaviour test for 0x%s %s: links the row's object; the row and its callees are bound by their linker names.\n"%(a.upper(),what)
    x+='\n'.join(L)+'\n#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n'+inc+CH+body+'\nint main()\n{\n'+main+'    puts("%s");\n    return 0;\n}\n'%ent[a]['PassPattern'].replace('\\','')
    q='w/06A/rebuild/tests/'+ent[a]['TestSource']; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',newline='').write(x)
# ---- deque storage
for a,e in (('0043fdc0','CSubtitleRenderer::CSetTextInfo'),('0043fe80','pair<CCharString,long>')):
    T(a,'~_Deque_base<%s>: frees the nodes from the start node to the finish node, then the map'%e,'@row@4',{},HEAP+'extern "C" void __fastcall row(void** deque);\n','''    for (int s = 0; s < 8; ++s) for (int f = s; f < 8; ++f) {
        ++g_case;
        void* nodes[8]; void** map = (void**)malloc(sizeof nodes); for (int i = 0; i < 8; ++i) map[i] = nodes[i] = malloc(40 + i);
        void* d[12]; for (int k = 0; k < 12; ++k) d[k] = (void*)(0x1000 + k); d[3] = map + s; d[7] = map + f; d[8] = map;
        g_frees = 0; row(d);
        CHECK(g_frees == f - s + 2 && g_freed[g_frees - 1] == map);
        for (int n = 0; n < 8; ++n) CHECK(Freed(nodes[n]) == (n >= s && n <= f) && map[n] == nodes[n]);
        for (int m = 0; m < 12; ++m) CHECK(m == 3 || m == 7 || m == 8 || d[m] == (void*)(0x1000 + m));
    }
    void* node = malloc(16); void* map1[1] = { node }; void* e[9]; memset(e, 0, sizeof e); e[3] = e[7] = map1;   // no map: nothing is freed
    g_frees = 0; row(e); CHECK(g_frees == 0);
''',inc='#include <malloc.h>\n')
# ---- vectors read from a stream
def vec(a,ty,size,fill,elem_stub,elem_body,elem_check):
    st={'?ReadWithSrc':'@overflow@16','?resize@':'@resize@16'}; st.update(elem_stub)
    T(a,'GFSerialiseVectorBinaryIn<%s>'%ty,'@row@8',st,'''struct Stream { void* vptr; long position, sourceLength; const unsigned char* chunk; long chunkPosition, chunkLength; void* source; };
struct Vec { unsigned char* first; unsigned char* last; unsigned char* end; };
static unsigned char g_buf[64]; static Vec* g_vec; static Stream* g_stream; static int g_resizes, g_over, g_elems, g_bad; static unsigned g_n; static long g_overcount;
extern "C" void __fastcall row(Stream* stream, Vec* out);
extern "C" void __fastcall overflow(Stream* t, void*, unsigned char* to, long size) { ++g_over; if (t != g_stream || size != 4 || g_resizes) ++g_bad; else memcpy(to, &g_overcount, 4); }
extern "C" void __fastcall resize(Vec* t, void*, unsigned n, const long* x) { ++g_resizes; g_n = n; if (t != g_vec) ++g_bad; %s t->first = g_buf; t->last = g_buf + n * %d; t->end = g_buf + sizeof g_buf; }
%s'''%(fill,size,elem_body),'''    for (int over = 0; over < 2; ++over) for (int n = 0; n <= 6; ++n) for (int base = 0; base < 2; ++base) {
        ++g_case;
        unsigned char data[8]; memset(data, 0x77, sizeof data); long count = n; memcpy(data, &count, 4); g_overcount = n;
        Stream s = { (void*)1, base ? 0x7ffffffb : 100, 900, data, 55, over ? 3 : base ? 4 : 8, (void*)2 }, was = s; Vec v = { 0, 0, 0 };
        g_vec = &v; g_stream = &s; g_resizes = g_over = g_elems = g_bad = 0; memset(g_buf, 0xEE, sizeof g_buf);
        row(&s, &v);
        CHECK(g_bad == 0 && g_resizes == 1 && g_n == (unsigned)n && g_over == over && g_elems == n);
        if (!over) { was.position += 4; was.chunk += 4; was.chunkLength -= 4; }
        CHECK(memcmp(&s, &was, sizeof s) == 0);
        CHECK(v.first == g_buf && v.last == g_buf + n * %d);
        for (int i = 0; i < 64 / %d; ++i) { const long* e = (const long*)(g_buf + i * %d); if (i < n) { CHECK(%s); } else CHECK(e[0] == (long)0xEEEEEEEE); }
    }
'''%(size,size,size,elem_check))
vec('00465852','CDefString',4,'if (*x != -1) ++g_bad;',{'?TransferBinaryIn@CDefString':'@element@12'},
    'extern "C" void __fastcall element(long* t, void*, Stream* s) { if (s != g_stream || (unsigned char*)t != g_buf + 4 * g_elems || g_resizes != 1) ++g_bad; *t = 500 + g_elems++; }\n','e[0] == 500 + i')
vec('00468f15','CRGBColour',4,'',{'?ReadColour@':'@element@12'},
    'extern "C" long* __fastcall element(Stream* t, void*, long* result) { if (t != g_stream || g_resizes != 1) ++g_bad; *result = 0x01020300 + g_elems++; return result; }\n','e[0] == 0x01020300 + i')
vec('0046c31c','CObjectFamilyEntry',8,'if (x[0] != 0 || x[1] != 0) ++g_bad;',{'?TransferBinaryIn@':'@element@16'},
    'extern "C" void __fastcall element(void*, void*, Stream* s, long* out) { if (s != g_stream || (unsigned char*)out != g_buf + 8 * g_elems || g_resizes != 1) ++g_bad; out[0] = 500 + g_elems; out[1] = 900 + g_elems++; }\n','e[0] == 500 + i && e[1] == 900 + i')
# ---- push_back
def push(a,ty,size,stubs,copy,xs,ok):
    st={'?_M_insert_overflow':'@overflow@28'}; st.update(stubs)
    T(a,'vector<%s>::push_back'%ty,'@row@12',st,'''struct Vec { unsigned char* first; unsigned char* last; unsigned char* end; };
static Vec* g_vec; static const void* g_x; static int g_over, g_bad, g_copies;
extern "C" void __fastcall row(Vec* t, void*, const void* x);
extern "C" void __fastcall overflow(Vec* t, void*, void* pos, const void* x, const void* tag, unsigned n, unsigned char at_end) { ++g_over; if (t != g_vec || pos != t->last || x != g_x || !tag || n != 1 || at_end != 1) ++g_bad; }
'''+copy,'''    unsigned char buf[%d * 5]; long x[4] = { %s };
    for (int room = 0; room < 5; ++room) for (int used = 0; used <= room; ++used) {
        ++g_case; memset(buf, 0xEE, sizeof buf);
        Vec v = { buf, buf + used * %d, buf + room * %d }; g_vec = &v; g_x = x; g_over = g_bad = g_copies = 0;
        row(&v, 0, x);
        CHECK(g_bad == 0 && g_over == (used == room) && v.first == buf && v.end == buf + room * %d && v.last == buf + (used + (used != room)) * %d);
        for (int i = 0; i < 5; ++i) { const long* e = (const long*)(buf + i * %d); if (i == used && used != room) { CHECK(%s); } else for (int b = 0; b < %d; ++b) CHECK(((const unsigned char*)e)[b] == 0xEE); }
    }
    Vec z = { 0, 0, buf }; g_vec = &z; g_over = g_bad = 0; memset(buf, 0xEE, sizeof buf); row(&z, 0, x);   // a null end pointer: nothing is built, the end still moves
    CHECK(g_over == 0 && z.first == 0 && z.last == (unsigned char*)%d && z.end == buf && buf[0] == 0xEE);
'''%(size,xs,size,size,size,size,size,ok,size,size))
push('0047c420','CHeroLogBook::CQuestObjectiveDesc',12,{'??0CCharString@@QAE@ABV0@@Z':'@copy_string@12'},
     'extern "C" void* __fastcall copy_string(long* t, void*, const long* from) { ++g_copies; if (from != (const long*)g_x + 1) ++g_bad; *t = *from + 1; return t; }\n','71, 72, 1, 0','g_copies == 1 && e[0] == 71 && e[1] == 73 && ((const unsigned char*)e)[8] == 1')
push('0066eda6','const NHeroInformationScreens::CBase*',4,{},'','0x12345678, 0, 0, 0','e[0] == 0x12345678')
# ---- the signature tree
NODE='''struct Node { long color; Node* parent; Node* left; Node* right; long key; unsigned char value; unsigned char pad[3]; };
struct Tree { Node* header; unsigned count; };
struct Pair { long key; unsigned char value; unsigned char pad[3]; };
static int g_bad;
'''
CW='extern "C" long* __fastcall copy_wide(long* t, void*, const long* from) { ++g_copies; g_from = from; *t = *from; return t; }\n'
T('00485a46','_Rb_tree<CWideString, pair<const CWideString,bool>>::_M_create_node','@row@12',{'??0CWideString@@QAE@ABV0@@Z':'@copy_wide@12'},NODE+'static int g_copies; static const void* g_from;\n'+CW+'extern "C" Node* __fastcall row(void* t, void*, const Pair* v);\n','''    for (int i = 0; i < 64; ++i) {
        ++g_case; Pair v; v.key = i * 7919; v.value = (unsigned char)(i & 1); Tree t = { (Node*)3, 9 }; g_copies = 0;
        Node* n = row(&t, 0, &v);
        CHECK(n && _msize(n) == 0x18 && g_copies == 1 && g_from == &v.key && n->key == v.key && n->value == v.value && t.header == (Node*)3 && t.count == 9);
        free(n);
    }
''',inc='#include <malloc.h>\n')
LESS='extern "C" bool __fastcall less(const long* t, void*, const long* other) { return *t < *other; }\n'
T('00485bf0','_Rb_tree<CWideString, pair<const CWideString,bool>>::_M_insert','@row@28',{'??MCWideString':'@less@12','??0CWideString@@QAE@ABV0@@Z':'@copy_wide@12','?_Rebalance':'_rebalance'},NODE+'static int g_copies, g_rebalances; static const void* g_from; static Node* g_node; static Node** g_root; static Node g_seen;\n'+CW+LESS+'''extern "C" void __cdecl rebalance(Node* n, Node** root) { ++g_rebalances; g_node = n; g_root = root; g_seen = *n; }
extern "C" Node** __fastcall row(Tree* t, void*, Node** result, Node* x, Node* y, const Pair* v, Node* w);
''','''    for (int at_header = 0; at_header < 2; ++at_header) for (int x = 0; x < 2; ++x) for (int w = 0; w < 2; ++w) for (int key = 4; key <= 6; ++key) for (int ends = 0; ends < 4; ++ends) {
        ++g_case;
        Node other, header, parent; memset(&other, 0x11, sizeof other); memset(&header, 0x22, sizeof header); memset(&parent, 0x33, sizeof parent); parent.key = 5;
        header.parent = &parent; header.left = ends & 1 ? &parent : &other; header.right = ends & 2 ? &parent : &other;
        Tree t = { &header, 40 }; Pair v; v.key = key; v.value = (unsigned char)(ends & 1); Node* y = at_header ? &header : &parent;
        Node h = header, p = parent, o = other; Node* result = 0; g_copies = g_rebalances = 0;
        Node** r = row(&t, 0, &result, x ? &other : 0, y, &v, w ? &other : 0);
        Node* n = result; CHECK(r == &result && n && n != &other && t.header == &header && t.count == 41);
        CHECK(n->key == key && n->value == v.value && g_copies == 1 && g_from == &v.key && g_rebalances == 1 && g_node == n && g_root == &header.parent);
        CHECK(g_seen.parent == y && g_seen.left == 0 && g_seen.right == 0);
        bool left = at_header || (!w && (x || key < 5));
        if (at_header) { h.left = n; h.parent = n; h.right = n; }
        else if (left) { p.left = n; if (h.left == &parent) h.left = n; }
        else { p.right = n; if (h.right == &parent) h.right = n; }
        CHECK(memcmp(&h, &header, sizeof h) == 0 && memcmp(&p, &parent, sizeof p) == 0 && memcmp(&o, &other, sizeof o) == 0);
        free(n);
    }
''')
T('00485e5c','_Rb_tree<CWideString, pair<const CWideString,bool>>::insert_unique','@row@16',{'??MCWideString':'@less@12','?_M_insert@':'@insert@28'},NODE+'''static int g_inserts; static Tree* g_tree; static Node *g_x, *g_y, *g_w, g_new; static const Pair* g_v;
'''+LESS+'''extern "C" Node** __fastcall insert(Tree* t, void*, Node** result, Node* x, Node* y, const Pair* v, Node* w) { ++g_inserts; if (t != g_tree) ++g_bad; g_x = x; g_y = y; g_v = v; g_w = w; *result = &g_new; return result; }
struct Result { Node* node; unsigned char inserted; unsigned char pad[3]; };
extern "C" Result* __fastcall row(Tree* t, void*, Result* result, const Pair* v);
static Node g_nodes[16];
static Node* Build(int lo, int hi, Node* parent)   // keys 10, 20 .. of the nodes lo .. hi - 1
{
    if (lo >= hi) return 0;
    int m = (lo + hi) / 2; Node* n = &g_nodes[m]; n->color = 1; n->key = 10 + 10 * m; n->parent = parent; n->left = Build(lo, m, n); n->right = Build(m + 1, hi, n); return n;
}
''','''    for (int size = 0; size <= 15; ++size) for (int key = 5; key <= 10 * size + 10; key += 5) {
        ++g_case;
        Node header; memset(&header, 0, sizeof header); Tree t = { &header, size }; g_tree = &t; g_inserts = g_bad = 0; memset(g_nodes, 0, sizeof g_nodes);
        header.parent = Build(0, size, &header); header.left = size ? &g_nodes[0] : &header; header.right = size ? &g_nodes[size - 1] : &header;
        Pair v; v.key = key; v.value = 1; Result r = { 0, 7 };
        CHECK(row(&t, 0, &r, &v) == &r && g_bad == 0 && t.header == &header && t.count == (unsigned)size);
        if (key % 10 == 0 && key <= 10 * size) { CHECK(g_inserts == 0 && r.inserted == 0 && r.node == &g_nodes[key / 10 - 1]); }
        else {
            Node* y = &header; for (Node* x = header.parent; x; x = key < x->key ? x->left : x->right) y = x;
            bool leftmost = y == header.left && (y == &header || key < y->key);
            CHECK(g_inserts == 1 && r.inserted == 1 && r.node == &g_new && g_y == y && g_v == &v && g_w == 0 && g_x == (leftmost ? y : 0));
        }
    }
''')
for a,c,off,size in (('0047ed0a','CTCInGameMenu','0xE0',0xF8),('005957d9','NUISystem::CFrontEndManager','0xC4',0xD8)):
    T(a,c+'::VerifySignatureCached','@row@12',{'??1CWideString':'@destroy@4','??0CWideString@@QAE@ABV0@@Z':'@copy_wide@12','?insert_unique':'@insert@16','??$_M_find':None,'?VerifySignature@':'@verify@4'},NODE+'''static int g_finds, g_verifies, g_inserts, g_live, g_verdict; static const long* g_name; static Tree* g_tree; static Node* g_found; static void* g_strings[8];
extern "C" long* __fastcall copy_wide(long* t, void*, const long* from) { if (g_live < 8) g_strings[g_live] = t; ++g_live; *t = *from; return t; }
extern "C" void __fastcall destroy(long* t) { int i = 0; while (i < g_live && g_strings[i] != t) ++i; if (i == g_live) ++g_bad; else g_strings[i] = g_strings[--g_live]; *t = -1; }
static Node* __fastcall find(Tree* t, void*, const long* key) { ++g_finds; if (t != g_tree || key != g_name) ++g_bad; return g_found; }
class CWideString { public: long text; };
namespace std {   // the find template, by its linker name
template <class A, class B> struct pair; template <class P> struct _Select1st; template <class K> struct less; template <class T> class allocator; template <class V> struct _Rb_tree_node;
template <class K, class V, class S, class C, class A> class _Rb_tree { template <class X> _Rb_tree_node<V>* _M_find(const X& k) const; };
template <class K, class V, class S, class C, class A> template <class X> _Rb_tree_node<V>* _Rb_tree<K, V, S, C, A>::_M_find(const X& k) const { return (_Rb_tree_node<V>*)find((Tree*)this, 0, &k.text); }
typedef pair<const CWideString, bool> TPair; typedef _Rb_tree<CWideString, TPair, _Select1st<TPair>, less<CWideString>, allocator<TPair> > TTree;
template _Rb_tree_node<TPair>* TTree::_M_find<CWideString>(const CWideString&) const;
}
extern "C" int __fastcall verify(const long* name) { ++g_verifies; if (name != g_name || g_finds != 1 || g_inserts) ++g_bad; return 0x5500 | g_verdict; }
extern "C" void* __fastcall insert(Tree* t, void*, void** result, const Pair* v) { ++g_inserts; if (t != g_tree || g_verifies != 1 || v->key != *g_name || &v->key == g_name || v->value != g_verdict) ++g_bad; result[0] = 0; result[1] = 0; return result; }
extern "C" int __fastcall row(unsigned char* t, void*, const long* name);
''','''    for (int found = 0; found < 2; ++found) for (int value = 0; value < 2; ++value) for (int verdict = 0; verdict < 2; ++verdict) {
        ++g_case;
        unsigned char o[%d], was[%d]; for (int i = 0; i < (int)sizeof o; ++i) o[i] = (unsigned char)(i * 3);
        Node header, node; memset(&header, 0x5A, sizeof header); memset(&node, 0x5A, sizeof node); header.value = (unsigned char)!value; node.value = (unsigned char)value;
        g_tree = (Tree*)(o + %s); g_tree->header = &header; g_found = found ? &node : &header; memcpy(was, o, sizeof o);
        long name = 4242; g_name = &name; g_verdict = verdict; g_finds = g_verifies = g_inserts = g_live = g_bad = 0;
        int r = row(o, 0, &name) & 0xff;
        CHECK(g_bad == 0 && g_live == 0 && name == 4242 && g_finds == 1 && memcmp(o, was, sizeof o) == 0);
        CHECK(r == (found ? value : verdict) && g_verifies == !found && g_inserts == !found);
    }
'''%(size,size,off))
# ---- strings
STR='''static int g_live, g_bad;
extern "C" char** __fastcall string_new(char** t) { ++g_live; *t = 0; return t; }
extern "C" char** __fastcall string_copy(char** t, void*, char* const* from) { ++g_live; *t = *from ? _strdup(*from) : 0; return t; }
extern "C" void __fastcall string_delete(char** t) { --g_live; free(*t); *t = (char*)1; }
static const char* Text(char* const& s) { return s ? s : ""; }
'''
T('0047a8e0','CHeroLogBook::AddObjectiveToQuest','@row@20',{'??8?$CBasicString':'@text_eq@12','??0CCharString@@QAE@XZ':'@string_new@4','??1CCharString':'@string_delete@4','??0CCharString@@QAE@ABV0@@Z':'@string_copy@12','?_M_insert_overflow':'@overflow@28','??4CCharString':'@assign@12','??YCCharString':'@append@12','?Sprintf@':'_format'},STR+'''struct Objective { unsigned long id; char* text; unsigned char done; unsigned char pad[3]; };
struct Quest { unsigned long id; long a; long b; Objective* first; Objective* last; Objective* end; };
struct Book { Quest* first; Quest* last; Quest* end; };
static Quest* g_quest; static int g_over; static char g_text[200];
extern "C" int __fastcall text_eq(const char* t, void*, const char* other) { return strcmp(t, other) == 0; }
extern "C" char** __fastcall assign(char** t, void*, const char* s) { free(*t); *t = _strdup(s); return t; }
extern "C" char** __fastcall append(char** t, void*, char* const* s) { char* n = (char*)malloc(strlen(Text(*t)) + strlen(Text(*s)) + 1); strcpy(n, Text(*t)); strcat(n, Text(*s)); free(*t); *t = n; return t; }
extern "C" void __cdecl format(char** t, const char* f, unsigned long id) { char b[64]; sprintf(b, f, id); free(*t); *t = _strdup(b); }
extern "C" void __fastcall overflow(Objective** t, void*, Objective* pos, const Objective* x, const void* tag, unsigned n, unsigned char at_end)
{ ++g_over; if (!g_quest || t != &g_quest->first || pos != g_quest->last || !tag || n != 1 || at_end != 1 || x->id != 77 || x->done || strcmp(Text(x->text), g_text)) ++g_bad; }
extern "C" int __fastcall row(Book* t, void*, unsigned long quest, unsigned long objective, char* const* description);
''','''    static const char* const texts[] = { 0, "", "x", "Find the bandit camp" };
    for (int d = 0; d < 4; ++d) for (int quests = 0; quests <= 3; ++quests) for (int target = 0; target <= quests; ++target) for (int room = 0; room < 3; ++room) {
        ++g_case;
        Objective obj[3][3]; Quest q[4], was[4]; memset(obj, 0xEE, sizeof obj); memset(q, 0xEE, sizeof q);
        for (int i = 0; i < quests; ++i) { q[i].id = i == quests - 1 && target < i ? 500 + target : 500 + i; q[i].first = obj[i]; q[i].last = obj[i] + 1; q[i].end = obj[i] + 1 + room; }   // the last quest repeats the number: only the first one counts
        memcpy(was, q, sizeof q); Book b = { q, q + quests, q + 4 }; char* description = (char*)texts[d];
        g_quest = target < quests ? &q[target] : 0; g_over = g_live = g_bad = 0;
        if (d < 2) strcpy(g_text, "This quest objective has no description!"); else sprintf(g_text, "77-%s", texts[d]);
        CHECK((row(&b, 0, 500 + target, 77, &description) & 0xff) == 1);
        CHECK(g_bad == 0 && description == texts[d] && b.first == q && b.last == q + quests && b.end == q + 4);
        bool stored = g_quest && room > 0; CHECK(g_over == (g_quest && room == 0) && g_live == (stored ? 1 : 0));
        if (stored) { Objective* o = &obj[target][1]; CHECK(o->id == 77 && o->done == 0 && strcmp(Text(o->text), g_text) == 0); free(o->text); memset(o, 0xEE, sizeof *o); was[target].last = obj[target] + 2; }
        CHECK(memcmp(was, q, sizeof q) == 0); for (int k = 0; k < (int)sizeof obj; ++k) CHECK(((unsigned char*)obj)[k] == 0xEE);
    }
''',inc='')
PAIR='''struct Entry { char* name; char* group; char* entry; long value; };
struct Map { long head; Entry* first; Entry* last; Entry* end; unsigned char f10; unsigned char sorted; unsigned char pad[2]; long names[3]; unsigned char check; unsigned char tail[7]; };
static Map* g_map; static char* const* g_name; static int g_inserts, g_over; static const char *g_n, *g_g; static long g_value;
extern "C" void* __fastcall insert(void* t, void*, long* result, char* const* v) { ++g_inserts; if (t != g_map->names || v != g_name || g_map->last != g_map->first + 1) ++g_bad; result[0] = result[1] = 0; return result; }
extern "C" void __fastcall overflow(Entry** t, void*, Entry* pos, const Entry* x, const void* tag, unsigned n, unsigned char at_end)
{ ++g_over; if (t != &g_map->first || pos != g_map->last || !tag || n != 1 || at_end != 1 || strcmp(Text(x->name), g_n) || strcmp(Text(x->group), g_g) || strcmp(Text(x->entry), g_n) || x->value != g_value) ++g_bad; }
'''
def sym(a,own,decl,call,group,extra):
    T(a,'CSymbolMap::AddSymbolDirty (%s)'%('group, entry, value' if group else 'entry, value'),own,dict({'??0CCharString@@QAE@ABV0@@Z':'@string_copy@12','??1CCharString':'@string_delete@4','?insert_unique':'@insert@16','?_M_insert_overflow':'@overflow@28'},**extra),STR+PAIR+decl,'''    static const char* const names[] = { "", "OBJECT_APPLE", "X" };
    for (int n = 0; n < 3; ++n) for (int check = 0; check < 2; ++check) for (int room = 0; room < 3; ++room) for (int k = -1; k < 2; ++k) {
        ++g_case;
        Entry e[4]; memset(e, 0xEE, sizeof e); Map m, was; memset(&m, 0x44, sizeof m); m.first = e; m.last = e + 1; m.end = e + 1 + room; m.sorted = 0; m.check = (unsigned char)check; was = m;
        char* name = (char*)names[n]; char* group = (char*)"SOME_GROUP"; g_map = &m; g_name = &name; g_n = names[n]; g_g = %s; g_value = k * 70000; g_inserts = g_over = g_live = g_bad = 0;
        %s;
        CHECK(g_bad == 0 && g_inserts == check && g_over == (room == 0) && g_live == (room ? 3 : 0) && name == names[n]);
        if (room) { CHECK(!strcmp(Text(e[1].name), g_n) && !strcmp(Text(e[1].group), g_g) && !strcmp(Text(e[1].entry), g_n) && e[1].value == g_value); free(e[1].name); free(e[1].group); free(e[1].entry); memset(&e[1], 0xEE, sizeof e[1]); was.last = e + 2; }
        was.sorted = 1; CHECK(memcmp(&m, &was, sizeof m) == 0); for (int b = 0; b < (int)sizeof e; ++b) CHECK(((unsigned char*)e)[b] == 0xEE);
    }
'''%(group and 'group' or '"NULL"',call))
sym('009e5420','@row@16','extern "C" { char* null_name = (char*)"NULL"; }\nextern "C" void __fastcall row(Map* t, void*, char* const* name, long value);\n','row(&m, 0, &name, g_value)',0,{'?GNullName@@':'_null_name'})
sym('009e54e0','@row@20','extern "C" void __fastcall row(Map* t, void*, char* const* group, char* const* name, long value);\n','row(&m, 0, &group, &name, g_value)',1,{})
# ---- world screen
T('0049f3f0','CWorld::OpenHeroInformationScreen','@row@12',{'?PClass@':'_g_gui','?Open@':'@open_screens@4','?AddMode@':'@add_mode@16','?RemoveMode@':'@remove_mode@12','?GetAllRegisteredScreens@':'@get_all@12','?GetPHeroInfoScreensManager@':'@get_manager@4','?GetMainPlayer@':'@get_player@4'},HEAP+'''static char g_players, g_player, g_manager, g_guiobject; static int g_n, g_step, g_bad, g_managers; static void* g_block;
struct Screen { void** vptr; int mode; }; static Screen g_screens[6];
extern "C" { void* g_gui[2] = { &g_guiobject, 0 }; }
static void Step(int want) { if (g_step++ != want) ++g_bad; }
extern "C" void* __fastcall get_player(void* t) { Step(0); if (t != &g_players) ++g_bad; return &g_player; }
extern "C" void* __fastcall get_manager(void* t) { Step(g_managers++ ? 4 + 2 * g_n : 1); if (t != &g_guiobject) ++g_bad; return &g_manager; }
extern "C" void __fastcall get_all(void* t, void*, void** v) { Step(2); if (t != &g_manager || v[0] || v[1] || v[2]) ++g_bad; if (g_n) { Screen** s = (Screen**)malloc(g_n * 4 + 8); for (int i = 0; i < g_n; ++i) s[i] = &g_screens[i]; v[0] = g_block = s; v[1] = s + g_n; v[2] = s + g_n + 2; } }
static int __fastcall Mode(Screen* t) { Step(3 + 2 * (int)(t - g_screens)); return t->mode; }
extern "C" void __fastcall remove_mode(void* t, void*, int mode) { int i = (g_step - 4) / 2; Step(4 + 2 * i); if (t != &g_player || i < 0 || i >= g_n || mode != g_screens[i].mode) ++g_bad; }
extern "C" void __fastcall add_mode(void* t, void*, int mode, int flag) { Step(3 + 2 * g_n); if (t != &g_player || mode != 31 || (flag & 0xff)) ++g_bad; }
extern "C" void __fastcall open_screens(void* t) { Step(5 + 2 * g_n); if (t != &g_manager) ++g_bad; }
extern "C" void __fastcall row(unsigned char* world, void*, int mode);
''','''    void* table[2] = { 0, (void*)Mode };
    for (int n = 0; n <= 6; ++n) for (int paused = 0; paused < 2; ++paused) {
        ++g_case;
        for (int i = 0; i < 6; ++i) { g_screens[i].vptr = table; g_screens[i].mode = 100 + i * 3; }
        unsigned char w[0xB0], was[0xB0]; memset(w, 0x44, sizeof w); *(void**)(w + 0xC) = &g_players; w[0xA4] = (unsigned char)paused; memcpy(was, w, sizeof w); was[0xA4] = 1;
        g_n = n; g_step = g_bad = g_managers = g_frees = 0; g_block = 0;
        row(w, 0, 31);
        CHECK(g_bad == 0 && g_step == 6 + 2 * n && memcmp(w, was, sizeof w) == 0 && g_frees == (n > 0) && (n == 0 || g_freed[0] == g_block));
    }
''',inc='#include <malloc.h>\n')
T('0066dbb0','CRegionMinimap::Initialise','@row@4',{'?resize@':'@resize@16','?PeekGuiDef@':'@gui_def@0','?Uninitialise@CTexture':'@clear_texture@4','?Uninitialise@CSurface':'@clear_surface@4'},'''static unsigned char g_def[0x9C0]; static long g_map[0x20]; static long g_colours[8]; static int g_step, g_bad; static unsigned g_n;
extern "C" void __fastcall clear_surface(void* t) { if (g_step++ != 0 || t != g_map + 9) ++g_bad; }
extern "C" void __fastcall clear_texture(void* t) { if (g_step++ != 1 || t != g_map + 13) ++g_bad; }
extern "C" void* __fastcall gui_def() { if (g_step++ != 2) ++g_bad; return g_def; }
extern "C" void __fastcall resize(long** t, void*, unsigned n, const void* x) { if (g_step++ != 3 || t != (long**)(g_map + 22) || n != g_n || !x) ++g_bad; t[0] = g_colours; t[1] = g_colours + n; }
extern "C" void __fastcall row(void* t);
''','''    for (g_n = 0; g_n <= 7; ++g_n) {
        ++g_case;
        long source[8]; for (int i = 0; i < 8; ++i) { source[i] = 0x10203040 + i; g_colours[i] = -9; } for (int k = 0; k < 0x20; ++k) g_map[k] = 7000 + k;
        memset(g_def, 0x44, sizeof g_def); *(unsigned long*)(g_def + 0x99C) = g_n; *(long**)(g_def + 0x9AC) = source; g_step = g_bad = 0;
        row(g_map); CHECK(g_bad == 0 && g_step == 4);
        for (int m = 0; m < 0x20; ++m) {
            if (m >= 1 && m <= 4) { CHECK(g_map[m] == -1); }
            else if (m >= 15 && m <= 17) { CHECK(*(float*)&g_map[m] == 1.0f); }
            else if (m == 21) { CHECK(g_map[m] == (long)g_n); }
            else if (m == 22) { CHECK(g_map[m] == (long)g_colours); }
            else if (m == 23) { CHECK(g_map[m] == (long)(g_colours + g_n)); }
            else CHECK(g_map[m] == 7000 + m);
        }
        for (int c = 0; c < 8; ++c) CHECK(g_colours[c] == (c < (int)g_n ? source[c] : -9));
    }
''')
T('009e9420','CMemoryFile::OpenFromFile','@row@20',{'?resize@':'@resize@16','??1CWideString':'@destroy@4','??4CWideString':'@assign@12'},'''struct File { void** vptr; }; static File g_file; static unsigned char g_memory[0x24], g_data[4]; static int g_step, g_bad; static unsigned g_block, g_size; static long g_length; static long* g_temp;
extern "C" long* __fastcall assign(long* t, void*, const long* from) { if (g_step++ != 1 || t != (long*)(g_memory + 0x20) || from != g_temp || *from != 4711) ++g_bad; *t = *from; return t; }
extern "C" void __fastcall destroy(long* t) { if (g_step++ != 2 || t != g_temp) ++g_bad; }
extern "C" void __fastcall resize(unsigned char** t, void*, unsigned n, const unsigned char* x) { if (g_step++ != 4 || (unsigned char*)t != g_memory + 0x10 || *x != 0) ++g_bad; g_size = n; t[0] = g_data; }
static long* __fastcall Pathname(File* t, void*, long* result) { if (g_step++ != 0 || t != &g_file) ++g_bad; g_temp = result; *result = 4711; return result; }
static unsigned __fastcall BlockSize(File* t) { if (g_step++ != 3 || t != &g_file) ++g_bad; return g_block; }
static void __fastcall Read(File* t, void*, void* to, long length, void* process) { if (g_step++ != 5 || t != &g_file || to != g_data || length != g_length || process != (void*)0x7777) ++g_bad; }
extern "C" void __fastcall row(void* t, void*, File* file, long length, void* process);
''','''    static const long lengths[] = { 0, 1, 511, 512, 513, 2048, 4095, 100000 }; static const unsigned blocks[] = { 1, 7, 512, 2048 };
    void* table[14]; memset(table, 0, sizeof table); table[3] = (void*)Read; table[11] = (void*)Pathname; table[13] = (void*)BlockSize; g_file.vptr = table;
    for (int i = 0; i < 8; ++i) for (int b = 0; b < 4; ++b) {
        ++g_case;
        unsigned char was[0x24]; memset(g_memory, 0x44, sizeof g_memory); g_length = lengths[i]; g_block = blocks[b]; g_step = g_bad = 0; memcpy(was, g_memory, sizeof was);
        row(g_memory, 0, &g_file, g_length, (void*)0x7777);
        unsigned want = 0; while (want < (unsigned)g_length) want += g_block;
        CHECK(g_bad == 0 && g_step == 6 && g_size == want);
        *(long*)(was + 8) = 0; *(long*)(was + 0xC) = g_length; *(unsigned char**)(was + 0x10) = g_data; was[0x1C] = 1; *(long*)(was + 0x20) = 4711; CHECK(memcmp(was, g_memory, sizeof was) == 0);
    }
''')
T('00495890','CFrontendGameComponent::GetWorldNames','@row@4',{'?erase@':'@erase@16','??0CWideString@@QAE@ABV0@@Z':'@wide_copy@12','?_M_insert_overflow':'@overflow@28','??$sort@':None,'?ScanNextFile@':'@next_file@12','?SplitPath@':'@split@20','??0CWideString@@QAE@XZ':'@wide_new@4','??0CWideString@@QAE@PBG@Z':'@wide_text@12','?StartFileScan@':'@first_file@12','??1CWideString':'@wide_delete@4','??H@YI':'@plus@12','?GetLevelDir@':'@level_dir@4','??4CWideString':'@assign@12'},'''typedef unsigned short W; enum { DIR = 1000, PATTERN = 2000 };   // a string is a number here
static long g_object[0x1E60 / 4]; static long** const g_names = (long**)((char*)g_object + 0x1E30); static long* const g_world = (long*)((char*)g_object + 0x1E40);
static int g_live, g_bad, g_files, g_scans, g_splits, g_sorts, g_erases, g_over, g_assigns; static void* g_info; static long g_store[2][16];
static bool Same(const W* a, const wchar_t* b) { while (*a && *a == *b) { ++a; ++b; } return *a == *b; }
extern "C" long* __fastcall wide_new(long* t) { ++g_live; *t = 0; return t; }
extern "C" long* __fastcall wide_text(long* t, void*, const W* s) { ++g_live; if (g_info == 0) ++g_bad; *t = s[0]; return t; }
extern "C" long* __fastcall wide_copy(long* t, void*, const long* from) { ++g_live; *t = *from; return t; }
extern "C" void __fastcall wide_delete(long*) { --g_live; }
extern "C" long* __fastcall assign(long* t, void*, const W* s) { ++g_assigns; if (t != g_world || *s) ++g_bad; *t = 0; return t; }
extern "C" long* __fastcall level_dir(long* result) { ++g_live; *result = DIR; return result; }
extern "C" long* __fastcall plus(long* result, const long* a, const W* b) { ++g_live; if (*a != DIR || !Same(b, L"*.wld")) ++g_bad; *result = PATTERN; return result; }
extern "C" long* __fastcall erase(long** t, void*, long* first, long* last) { ++g_erases; if (t != g_names || first != t[0] || last != t[1] || g_scans) ++g_bad; t[1] = first; return first; }
extern "C" int __fastcall first_file(const long* pattern, void* info, W* name) { if (g_scans++ || *pattern != PATTERN || g_erases != 1) ++g_bad; g_info = info; name[0] = 1; name[1] = 0; return g_files > 0; }
extern "C" int __fastcall next_file(const long* pattern, void* info, W* name) { if (*pattern != PATTERN || info != g_info || g_splits != g_scans) ++g_bad; name[0] = (W)++g_scans; return g_scans <= g_files; }
extern "C" void __fastcall split(const long* path, long* drive, long* dir, long* name, long* extension) { ++g_splits; if (*path != g_scans || drive || dir || extension || !name || *name) ++g_bad; else *name = 300 + *path; }
extern "C" void __fastcall overflow(long** t, void*, long* pos, const long* x, const void* tag, unsigned n, unsigned char at_end)
{ if (t != g_names || pos != t[1] || t[1] != t[2] || !tag || n != 1 || at_end != 1 || g_over++) ++g_bad; int k = (int)(t[1] - t[0]); memcpy(g_store[1], t[0], k * 4); g_store[1][k] = *x; ++g_live; t[0] = g_store[1]; t[1] = t[0] + k + 1; t[2] = t[0] + 16; }
static void Sort(long* first, long* last) { ++g_sorts; if (first != g_names[0] || last != g_names[1] || last - first != g_files || g_scans != (g_files ? g_files + 1 : 1)) ++g_bad; }
class CWideString { public: long text; };
namespace NGameComponentHelpers { class CCaseInsensitiveStringCompare { }; }
namespace std {   // the sort template, by its linker name
template <class I, class C> void __fastcall sort(I first, I last, C) { Sort(&first->text, &last->text); }
template void __fastcall sort<CWideString*, NGameComponentHelpers::CCaseInsensitiveStringCompare>(CWideString*, CWideString*, NGameComponentHelpers::CCaseInsensitiveStringCompare);
}
extern "C" void __fastcall row(void* t);
''','''    for (int files = 0; files <= 6; ++files) for (int room = 0; room <= 6; ++room) {
        ++g_case;
        for (int i = 0; i < (int)(sizeof g_object / 4); ++i) g_object[i] = 5; g_names[0] = g_store[0]; g_names[1] = g_store[0] + room / 2; g_names[2] = g_store[0] + room; memset(g_store, 0xEE, sizeof g_store);
        g_files = files; g_live = g_bad = g_scans = g_splits = g_sorts = g_erases = g_over = g_assigns = 0; g_info = 0;
        row(g_object);
        CHECK(g_bad == 0 && g_live == files && g_splits == files && g_sorts == 1 && g_erases == 1 && g_assigns == 1 && g_over == (files > room));
        CHECK(g_names[1] - g_names[0] == files); for (int k = 0; k < files; ++k) CHECK(g_names[0][k] == 301 + k);
        for (int j = 0; j < (int)(sizeof g_object / 4); ++j) if (j < 0x1E30 / 4 || j > 0x1E40 / 4) CHECK(g_object[j] == 5);
        CHECK(g_object[0x1E3C / 4] == 0 && *g_world == 0);
    }
''')
