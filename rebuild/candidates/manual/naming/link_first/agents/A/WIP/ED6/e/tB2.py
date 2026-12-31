"""tB2.py : own-object tests of the 06B rows whose text moved to the shared headers. Helpers from tA2.py (ext, leaf, HEAP, T), for the stage w/06B."""
import os
exec(open(os.environ['S']+'/keep/ED6/e/tA2.py').read().split('# ---- deque storage')[0].replace('w/06A','w/06B'))
_T=T
def T(a,what,own,stubs,body,main,inc=''):    # own None: the row's name is a function template, which /alternatename does not take; the test calls the template itself
    _T(a,what,own or '@row@0',stubs,body,main,inc)
    if not own:
        q='w/06B/rebuild/tests/'+ent[a]['TestSource']; x=open(q).read().split('\n'); x=[l for l in x if 'alternatename:@row@0' not in l]; open(q,'w',newline='').write('\n'.join(x))
# ---- vector<unsigned long>::_M_allocate_and_copy
T('0045bcf2','vector<unsigned long>::_M_allocate_and_copy(n, first, last)',None,{'??$__uninitialized_copy':None},'''static int g_copies; static const unsigned long *g_first, *g_last; static unsigned long* g_result; static const void* g_tag;
namespace std {
struct __true_type {};
template<class T> class allocator {};
template<class T, class A = allocator<T> > class vector { public: T* s; T* f; T* e;
    T* call(unsigned n, const T* a, const T* b) { return _M_allocate_and_copy(n, a, b); }
protected: template<class I> T* _M_allocate_and_copy(unsigned n, I first, I last); };
template<class I, class O> O __fastcall __uninitialized_copy(I first, I last, O result, const __true_type& tag)
{ ++g_copies; g_first = first; g_last = last; g_result = result; g_tag = &tag; for (; first != last; ++first, ++result) *result = *first; return result; }
template unsigned long* __fastcall __uninitialized_copy<const unsigned long*, unsigned long*>(const unsigned long*, const unsigned long*, unsigned long*, const __true_type&);
}
''','''    unsigned long from[8]; for (int i = 0; i < 8; ++i) from[i] = 100 + i;
    for (unsigned n = 0; n <= 8; ++n) for (unsigned k = 0; k <= n; ++k) {
        ++g_case; std::vector<unsigned long> v; v.s = (unsigned long*)1; v.f = (unsigned long*)2; v.e = (unsigned long*)3; g_copies = 0; g_tag = 0;
        unsigned long* r = v.call(n, from, from + k);
        CHECK(g_copies == 1 && g_first == from && g_last == from + k && g_result == r && g_tag);
        CHECK(n ? r != 0 && _msize(r) == n * 4 : r == 0);
        for (unsigned j = 0; j < k; ++j) CHECK(r[j] == 100 + j);
        CHECK(v.s == (unsigned long*)1 && v.f == (unsigned long*)2 && v.e == (unsigned long*)3);
        free(r);
    }
''',inc='#include <malloc.h>\n')
# ---- _M_fill_insert
def fill(a,ty,size):
    T(a,'vector<%s>::_M_fill_insert(pos, n, x)'%ty,'@row@20',{'?_M_insert_overflow':'@overflow@28','??$uninitialized_fill_n':None},'''class %(ty)s { public: long w[%(w)d]; };
typedef %(ty)s E; struct Vec { E* first; E* last; E* end; };
static E Make(long k) { E e; for (int i = 0; i < %(w)d; ++i) e.w[i] = k * 1000 + i; return e; }
static bool Same(const E& a, const E& b) { return memcmp(&a, &b, sizeof a) == 0; }
static int g_fills, g_over, g_bad; static E* g_at; static unsigned g_count; static Vec* g_vec; static E* g_pos; static const E* g_x; static unsigned g_n;
namespace std { template<class F, class N, class T> F __fastcall uninitialized_fill_n(F at, N n, const T& x) { ++g_fills; g_at = at; g_count = n; for (; n; --n, ++at) *at = x; return at; }
template E* __fastcall uninitialized_fill_n<E*, unsigned, E>(E*, unsigned, const E&); }
extern "C" void __fastcall overflow(Vec* t, void*, E* pos, const E* x, const void* tag, unsigned n, unsigned char at_end) { ++g_over; if (t != g_vec || pos != g_pos || x != g_x || !tag || n != g_n || at_end != 0) ++g_bad; }
extern "C" void __fastcall row(Vec* t, void*, E* pos, unsigned n, const E* x);
'''%{'ty':ty,'w':size//4},'''    static E buf[12]; static E want[12]; const E none = Make(-7);
    for (int size = 0; size <= 5; ++size) for (int cap = size; cap <= 10; ++cap) for (int pos = 0; pos <= size; ++pos) for (unsigned n = 0; n <= 5; ++n) for (int alias = -1; alias < size; ++alias) {
        ++g_case; for (int i = 0; i < 12; ++i) buf[i] = want[i] = none; for (int j = 0; j < size; ++j) buf[j] = want[j] = Make(j + 1);
        E apart = Make(50); const E value = alias < 0 ? apart : buf[alias]; const E* x = alias < 0 ? &apart : &buf[alias];   // x may be an element of the vector itself
        Vec v = { buf, buf + size, buf + cap }; g_vec = &v; g_pos = buf + pos; g_x = x; g_n = n; g_fills = g_over = g_bad = 0;
        row(&v, 0, buf + pos, n, x);
        bool room = (unsigned)(cap - size) >= n, moved = n && room;
        CHECK(g_bad == 0 && g_over == (n && !room) && v.first == buf && v.end == buf + cap && v.last == buf + size + (moved ? n : 0));
        if (moved) { for (int k = size - 1; k >= pos; --k) want[k + n] = want[k]; for (unsigned m = 0; m < n; ++m) want[pos + m] = value; }
        for (int q = 0; q < 12; ++q) CHECK(Same(buf[q], want[q]));
        int after = size - pos; CHECK(g_fills == (moved && n >= (unsigned)after)); if (g_fills) CHECK(g_at == buf + size && g_count == n - after);
    }
''')
fill('0046ad59','CSoundBankEntry',20); fill('0046c022','CReverbEnvironmentEntry',84)
# ---- _M_insert_overflow
OV='''    for (int size = 0; size <= 4; ++size) for (int spare = 0; spare < 2; ++spare) for (int pos = 0; pos <= size; ++pos) for (unsigned n = 0; n <= 5; ++n) for (int at_end = 0; at_end < 2; ++at_end) {
        ++g_case; bool none = size == 0 && spare == 0; for (int j = 0; j < 8; ++j) g_old[j] = Make(j + 1); const E x = Make(50);
        Vec v = { none ? 0 : g_old, none ? 0 : g_old + size, none ? 0 : g_old + size + spare }; Reset(&v);
        row(&v, 0, v.first + pos, &x, "", n, (unsigned char)at_end);
        unsigned len = size + (n > (unsigned)size ? n : size), used = pos + n + (at_end ? 0 : size - pos);
        CHECK(len ? v.first && v.first != g_old && _msize(v.first) == len * sizeof(E) : v.first == 0);
        CHECK(v.end == v.first + len && v.last == v.first + used && %s);
        if (used > len) return 1;
        for (unsigned i = 0; i < used; ++i) CHECK(Same(v.first[i], i < (unsigned)pos ? Make(i + 1) : i < pos + n ? x : Make(i - n + 1)));
        for (int o = 0; o < 8; ++o) CHECK(Same(g_old[o], Make(o + 1)));
        %s
    }
'''
T('0046aecc','vector<CSoundBankEntry>::_M_insert_overflow(pos, x, tag, n, at_end)','@row@28',{},HEAP+'''struct E { long w[5]; }; struct Vec { E* first; E* last; E* end; };
static E Make(long k) { E e; for (int i = 0; i < 5; ++i) e.w[i] = k * 1000 + i; return e; }
static bool Same(const E& a, const E& b) { return memcmp(&a, &b, sizeof a) == 0; }
static E g_old[8]; static void Reset(Vec*) { g_frees = 0; }
extern "C" void __fastcall row(Vec* t, void*, E* pos, const E* x, const void* tag, unsigned n, unsigned char at_end);
''',OV%('g_frees == !none && (none || g_freed[0] == g_old)',''),inc='#include <malloc.h>\n')
THEME='''class CEnvironmentThemeDef { public: long w[49]; };                    // 0xC4 bytes
typedef CEnvironmentThemeDef E; struct Vec { E* first; E* last; E* end; };
static E Make(long k) { E e; for (int i = 0; i < 49; ++i) e.w[i] = k * 1000 + i; return e; }
static bool Same(const E& a, const E& b) { return memcmp(&a, &b, sizeof a) == 0; }
'''
T('00477169','vector<CEnvironmentThemeDef>::_M_insert_overflow(pos, x, tag, n, at_end)','@row@28',{'??0CEnvironmentThemeDef@@QAE@ABV0':'@copy@12','?_M_clear@':'@clear@4'},THEME+'''static E g_old[8]; static int g_copies, g_clears, g_late; static Vec *g_vec, g_was;
static void Reset(Vec* v) { g_copies = g_clears = g_late = 0; g_vec = v; g_was = *v; }
extern "C" E* __fastcall copy(E* t, void*, const E* from) { ++g_copies; g_late += g_clears; *t = *from; return t; }
extern "C" void __fastcall clear(Vec* t) { ++g_clears; if (t != g_vec || memcmp(t, &g_was, sizeof g_was)) g_clears += 100; }   // destroys and frees what the vector still holds: the old block
extern "C" void __fastcall row(Vec* t, void*, E* pos, const E* x, const void* tag, unsigned n, unsigned char at_end);
''',OV%('g_clears == 1 && g_late == 0 && g_copies == (int)used','free(v.first);'),inc='#include <malloc.h>\n')
# ---- vector<CEnvironmentThemeDef>::operator=
T('00472eda','vector<CEnvironmentThemeDef>::operator=(const vector&)','@row@12',{'??4CEnvironmentThemeDef':'@assign@12','??0CEnvironmentThemeDef@@QAE@ABV0':'@copy@12','?_M_clear@':'@clear@4','??$__destroy_aux':None,'??$_M_allocate_and_copy':None},THEME+'''static char g_log[64]; static int g_l; static void Log(char c) { if (g_l < 63) g_log[g_l++] = c; g_log[g_l] = 0; }
static E g_to[8], g_from[8], g_new[8]; static E *g_d1, *g_d2; static unsigned g_n; static const E *g_f1, *g_f2; static Vec* g_vec; static int g_bad;
extern "C" E* __fastcall assign(E* t, void*, const E* from) { Log('a'); *t = *from; return t; }
extern "C" E* __fastcall copy(E* t, void*, const E* from) { Log('c'); *t = *from; return t; }
extern "C" void __fastcall clear(Vec* t) { Log('x'); if (t != g_vec || t->first != g_to) ++g_bad; }
namespace std {
struct __false_type {};
template<class F> void __fastcall __destroy_aux(F first, F last, const __false_type& tag) { Log('d'); g_d1 = first; g_d2 = last; if (!&tag) ++g_bad; }
template void __fastcall __destroy_aux<E*>(E*, E*, const __false_type&);
template<class T> class allocator {};
template<class T, class A = allocator<T> > class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned n, I first, I last)
    { Log('n'); if ((void*)this != g_vec) ++g_bad; g_n = n; g_f1 = first; g_f2 = last; for (int i = 0; first != last; ++first, ++i) g_new[i] = *first; return g_new; } };
template E* vector<E>::_M_allocate_and_copy<const E*>(unsigned, const E*, const E*);
}
extern "C" Vec* __fastcall row(Vec* t, void*, const Vec* from);
''','''    for (int a = 0; a <= 4; ++a) for (int cap = a; cap <= 6; ++cap) for (int b = 0; b <= 6; ++b) {
        ++g_case; for (int i = 0; i < 8; ++i) { g_to[i] = Make(i + 1); g_from[i] = Make(i + 101); g_new[i] = Make(-1); }
        Vec v = { g_to, g_to + a, g_to + cap }; const Vec x = { g_from, g_from + b, g_from + 7 }; g_vec = &v; g_l = g_bad = 0; g_log[0] = 0;
        Vec* r = row(&v, 0, &x);
        CHECK(r == &v && g_bad == 0 && x.first == g_from && x.last == g_from + b && x.end == g_from + 7);
        char want[16]; int w = 0;
        if (b > cap) { want[w++] = 'n'; want[w++] = 'x'; CHECK(g_n == (unsigned)b && g_f1 == g_from && g_f2 == g_from + b && v.first == g_new && v.last == g_new + b && v.end == g_new + b); }
        else {
            for (int k = 0; k < b && k < a; ++k) want[w++] = 'a';
            if (a >= b) { want[w++] = 'd'; } else for (int k2 = a; k2 < b; ++k2) want[w++] = 'c';
            CHECK(v.first == g_to && v.last == g_to + b && v.end == g_to + cap);
        }
        want[w] = 0; CHECK(strcmp(want, g_log) == 0); if (b <= cap && a >= b) CHECK(g_d1 == g_to + b && g_d2 == g_to + a);
        for (int m = 0; m < 8; ++m) { CHECK(Same(v.first[m], m < b ? Make(m + 101) : b > cap ? Make(-1) : Make(m + 1))); CHECK(Same(g_from[m], Make(m + 101))); }
    }
    Vec s = { g_to, g_to + 3, g_to + 4 }; g_vec = &s; g_l = 0; g_log[0] = 0; CHECK(row(&s, 0, &s) == &s && g_l == 0 && s.first == g_to && s.last == g_to + 3 && s.end == g_to + 4);   // to itself: nothing happens
