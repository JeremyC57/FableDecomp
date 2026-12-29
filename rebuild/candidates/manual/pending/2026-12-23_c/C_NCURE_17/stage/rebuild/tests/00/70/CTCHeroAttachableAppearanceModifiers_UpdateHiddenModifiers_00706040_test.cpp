// Behaviour test of 0x00706040, run on the object of the row: every modifier is shown first; then a shown one hides those of the lower layers that cover the same part of the body
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
// Every case runs twice: with other holders of the definitions, and without, so that the last release ends them ("ends def5" in the log).
#define ROW "00706040"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
typedef unsigned long D;
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("%s line %d: %s after %s\n", ROW, __LINE__, #c, g_log + (g_len > 300 ? g_len - 300 : 0)); } } while (0)

// The log: one word per call that leaves the function, with its arguments; what was written into a watched object since the last call stands before it.
static char g_log[60000]; static int g_len;
static void Put(const char* form, ...) { char b[600]; va_list a; va_start(a, form); int n = _vsnprintf(b, sizeof b - 1, form, a); va_end(a); b[sizeof b - 1] = 0; if (n < 0) n = (int)strlen(b); if (g_len + n < (int)sizeof g_log) { memcpy(g_log + g_len, b, n + 1); g_len += n; } }

// Watched objects. A counted one has its reference count at +4: that is not logged, it has to be the old one at the end.
struct Object { char name[72]; char* at; int size; char* old; bool counted; long held; bool gone; D from; };
static Object g_objects[800]; static int g_count; static char g_space[1800000]; static int g_used;
// The holders of a counted object beside the function: four more and the one that the test itself stands for, or (g_last) none more, so that the function's own handle is the last one and the object is ended.
static bool g_last;
static Object* Find(D p) { for (int i = g_count; i--; ) if (p >= (D)g_objects[i].at && p < (D)g_objects[i].at + g_objects[i].size) return &g_objects[i]; return 0; }
static Object* Named(const char* name) { for (int i = 0; i < g_count; ++i) if (!g_objects[i].gone && !strcmp(g_objects[i].name, name)) return &g_objects[i]; return 0; }
static Object* Make(const char* name, int size, void** table = 0, bool counted = false)
{
    Object* o = &g_objects[g_count++]; CHECK(g_count < 800 && g_used + 2 * size < (int)sizeof g_space); strncpy(o->name, name, 71); o->name[71] = 0; o->size = size; o->at = g_space + g_used; o->old = o->at + size; g_used += 2 * size;
    memset(o->at, 0, 2 * size); if (table) *(void***)o->at = table; o->counted = counted; o->gone = false; o->from = 0; o->held = !counted ? 0 : g_last ? 1 : 5; if (counted) *(long*)(o->at + 4) = o->held; return o;
}
// The child of that name of one component; another component has another child of the same name ("NAME#2").
static Object* ChildOf(D parent, char* name) { int n = (int)strlen(name), k = 1; for (int i = 0; i < g_count; ++i) { Object* o = &g_objects[i]; if (o->gone || strncmp(o->name, name, n) || (o->name[n] && o->name[n] != '#')) continue; if (!o->from || o->from == parent) return o; ++k; } if (k > 1) sprintf(name + (n < 66 ? n : 66), "#%d", k); return 0; }
static void Known(Object* o) { memcpy(o->old, o->at, o->size); }

// Memory: never given out twice, so nothing freed is read; everything has to be given back once.
static char g_heap[400000]; static unsigned g_top; struct Piece { char* at; unsigned size; bool live; }; static Piece g_pieces[3000]; static int g_piece; static bool g_inside;
static void* Take(unsigned size) { Piece& p = g_pieces[g_piece++]; p.at = g_heap + g_top; p.size = size; p.live = true; g_top += (size + 15) & ~15u; CHECK(g_top < sizeof g_heap && g_piece < 3000); memset(p.at, 0x5a, size); return p.at; }
static Piece* Part(D a) { for (int i = g_piece; i--; ) if (a >= (D)g_pieces[i].at && a < (D)g_pieces[i].at + g_pieces[i].size) return &g_pieces[i]; return 0; }
static void Give(void* a) { if (!a) return; Piece* p = Part((D)a); if (!p || p->at != a || !p->live) { CHECK(!"gives back what is not there"); return; } p->live = false; }
extern "C" void* __cdecl malloc(unsigned size) { static char own[100000]; static unsigned at; if (g_inside) return Take(size); void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void* p) { if (g_inside) Give(p); }
void* __cdecl operator new(unsigned size) { return Take(size); }
void __cdecl operator delete(void* p) { Give(p); }

// Texts: a string object holds the address of a plain text of the test; made and ended once.
static const void* g_live[600]; static int g_lives;
static const char* Keep(const char* a) { static char pool[200000]; static int at; for (int i = 0; i < at; i += (int)strlen(pool + i) + 1) if (!strcmp(pool + i, a)) return pool + i; char* p = pool + at; strcpy(p, a); at += (int)strlen(p) + 1; CHECK(at < 199000); return p; }
static D Word(const char* text) { return (D)Keep(text); }
static int Lives(const void* p) { for (int i = 0; i < g_lives; ++i) if (g_live[i] == p) return i; return -1; }
static void NewText(D s, const char* text) { CHECK(Lives((void*)s) < 0); *(D*)s = Word(text); g_live[g_lives++] = (void*)s; }
static void EndText(D s) { int i = Lives((void*)s); if (i < 0) { CHECK(!"ends a text that is not there"); return; } g_live[i] = g_live[--g_lives]; }
static const char* Text(D s) { const char* t = *(const char**)s; return t ? t : ""; }

// The log of a case without other holders: the first log with "ends NAME" at every place of "PLACE NAME|..".
static const char* Ended(const char* log, const char* ends) { static char all[60000]; char* w = all; const char* r = log; while (*ends) { char* e; const char* at = log + strtol(ends, &e, 10); memcpy(w, r, at - r); w += at - r; r = at; strcpy(w, "ends"); w += 4; while (*e != '|') *w++ = *e++; *w++ = ' '; ends = e + 1; } strcpy(w, r); return all; }

// Every node of a ring has to point back at the one before it.
static void RingIsWhole(D* h) { D* n = h; do { D* m = (D*)n[0]; CHECK(m[1] == (D)n); n = m; } while (n != h); }
// What the outside answers: "Name=1,0,2" gives the answers in turn, the last one stays.
static const char* g_answers; static int g_asked[60];
static double Answer(const char* name, double usual)
{
    const char* p = g_answers; int n = (int)strlen(name), k = 0;
    for (; p && *p; ++k) {
        const char* e = strchr(p, ';');
        if (!strncmp(p, name, n) && p[n] == '=') { p += n; for (int i = g_asked[k]++; ; --i) { ++p; const char* c = strpbrk(p, ",;"); if (i <= 0 || !c || *c == ';') return atof(p); p = c; } }
        p = e ? e + 1 : 0;
    }
    return usual;
}

// One value of memory as text: an object of the test by name, a piece of memory with what it holds, a number, or a float.
static void Value(D v, int depth);
static void Inside(char* at, int size, int depth) { Put("<"); for (int i = 0; i + 4 <= size; i += 4) { D v = *(D*)(at + i); if (i) Put(" "); if (v == 0x5a5a5a5a) Put("?"); else if (depth <= 0) Put("."); else Value(v, depth - 1); } Put(">"); }
static void Value(D v, int depth)
{
    Object* o = Find(v); if (o) { Put(v == (D)o->at ? "%s" : "%s+%lx", o->name, v - (D)o->at); return; }
    Piece* p = Part(v); if (p) { if (!p->live) Put("gone"); else if (depth > 0) Inside(p->at, (int)p->size, depth); else Put("mem"); return; }
    if (v < 0x10000 || v > 0xffff0000) { Put("%ld", (long)v); return; }
    if (v >= 0x400000 && v < 0x2000000) { Put("static"); return; }
    if ((v & 0x7f800000) >= 0x30000000 && (v & 0x7f800000) <= 0x50000000) { Put("%gf", *(float*)&v); return; }
    Put("%08lx", v);
}
static void Look()
{
    for (int i = 0; i < g_count; ++i) { Object* o = &g_objects[i]; if (!memcmp(o->at, o->old, o->size)) continue; for (int k = 0; k + 4 <= o->size; k += 4) if (memcmp(o->at + k, o->old + k, 4)) { if (o->counted && k == 4) continue;
#ifdef OWN_NAMES
        if ((o->size == 0x400 && (k == 0x24 || k == 0x28) && strcmp(o->name, "this")) || !strcmp(o->name, "states")) continue;   // told at the end
#endif
        Put("{%s+%x=", o->name, k); Value(*(D*)(o->at + k), 0); Put("} "); *(D*)(o->old + k) = *(D*)(o->at + k); } }
}
static bool Stack(D p) { char here; return p > (D)&here - 0x100 && p < (D)&here + 0x8000; }

struct Sig { const char* name; bool member; const char* args; char back; const char* cls; };
static void* t_Def[24];

static void** Table(const char* cls, const char* name) { (void)cls; (void)name;    return 0; }
#define DEFTABLE t_Def
static void Special(const Sig& s, D self, D hidden, D* a);
static void Fill(Object* o, const char* name, const char* words, D* a);   // the row's own contents of a new object
static void Side(const char* name, D self, D* a);                         // what a call writes back
static float g_float;
static D Do(const Sig& s, D self, D second, D* stack)
{
    int g_len0 = g_len; D regs[2]; regs[0] = self; regs[1] = second; int used = 0, wide = 0; D hidden = 0, a[14]; Look(); g_len0 = g_len; bool big = strchr("SW23LXDOZ", s.back) != 0;
    if (s.member) { if (big) hidden = *stack++; Object* o = Find(self); if (o && strcmp(o->name, "this")) Put(self == (D)o->at ? "%s." : "%s+%lx.", o->name, self - (D)o->at); else if (o && self != (D)o->at) Put("this+%lx.", self - (D)o->at); else if (!o && self && !Stack(self) && !Part(self) && (self < 0x400000 || self >= 0x2000000)) Put("a wrong object %08lx.", self);
#ifdef OWN_NAMES
        g_shift = 0; Whose(s.name, self, o != 0);
#endif
    }
    else if (big) hidden = regs[used++];
    int start = g_len0; Put("%s(", s.name); int first = g_len; char words[72]; words[0] = 0;
    for (int i = 0; s.args[i]; ++i) {
        char c = s.args[i]; if (i) Put(",");
        if (!s.member && used < 2 && !strchr("fvwGqh4d", c)) a[i] = regs[used++]; else { a[i] = strchr("vwq4d", c) ? (D)stack : c == 'G' ? (D)stack : *stack; if (c == 't') a[i] = (D)stack; stack += c == 'v' || c == 'G' || c == 'd' ? 2 : c == 'w' ? 3 : c == 'q' || c == '4' ? 4 : 1; }
        switch (c) {
        case 's': case 'z': { const char* t = c == 's' ? Text(a[i]) : (const char*)a[i]; Put("'%s'", t); if (!words[0]) strncpy(words, t, 70); break; }
        case 'd': { D* v = (D*)a[i]; Put("%ld", (long)v[0]); D* h = (D*)v[1]; RingIsWhole(h); for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; Give(k); } Give(h); break; }   // a deletion and its list of parents, by value: the called function ends it
        case 'R': Put("%s", Text(a[i] + 0x18)); break;
        case 'u': { char t[80]; int k = 0; for (const unsigned short* w = (const unsigned short*)a[i]; *w && k < 79; ++w) t[k++] = *w == '\n' ? '/' : (char)*w; t[k] = 0; Put("L'%s'", t); break; }
        case 't': Put("'%s'", Text(a[i])); if (!words[0]) strncpy(words, Text(a[i]), 70); EndText(a[i]); break;
        case 'f': Put("%g", *(float*)&a[i]); break;
        case 'b': Put("%d", (int)(a[i] & 0xff)); break;
        case 'h': Put("#%08lx", a[i]); break;
        case '2': case 'v': { float* v = (float*)a[i]; Put("%g %g", v[0], v[1]); break; }
        case '3': case 'w': { float* v = (float*)a[i]; Put("%g %g %g", v[0], v[1], v[2]); break; }
        case '4': case 'q': { float* v = (float*)a[i]; Put("%g %g %g %g", v[0], v[1], v[2], v[3]); break; }
        case 'g': case 'G': { D* v = (D*)a[i]; Value(v[0], 7); if (v[1]) Put("*%ld", *(long*)v[1]); break; }
        case 'r': Put("%ld", *(long*)a[i]); break;
        case 'p': if (!a[i]) Put("0"); else if (Stack(a[i])) Put("out"); else Value(a[i], 7); break;
        default: Put("%ld", (long)a[i]);
        }
    }
    (void)wide; int last = g_len; Put(") ");
#ifdef OWN_NAMES
    bool quiet = Quiet(s.name);
#else
    bool quiet = false;
#endif
    Side(s.name, self, a); D r = hidden; char full[72]; int n = last - first; if (n > 50) n = 50; memcpy(full, g_log + first, n); full[n] = 0; if (quiet) { g_len = start; g_log[g_len] = 0; }
    switch (s.back) {
    case 'v': return 0;
    case 'b': return Answer(s.name, 1) != 0;
    case 'i': return (D)(long)Answer(s.name, 7);
    case 'f': g_float = (float)Answer(s.name, 1.5); return 0;
    case 'T': return self;
    case 'S': {
        char b[80];
#ifdef OWN_NAMES
        Object* o = s.member ? Find(self) : 0; _snprintf(b, 79, "%.30s%s%.20s%s%.24s%s", o ? o->name : "", o ? "." : "", s.name, words[0] || full[0] ? "(" : "", words[0] ? words : full, words[0] || full[0] ? ")" : ""); b[79] = 0;
#else
        sprintf(b, words[0] ? "%s'%s'" : "%s", s.name, words);
#endif
        if (!strcmp(s.name, "GetTextBySymbol")) strcpy(b, words);
        NewText(r, b); break; }
    case '2': case '3': { static float f; f = (float)Answer(s.name, 10); 
#ifdef OWN_NAMES
        f += g_shift;
#endif
        for (int i = 0; i < s.back - '0'; ++i) ((float*)r)[i] = f + i; break; }
    case 'D': { if (!s.args[0]) { Special(s, self, hidden, a); break; } char b[72]; long k = (long)a[0]; if (Answer("nodef", -1) == k || !k || !Answer(s.name, 1)) { *(D*)r = 0; break; } sprintf(b, "def%ld", k); Object* o = Named(b); if (!o) { int first = g_count; o = Make(b, 0x240, DEFTABLE, true); if (g_last) *(long*)(o->at + 4) = o->held = 0;   // nobody else holds what a lookup gives
        Fill(o, b, words, a); while (first < g_count) Known(&g_objects[first++]); } ++*(long*)(o->at + 4); *(D*)r = (D)o->at; break; }
    case 'p': {
        if (!Answer(s.name, 1)) return 0;
#ifdef OWN_NAMES
        if (!strcmp(s.name, "GetStates")) return self + 0x24;
        if (!strcmp(s.name, "GetChildren")) return self + 0xb0;
        if (words[0] && !Answer(words, 1)) return 0;
#endif
        char b[72]; if (words[0]) strncpy(b, words, 70); else {
#ifdef OWN_NAMES
            Object* w = s.member && !full[0] ? Find(self) : 0; if (w && strcmp(w->name, "this")) _snprintf(b, 71, "%.40s.%.28s", w->name, s.name); else
#endif
            _snprintf(b, 71, full[0] ? "%s(%s)" : "%s", s.name, full); } b[70] = 0; bool child = !strcmp(s.name, "FindChild"); Object* o = child ? ChildOf(self, b) : Named(b);
        if (o && !strncmp(s.name, "Create", 6)) { int k = 2; char c[72]; do _snprintf(c, 71, "%.60s#%d", b, k++); while (Named(c)); strcpy(b, c); o = 0; }
        if (!o) { int first = g_count; o = Make(b, 0x400, Table(s.cls, b)); if (child) o->from = self; Fill(o, s.name, words, a); while (first < g_count) Known(&g_objects[first++]); }
        return (D)o->at; }
    default: Special(s, self, hidden, a);
    }
    return r;
}
#define SIG(n, m, a, b, c) static const Sig s = { n, m, a, b, c }
#define CALL0(id, sig) extern "C" D __fastcall id(D x, D y) { sig; return Do(s, x, y, 0); }
#define CALL(n, id, sig) extern "C" D __fastcall id(D x, D y, A##n z) { sig; return Do(s, x, y, z.v); }
#define FCALL0(id, sig) extern "C" float __fastcall id(D x, D y) { sig; Do(s, x, y, 0); return g_float; }
#define FCALL(n, id, sig) extern "C" float __fastcall id(D x, D y, A##n z) { sig; Do(s, x, y, z.v); return g_float; }
struct A1 { D v[1]; }; struct A2 { D v[2]; };
#define FIELD(base, offset, type) (*(type*)((char*)(base) + (offset)))
// The components of a thing: the presence bit at +0x20 and the sorted map of (kind, component) at +0x44.
// Beside every kind stand its two neighbours, whose component is a wrong one, so that a lookup of a wrong kind is seen.
static void Enter(D* m, long kind, D component, bool real)
{
    D* e = (D*)m[0]; while (e < (D*)m[1] && (long)e[0] < kind) e += 2;
    if (e < (D*)m[1] && (long)e[0] == kind) { if (real) e[1] = component; return; }
    CHECK(m[1] < m[2]); for (D* k = (D*)m[1]; k > e; k -= 2) { k[0] = k[-2]; k[1] = k[-1]; } e[0] = kind; e[1] = component; m[1] += 8;
}
static D g_pairs[64][64], g_pairsWere[64][64];   // the function only reads them
static void Component(Object* thing, long kind, D component)
{
    static int at; D* m = (D*)(thing->at + 0x44); if (!m[0]) { m[0] = m[1] = (D)g_pairs[at++ & 63]; m[2] = m[0] + sizeof g_pairs[0]; }
    Object* wrong = Named("a wrong component"); if (!wrong) wrong = Make("a wrong component", 0x40);
    ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31); Enter(m, kind, component, true); Enter(m, kind - 1, (D)wrong->at, false); Enter(m, kind + 1, (D)wrong->at, false); memcpy((char*)g_pairsWere + (m[0] - (D)g_pairs), (void*)m[0], sizeof g_pairs[0]);
}
// std::list<long>: a head word that holds the address of a ring of nodes { next, previous, value }.
static void Append(D list, long value) { D* end = *(D**)list; D* n = (D*)malloc(12); n[0] = (D)end; n[1] = end[1]; n[2] = value; ((D*)end[1])[0] = (D)n; end[1] = (D)n; }
static void NewList(D list, const char* values) { D* end = (D*)malloc(12); end[0] = end[1] = (D)end; *(D**)list = end; for (; values && *values; values = strchr(values, ' ') ? strchr(values, ' ') + 1 : 0) Append(list, atol(values)); }
extern "C" void __fastcall DropList(D self, D) { D* end = *(D**)self; RingIsWhole(end); for (D* n = (D*)end[0]; n != end; ) { D* k = n; n = (D*)n[0]; Give(k); } Give(end); }
// A map (head word, count) over nodes { colour, parent, left, right, key, value } in ascending order.
static void NewMap(D at, int n, const long* keys, const float* values) { D* h = (D*)Make("head", 0x18)->at; D* last = h; h[2] = h[3] = (D)h; for (int i = 0; i < n; ++i) { char b[16]; sprintf(b, "node%ld", keys[i]); D* e = (D*)Make(b, 0x18)->at; e[1] = (D)last; last[i ? 3 : 1] = (D)e; if (!i) h[2] = (D)e; h[3] = (D)e; e[4] = keys[i]; *(float*)&e[5] = values[i]; last = e; if (!i) ; } *(D**)at = h; ((D*)at)[1] = n; }
extern "C" void __cdecl Rebalance(D node, D* root) { *(char*)node = 1; }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" D __fastcall CopyText(D self, D, A1 a) { NewText(self, Text(a.v[0])); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
extern "C" D __fastcall BitTest(D self, D, A1 a) { return ((D*)self)[a.v[0] >> 5] >> (a.v[0] & 31) & 1; }
extern "C" D __fastcall Item(D self, D) { return *(D*)(self + 4); }
extern "C" D __fastcall Differs(D self, D, A1 a) { return strcmp(Text(self), (const char*)a.v[0]) != 0; }
extern "C" D __fastcall Equals(D self, D, A1 a) { return strcmp(Text(self), (const char*)a.v[0]) == 0; }
extern "C" D __fastcall EqualTexts(D self, D, A1 a) { return strcmp(Text(self), Text(a.v[0])) == 0; }
extern "C" D __fastcall AssignText(D self, D, A1 a) { *(D*)self = *(D*)a.v[0]; return self; }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); Look(); CHECK(o && o->counted && !o->gone && !o->held && *(long*)(o->at + 4) == 0); if (!o) return; Put("ends %s ", o->name); o->gone = true; memset(o->at + 4, 0xdd, o->size - 4); Known(o); }
// The function starts on a stack full of 0x5A, in the second run of 0xC1 (as a float a number of usual size, as an address none that the program has), so that a start value that it does not write is seen.
static char* g_below;
static D Fresh(D self) { char below[0x8000]; g_below = below; memset(below, g_last ? 0xc1 : 0x5a, sizeof below); return self; }