''')
# ---- CEnvironmentThemeDaySetDef::operator=
T('00472e83','CEnvironmentThemeDaySetDef::operator=(const CEnvironmentThemeDaySetDef&)','@row@12',{'??4CParentDefClassBase':'@base_assign@12','??4?$vector':'@vector_assign@12'},'''static int g_step, g_bad; static unsigned char g_to[0x80], g_from[0x80], g_was[0x80];
extern "C" void* __fastcall base_assign(void* t, void*, const void* from) { if (g_step++ != 0 || t != g_to || from != g_from) ++g_bad; g_to[0x10] = 0xAA; return t; }
extern "C" void* __fastcall vector_assign(void* t, void*, const void* from) { if (g_step++ != 1 || t != g_to + 0x3c || from != g_from + 0x3c) ++g_bad; g_to[0x3d] = 0xBB; return t; }
extern "C" void* __fastcall row(void* t, void*, const void* from);
''','''    for (g_case = 0; g_case < 4; ++g_case) {
        for (int i = 0; i < 0x80; ++i) { g_to[i] = g_was[i] = (unsigned char)(i + g_case); g_from[i] = (unsigned char)(0x90 + 3 * i + g_case); }
        g_step = g_bad = 0; CHECK(row(g_to, 0, g_from) == g_to && g_step == 2 && g_bad == 0);
        for (int k = 0; k < 0x80; ++k) CHECK(g_to[k] == (k == 0x10 ? 0xAA : k == 0x3d ? 0xBB : k >= 0x48 && k < 0x6c ? (unsigned char)(0x90 + 3 * k + g_case) : g_was[k]));
        for (int m = 0; m < 0x80; ++m) CHECK(g_from[m] == (unsigned char)(0x90 + 3 * m + g_case));
    }
''')
# ---- C3DMeshFilePrimitiveChunk::SetMaterialIndex
T('00abcf10','C3DMeshFilePrimitiveChunk::SetMaterialIndex(long)','@row@12',{'?resize@':'@resize@16'},'''static unsigned char g_chunk[0x50]; static long g_store[4]; static int g_resizes, g_bad;
extern "C" void __fastcall resize(long** t, void*, unsigned n, const long* x) { ++g_resizes; if ((unsigned char*)t != g_chunk + 0x2c || n != 1 || *x != 0) ++g_bad; t[0] = g_store + 1; t[1] = g_store + 2; t[2] = g_store + 3; }
extern "C" void __fastcall row(void* t, void*, long index);
''','''    const long values[6] = { 0, 1, -1, 77, 0x7fffffff, 0x12345678 };
    for (g_case = 0; g_case < 6; ++g_case) {
        memset(g_chunk, 0x5A, sizeof g_chunk); for (int i = 0; i < 4; ++i) g_store[i] = -5; g_resizes = g_bad = 0;
        row(g_chunk, 0, values[g_case]);
        CHECK(g_resizes == 1 && g_bad == 0 && g_store[0] == -5 && g_store[1] == values[g_case] && g_store[2] == -5 && g_store[3] == -5);
        for (int k = 0; k < 0x50; ++k) CHECK(k >= 0x2c && k < 0x38 || g_chunk[k] == 0x5A);
    }