CALL0(GetDefinitionManager, SIG("GetDefinitionManager", true, "", 'p', "CGameDefinitionManager"))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(2, GetPDefFromGlobalIndex_2, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; long k = atol(o->name + 3); if (k > 100) FIELD(o->at, 0x40, long) = k == 101 ? 1 : k == 102 ? 2 : k == 103 ? 4 : k == 111 ? 8 : k == 112 ? 3 : k == 113 ? 16 : k == 121 ? 8 : k == 122 ? 4 : 32; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a;  }
extern "C" D __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?UpdateHiddenModifiers@CTCHeroAttachableAppearanceModifiers@@AAEXXZ")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex_2@16")
struct Case { const char* answers; int set; const char* log; const char* ends; };   // the log with other holders of the definitions; and what is ended without them: the place in that log and the name
static const Case g_cases[] = {
    { "", 0, "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(23) def23.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(123) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) 000011111", "272 def111|272 def11|408 def112|408 def12|544 def113|544 def13|678 def101|678 def1|812 def102|812 def2|946 def103|946 def3|946 def121|946 def21|1218 def111|1218 "
     "def11|1354 def112|1354 def12|1490 def113|1490 def13|1624 def101|1624 def1|1758 def102|1758 def2|1892 def103|1892 def3|1892 def122|1892 def22|2164 def111|2164 def11|2300 "
     "def112|2300 def12|2436 def113|2436 def13|2570 def101|2570 def1|2704 def102|2704 def2|2838 def103|2838 def3|2838 def123|2838 def23|3108 def101|3108 def1|3242 def102|3242 "
     "def2|3376 def103|3376 def3|3376 def112|3376 def12|3646 def101|3646 def1|3780 def102|3780 def2|3914 def103|3914 def3|3914 def113|3914 def13|" }, // the second layer has 8, 3 and 16, the third 8, 4 and 32
    { "nodef=12", 0, "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(23) def23.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(123) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) 110011111", "272 def111|272 def11|479 def113|479 def13|613 def101|613 def1|747 def102|747 def2|881 def103|881 def3|881 def121|881 def21|1153 def111|1153 def11|1360 def113|1360 "
     "def13|1494 def101|1494 def1|1628 def102|1628 def2|1762 def103|1762 def3|1762 def122|1762 def22|2034 def111|2034 def11|2241 def113|2241 def13|2375 def101|2375 def1|2509 "
     "def102|2509 def2|2643 def103|2643 def3|2643 def123|2643 def23|2984 def101|2984 def1|3118 def102|3118 def2|3252 def103|3252 def3|3252 def113|3252 def13|" }, // a piece without a definition
    { "part:CAppearanceModifierDef=0", 0, "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(23) "
     "def23.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CAppearanceModifierDef') GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CAppearanceModifierDef') 111111111", "108 def21|216 def22|324 def23|432 def11|540 def12|648 def13|" }, // nothing has the part
    { "", 1, "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(23) def23.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(123) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(1) def1.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(101) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(2) def2.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(102) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(3) def3.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(103) 110000111", "270 def101|270 def1|404 def102|404 def2|538 def103|538 def3|538 def121|538 def21|808 def101|808 def1|942 def102|942 def2|1076 def103|1076 def3|1076 def122|1076 "
     "def22|1346 def101|1346 def1|1480 def102|1480 def2|1614 def103|1614 def3|1614 def123|1614 def23|" }, // an empty layer
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    static long entries[3][3][2]; static D layers[3][3]; for (int l = 0; l < 3; ++l) { for (int k = 0; k < 3; ++k) { entries[l][k][0] = l * 10 + k + 1; entries[l][k][1] = 0; } layers[l][0] = (D)entries[l]; layers[l][1] = (D)entries[l + (l < 2)] - (l == 2 ? 0 : 0); layers[l][1] = (D)entries[l] + 8 * 3; layers[l][2] = layers[l][1]; }
    if (set & 1) layers[1][1] = layers[1][0]; FIELD(self, 0x30, D) = (D)layers; FIELD(self, 0x34, D) = FIELD(self, 0x38, D) = (D)layers + sizeof layers;
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Subject(Fresh(self), 0); for (int l = 0; l < 3; ++l) for (int k = 0; k < 3; ++k) Put("%d", (int)(entries[l][k][1] & 0xff)); g_inside = false; Look(); 
    CHECK(g_lives == 0); CHECK(!memcmp(g_pairs, g_pairsWere, sizeof g_pairs)); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && !g_objects[i].gone && *(long*)(g_objects[i].at + 4) != g_objects[i].held) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;

    for (i = 0; i < 2 * (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        const Case& c = g_cases[i / 2]; g_last = i % 2 != 0; Run(c);
        const char* log = g_last ? Ended(c.log, c.ends) : c.log;
        if (strcmp(g_log, log)) { ++g_fails; printf("case %d%s ran\n%s\nexpected\n%s\n", i / 2, g_last ? ", last holder," : "", g_log, log); }
    }

    if (g_fails) { printf("00706040 FAIL\n"); return 1; }
    printf("00706040_TEST PASS\n");
    return 0;
}