''')
# ---- CDrawQuestInfo
QI='''static char g_log[64]; static int g_l; static void Log(char c) { if (g_l < 63) g_log[g_l++] = c; g_log[g_l] = 0; }
struct Element { virtual void v0() { Log('?'); } virtual bool IsActive() { Log('?'); return true; } virtual void Clear() { Log((char)('0' + tag)); } virtual long GetType() { Log('?'); return 0; } long id, script; float scale; long handles[3]; int tag; };
struct Node { Node* next; Node* prev; Element* data; long* count; };
static unsigned char g_info[0x80]; static Node g_head, g_nodes[5]; static Element g_e[5]; static int g_bad, g_shown; static Node** List() { return (Node**)(g_info + 0x58); }
static void Build(int n, const long* ids, bool script) { memset(g_info, 0x33, sizeof g_info); *List() = &g_head; g_head.next = g_head.prev = &g_head; g_l = g_bad = g_shown = 0; g_log[0] = 0;
    for (int i = 0; i < n; ++i) { g_e[i].tag = i; g_e[i].id = script ? 1000 + i : ids[i]; g_e[i].script = script ? ids[i] : 1000 + i; Node* q = &g_nodes[i]; q->data = &g_e[i]; q->next = &g_head; q->prev = g_head.prev; g_head.prev->next = q; g_head.prev = q; } }
extern "C" Node** __fastcall erase(Node** list, void*, Node** result, Node* at) { Log((char)('A' + at->data->tag)); if (list != List()) ++g_bad; at->prev->next = at->next; at->next->prev = at->prev; *result = at->next; at->next = at->prev = 0; return result; }
extern "C" void __fastcall display(void* t, void*, unsigned char on) { Log('s'); if (t != g_info || on) ++g_bad; }
extern "C" void __fastcall row(void* t, void*, long id);
'''
QS={'?DisplayQuestInfo@':'@display@12','?erase@':'@erase@16'}
T('00647357','NPlayerGui::CDrawQuestInfo::RemoveElement(long id)','@row@12',dict(QS,**{'??$for_each':None,'?Clear@CEnginePrimitiveHandle':None}),QI+'''class CEnginePrimitiveHandle { public: long id; void* primitive; void Clear(); };
static CEnginePrimitiveHandle g_h[4]; void CEnginePrimitiveHandle::Clear() { Log((char)('w' + (this - g_h))); }
namespace std {
template<class R, class T> class mem_fun_ref_t { public: explicit mem_fun_ref_t(R (T::*pf)()) : f(pf) {} R operator()(T& r) const { return (r.*f)(); } private: R (T::*f)(); };
template<class I, class F> F __fastcall for_each(I first, I last, F f) { for (; first != last; ++first) f(*first); return f; }
template mem_fun_ref_t<void, CEnginePrimitiveHandle> __fastcall for_each<CEnginePrimitiveHandle*, mem_fun_ref_t<void, CEnginePrimitiveHandle> >(CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, mem_fun_ref_t<void, CEnginePrimitiveHandle>);
}
''','''    for (int n = 0; n <= 4; ++n) for (int c = 0; c < 81; ++c) for (int h = 0; h < 4; ++h) {
        ++g_case; long ids[4]; for (int i = 0, q = c; i < 4; ++i, q /= 3) ids[i] = 5 + q % 3; if (n == 0 && c) continue;
        Build(n, ids, false); *(CEnginePrimitiveHandle**)(g_info + 0x1c) = g_h; *(CEnginePrimitiveHandle**)(g_info + 0x20) = g_h + h;
        row(g_info, 0, 6);
        char want[32]; int w = 0, hit = -1; for (int k = 0; k < n && hit < 0; ++k) if (ids[k] == 6) hit = k;      // only the first one with the id
        if (hit >= 0) { want[w++] = (char)('0' + hit); want[w++] = (char)('A' + hit); }
        if (n - (hit >= 0) == 0) want[w++] = 's';
        for (int m = 0; m < h; ++m) want[w++] = (char)('w' + m);
        want[w] = 0; CHECK(g_bad == 0 && strcmp(want, g_log) == 0);
    }
''')
T('00647403','NPlayerGui::CDrawQuestInfo::RemoveElementsFromScript(long script)','@row@12',QS,QI,'''    for (int n = 0; n <= 5; ++n) for (int c = 0; c < 32; ++c) {
        ++g_case; long ids[5]; for (int i = 0; i < 5; ++i) ids[i] = c >> i & 1 ? 6 : 7;
        Build(n, ids, true); row(g_info, 0, 6);
        char want[32]; int w = 0, left = 0; for (int k = 0; k < n; ++k) if (ids[k] == 6) { want[w++] = (char)('0' + k); want[w++] = (char)('A' + k); } else ++left;      // every one of the script, in order
        if (!left) want[w++] = 's'; want[w] = 0; CHECK(g_bad == 0 && strcmp(want, g_log) == 0);
        int seen = 0; for (Node* q = g_head.next; q != &g_head; q = q->next) { CHECK(q->data->script == 7); ++seen; } CHECK(seen == left);
    }
''')
# ---- CPlayer::SetControlledCreature
T('00487cf0','CPlayer::SetControlledCreature(CThingPlayerCreature*)','@row@12',{'?PMainGameComponent@':'_g_component','??1CBaseIntelligentPointer':'@ip_dtor@4','??0CBaseIntelligentPointer':'@ip_ctor@4','?SetPItem@':'@set_item@12','?GetPItem@':'@get_item@4','??_G?$CIntelligentPointer':'@ip_delete@12','?ResetCamera@':'@reset_camera@4','?SetView@':'@set_view@12','??0CView3DThirdPerson':'@view_ctor@4','??2@':None,'??3@':None},'''static int g_log[64][3]; static int g_l; static void Log(int what, const void* a, const void* b) { if (g_l < 64) { g_log[g_l][0] = what; g_log[g_l][1] = (int)a; g_log[g_l][2] = (int)b; ++g_l; } }
enum { CTOR = 1, SET, GET, DTOR, NEW, VIEW, SETVIEW, MANAGER, RESET };
static void* g_tmp; static void* g_item; static unsigned char g_player[0x240], g_world[0x40], g_display[0xf0], g_main[0x40], g_block[0x100], g_cameras[8]; static bool g_no_memory; static int g_bad;
extern "C" void* g_component = g_main;
void* operator new(unsigned int size) { Log(NEW, (void*)size, 0); return g_no_memory ? 0 : g_block; }
void operator delete(void*) { ++g_bad; }
extern "C" void* __fastcall ip_ctor(void* t) { g_tmp = t; g_item = (void*)0xBAD; Log(CTOR, 0, 0); return t; }
extern "C" void __fastcall ip_dtor(void* t) { Log(DTOR, 0, 0); if (t != g_tmp) ++g_bad; g_tmp = 0; }
extern "C" void* __fastcall ip_delete(void* t, void*, unsigned) { ++g_bad; return t; }
extern "C" void __fastcall set_item(void* t, void*, void* p) { if (g_tmp && t == g_tmp) { g_item = p; Log(SET, 0, p); } else Log(SET, t, p); }
extern "C" void* __fastcall get_item(void* t) { Log(GET, 0, 0); if (t != g_tmp) ++g_bad; return g_item; }
extern "C" void* __fastcall view_ctor(void* t) { Log(VIEW, t, 0); return t; }
extern "C" void __fastcall set_view(void* t, void*, void* view) { Log(SETVIEW, t, view); }
extern "C" void __fastcall reset_camera(void* t) { Log(RESET, t, 0); }
struct Camera { virtual void v0() { ++g_bad; } virtual void v1() { ++g_bad; } virtual void v2() { ++g_bad; } virtual void v3() { ++g_bad; } virtual void v4() { ++g_bad; } virtual void v5() { ++g_bad; } virtual void v6() { ++g_bad; } virtual void v7() { ++g_bad; } virtual void v8() { ++g_bad; }
    virtual void GetCameraManager(void** out) { Log(MANAGER, this, (void*)g_player[0x216]); *out = g_cameras; } };
static Camera g_camera;
extern "C" void __fastcall row(void* t, void*, void* creature);
''','''    unsigned char was[sizeof g_player]; void* const manager = (void*)0x1230;
    for (g_case = 0; g_case < 8; ++g_case) {
        void* c = g_case & 1 ? 0 : (void*)0x4560; g_no_memory = (g_case & 2) != 0; g_l = g_bad = 0; g_tmp = 0;
        memset(g_player, 0x41, sizeof g_player); if (g_case & 4) g_player[0x216] = 0; *(void**)(g_player + 0x1c) = g_world; *(void**)(g_world + 0x34) = &g_camera; *(void**)(g_main + 0x28) = g_display; *(void**)(g_display + 0xe0) = manager;
        memcpy(was, g_player, sizeof was); was[0x216] = 0;
        row(g_player, 0, c);
        const int item = (int)c, view = g_no_memory ? 0 : (int)g_block; const int one[2] = { (int)(g_player + 0x34), (int)(g_player + 0x2c) }; int want[32][3], w = 0;     // PlayerCharacter first, then ControlledCreature
        #define W(a, b, c) (want[w][0] = a, want[w][1] = (int)(b), want[w][2] = (int)(c), ++w)
        for (int i = 0; i < 2; ++i) { W(CTOR, 0, 0); W(SET, 0, item); W(GET, 0, 0); W(SET, one[i], item); W(DTOR, 0, 0); }
        W(NEW, 0x9c, 0); if (view) W(VIEW, view, 0); W(SETVIEW, manager, view); W(MANAGER, &g_camera, 0); W(RESET, g_cameras, 0);
        CHECK(g_bad == 0 && g_l == w && memcmp(want, g_log, w * sizeof want[0]) == 0 && memcmp(was, g_player, sizeof was) == 0);
    }
''')
# ---- CWorldMap::LoadGameState
T('005079c0','CWorldMap::LoadGameState(CPersistContext&)','@row@12',{'?ReadWithSrc':'@overflow@16','?CheckCRC@':'@crc@12','?WriteSLONG@':'@write@12','??0CRegion@@QAE@XZ':'@region_ctor@4','??1CRegion@@QAE@XZ':'@region_dtor@4','?resize@':'@resize@16','??$Transfer@VCCharString':None,
 '??0CCharString@@QAE@XZ':'@str_ctor@4','??0CCharString@@QAE@PBDJ@Z':'@str_text@16','??1CCharString@@QAE@XZ':'@str_dtor@4','??4CCharString@@QAEABV0@ABV0':'@str_assign@12','?TransferGameState@CRegion':'@transfer@12','?SkipWhitespace@':'@skip_space@4','?ReadAsStringUntilWhitespace@':'@read_word@12',
 '?ReadNextItemAsQuotedString@':'@read_quoted@12','?GetRegionNumberFromName@':'@find_region@12','?ReadAsStringUntilPastString@':'@read_past@16','?SkipPastString@':'@skip_past@12','??0CStringParser@@QAE@ABVCCharString':'@parser_ctor@24','??0CPersistContext@@QAE@AAVCStringParser':'@context_ctor@32','??1CBaseClass@@UAE':'@base_dtor@4'},HEAP+'''
// strings: the object holds a number; the texts are kept here, and every one made must be destroyed once
class CCharString { public: int n; };
static char g_text[256][64]; static bool g_alive[256]; static int g_strings, g_live, g_bad; static char g_log[1024];
static void Log(const char* what, const char* text, int v) { char b[128]; sprintf(b, "%s%s%d;", what, text, v); if (strlen(g_log) + strlen(b) < sizeof g_log) strcat(g_log, b); else ++g_bad; }
static void New(CCharString* s, const char* t, int len) { if (g_strings >= 255 || len > 60) { ++g_bad; len = 0; } s->n = ++g_strings; memcpy(g_text[s->n], t, len); g_text[s->n][len] = 0; g_alive[s->n] = true; ++g_live; }
static const char* Text(const CCharString* s) { if (s->n <= 0 || s->n > 255 || !g_alive[s->n]) { ++g_bad; return ""; } return g_text[s->n]; }
struct Parser { void* vptr; char* string; int base; CCharString file; CCharString temp; void** comments; void* callback; int cursor[3]; };   // 0x28 bytes, the position at +0x20
struct Region { unsigned char a[0x18]; CCharString name; unsigned char b[0x58 - 0x1c]; };
struct Stream { void* vptr; long position, length; const unsigned char* chunk; long chunkPosition, chunkLength; void* source; };
class CPersistContext { public: void* p0; void* p1; Parser* parser; void* p3; void* p4; unsigned char f[4]; long mode; long binary; void* p8; Stream* in; void* out; template<class T> void Transfer(T& value); };
static unsigned char g_map[0x60]; static Region g_regions[8]; static CPersistContext g_context; static Region* g_default; static Parser* g_parser; static CPersistContext* g_inner; static char g_body[64]; static void* g_nodes[4]; static int g_comments, g_names; static const unsigned char* g_out = (const unsigned char*)0x7770;
extern "C" void __fastcall overflow(void*, void*, void*, long) { ++g_bad; }
extern "C" void __fastcall crc(void* t, void*, const char* key) { if (t != &g_context || *key) ++g_bad; Log("crc", "", 0); }
extern "C" void __fastcall write(void* t, void*, long v) { if (t != g_out) ++g_bad; Log("write", "", v); }
extern "C" void* __fastcall region_ctor(void* t) { if (g_default) ++g_bad; g_default = (Region*)t; return t; }
extern "C" void __fastcall region_dtor(void* t) { if (t != g_default) ++g_bad; g_default = 0; Log("~default", "", 0); }
extern "C" void __fastcall resize(Region** t, void*, unsigned n, const Region* x) { if ((unsigned char*)t != g_map + 0x2c || x != g_default || !x) ++g_bad; Log("resize", "", n); t[0] = g_regions; t[1] = g_regions + n; t[2] = g_regions + 8; }
template<> void CPersistContext::Transfer<CCharString>(CCharString& s) { if (this != &g_context) ++g_bad; if (*Text(&s)) ++g_bad; sprintf(g_text[s.n], "name%d", ++g_names); Log("name", "", g_names); }
extern "C" void* __fastcall str_ctor(CCharString* t) { New(t, "", 0); return t; }
extern "C" void* __fastcall str_text(CCharString* t, void*, const char* s, long len) { if (len != -1) ++g_bad; New(t, s, (int)strlen(s)); return t; }
extern "C" void __fastcall str_dtor(CCharString* t) { Text(t); if (t->n > 0 && t->n < 256) { g_alive[t->n] = false; --g_live; } t->n = -1; }
extern "C" void* __fastcall str_assign(CCharString* t, void*, const CCharString* s) { int i = (int)((Region*)((char*)t - 0x18) - g_regions); if (i < 0 || i > 7 || t != &g_regions[i].name) ++g_bad; Log("assign ", Text(s), i); return t; }
extern "C" void __fastcall transfer(Region* t, void*, CPersistContext* c) { int i = (int)(t - g_regions); if (i < 0 || i > 7 || t != &g_regions[i]) ++g_bad; if (c == &g_context) Log("load", "", i); else { if (c != g_inner || c->parser != g_parser) ++g_bad; Log("load ", g_body, i); } }
static char* At(Parser* p) { return p->string + p->cursor[1]; }
extern "C" long __fastcall skip_space(Parser* p) { while (*At(p) == ' ') ++p->cursor[1]; return 0; }
extern "C" void* __fastcall read_word(Parser* p, void*, CCharString* r) { char* a = At(p); while (*At(p) && *At(p) != ' ') ++p->cursor[1]; New(r, a, (int)(At(p) - a)); Log("word ", Text(r), 0); return r; }
extern "C" bool __fastcall read_quoted(Parser* p, void*, CCharString* s) { Text(s); if (*At(p) != '"') { ++g_bad; return false; } ++p->cursor[1]; char* a = At(p); while (*At(p) && *At(p) != '"') ++p->cursor[1]; int n = (int)(At(p) - a); memcpy(g_text[s->n], a, n); g_text[s->n][n] = 0; if (*At(p)) ++p->cursor[1]; return true; }
extern "C" long __fastcall find_region(void* t, void*, const CCharString* s) { if (t != g_map) ++g_bad; const char* x = Text(s); return *x == 'r' ? x[1] - '0' : *x == 'z' ? 0 : -1; }       // "r3" is region 3, "z" region 0, others unknown
extern "C" void* __fastcall read_past(Parser* p, void*, CCharString* r, const CCharString* end) { char* a = At(p); char* e = strstr(a, Text(end)); if (!e) { ++g_bad; e = a; } New(r, a, (int)(e - a)); p->cursor[1] += (int)(e - a + strlen(Text(end))); Log("past ", Text(end), 0); return r; }
extern "C" bool __fastcall skip_past(Parser* p, void*, const CCharString* end) { char* a = At(p); char* e = strstr(a, Text(end)); if (!e) { ++g_bad; e = a; } p->cursor[1] += (int)(e - a + strlen(Text(end))); Log("skip ", Text(end), 0); return true; }
extern "C" void* __fastcall parser_ctor(Parser* t, void*, const CCharString* text, void* callback, const CCharString* file, long offset) { if (g_parser || callback || *Text(file) || offset) ++g_bad; g_parser = t; strcpy(g_body, Text(text)); New(&t->file, "f", 1); New(&t->temp, "t", 1);
    void** ring = 0; for (int i = 0; i <= g_comments; ++i) { void** q = (void**)malloc(16); g_nodes[i] = q; if (!ring) { ring = q; q[0] = q[1] = q; } else { q[0] = ring; q[1] = ring[1]; ((void**)ring[1])[0] = q; ring[1] = q; } } t->comments = ring; g_frees = 0; return t; }
extern "C" void* __fastcall context_ctor(CPersistContext* t, void*, Parser* p, void* callback, unsigned defaults, void* definitions, void* symbols, void* clean) { if (p != g_parser || callback || (defaults & 0xff) != 1 || definitions || symbols || clean) ++g_bad; g_inner = t; t->parser = p; return t; }
extern "C" void __fastcall base_dtor(Parser* t) { if (t != g_parser || t->file.n != -1 || t->temp.n != -1 || g_frees != g_comments + 1) ++g_bad; for (int i = 0; i <= g_comments; ++i) if (Freed(g_nodes[i]) != 1) ++g_bad; g_parser = 0; Log("~parser", "", 0); }
extern "C" void __fastcall row(void* t, void*, CPersistContext* c);
static void Reset() { memset(g_map, 0, sizeof g_map); *(Region**)(g_map + 0x2c) = g_regions; memset(g_alive, 0, sizeof g_alive); g_strings = g_live = g_bad = g_names = 0; g_default = 0; g_parser = 0; g_inner = 0; g_log[0] = 0; memset(&g_context, 0, sizeof g_context); g_context.out = (void*)g_out; }
''','''    char want[1024], b[64];
    for (int count = 0; count <= 6; ++count) {                                  // load from a binary stream
        ++g_case; Reset(); unsigned char data[4]; memcpy(data, &count, 4); Stream s = { 0, 40, 900, data, 0, 4, 0 }; g_context.mode = 2; g_context.in = &s;
        row(g_map, 0, &g_context);
        sprintf(want, "crc0;resize%d;~default0;", count); for (int i = 1; i < count; ++i) { sprintf(b, "name%d;assign name%d%d;load%d;", i, i, i, i); strcat(want, b); }
        CHECK(g_bad == 0 && g_live == 0 && g_default == 0 && strcmp(want, g_log) == 0 && s.position == 44 && s.chunk == data + 4 && s.chunkLength == 0);
    }
    ++g_case; Reset(); g_context.mode = 3; row(g_map, 0, &g_context);           // the saving mode writes the count, 0
    CHECK(g_bad == 0 && g_live == 0 && strcmp("crc0;write0;resize0;~default0;", g_log) == 0);
    static const struct { const char* name; int index; } names[4] = { { "r3", 3 }, { "z", 0 }, { "none", -1 }, { "r1", 1 } };
    const int modes[3] = { 0, 1, 4 };
    for (int m = 0; m < 3; ++m) for (int c = 0; c < 85; ++c) {                  // from a text: up to three blocks, each of four names
        ++g_case; Reset(); g_comments = c % 3; int n = c < 1 ? 0 : c < 5 ? 1 : c < 21 ? 2 : 3, k = c - (n == 0 ? 0 : n == 1 ? 1 : n == 2 ? 5 : 21); char text[256] = "  "; want[0] = 0;
        for (int i = 0; i < n; ++i, k /= 4) {
            const char* name = names[k % 4].name; int index = names[k % 4].index; sprintf(b, "REGION \\"%s\\" s%d END_REGION  ", name, i); strcat(text, b); strcat(want, "word REGION0;");
            if (index > 0) sprintf(b, "past END_REGION0;load  s%d %d;~parser0;", i, index); else sprintf(b, "skip END_REGION0;"); strcat(want, b);
        }
        Parser p; memset(&p, 0, sizeof p); p.string = text; g_context.mode = modes[m]; g_context.parser = &p;
        row(g_map, 0, &g_context);
        CHECK(g_bad == 0 && g_live == 0 && g_parser == 0 && strcmp(want, g_log) == 0 && p.cursor[1] == (int)strlen(text));
    }
''')
