// Behaviour test of 0x005B4EBA, run on the object of the row: what an item or a suit would give in armour, looks and price, beside what is worn at the same places
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
// Every case runs twice: with other holders of the definitions, and without, so that the last release ends them ("ends def5" in the log).
#define ROW "005b4eba"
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
CALL(1, GetDefGlobalIndexFromName, SIG("GetDefGlobalIndexFromName", true, "s", 'i', ""))
CALL(1, GetNumberOfItemsOfTypeInInventory, SIG("GetNumberOfItemsOfTypeInInventory", true, "i", 'i', ""))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(2, GetAppearanceModifierList, SIG("GetAppearanceModifierList", true, "pi", 'v', ""))
CALL(1, IsValidStockItem, SIG("IsValidStockItem", true, "i", 'b', ""))
CALL(2, GetCurrentBuyPrice, SIG("GetCurrentBuyPrice", true, "ii", 'i', ""))
FCALL(1, GetTypeBalancedAttractiveness, SIG("GetTypeBalancedAttractiveness", true, "p", 'f', ""))
FCALL(1, GetTypeBalancedScariness, SIG("GetTypeBalancedScariness", true, "p", 'f', ""))
FCALL(1, GetTypeBalancedGoodstrength, SIG("GetTypeBalancedGoodstrength", true, "p", 'f', ""))
CALL(2, GetPDefFromGlobalIndex_2, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
// std::set<EClothingSuitPart>: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
extern "C" D __fastcall SetInsert(D self, D, A2 a) { D* v[40]; D* set = (D*)self; int n = Nodes((D*)set[0], v), i = 0; long key = *(long*)a.v[1]; while (i < n && (long)v[i][4] < key) ++i; CHECK(i == n || (long)v[i][4] != key); for (int k = n; k > i; --k) v[k] = v[k - 1]; v[i] = (D*)malloc(20); v[i][0] = 1; v[i][4] = key; Chain(set, v, n + 1); ((D*)a.v[0])[0] = (D)v[i]; *(char*)(a.v[0] + 4) = 1; return a.v[0]; }
extern "C" D __fastcall SetErase(D self, D, A1 a) { D* v[40]; D* set = (D*)self; int n = Nodes((D*)set[0], v), i = 0; long key = *(long*)a.v[0]; Look(); Put("erase(%ld) ", key); while (i < n && (long)v[i][4] != key) ++i; if (i == n) return 0; Give(v[i]); for (; i + 1 < n; ++i) v[i] = v[i + 1]; Chain(set, v, n - 1); return 1; }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strcmp(name, "GetDefinitionManager")) { Object* d = Make("stats", 0x100, t_Def); FIELD(o->at, 0xdc, D) = (D)d->at; }long k = !strncmp(o->name, "def", 3) ? atol(o->name + 3) : -1; if (k > 100) { FIELD(o->at, 0x28, long) = 1000 + k; FIELD(o->at, 0x64, long) = k == 131 ? 41 : 0; FIELD(o->at, 0x4c, long) = k == 121 || k == 130 || k == 104 ? 2 : k == 122 || k == 132 ? 4 : 5; FIELD(o->at, 0x5c, long) = k == 121 || k == 130 ? 8 : 9; FIELD(o->at, 0x60, float) = k == 121 ? 0.25f : 1.5f; }
    static const long keys[] = { 0, 1, 4 }; static const float eight[] = { 2, 9, 9 }, nine[] = { 5, 7, 9 }; if (k == 8) NewMap((D)o->at + 0x48, 3, keys, eight); if (k == 9) NewMap((D)o->at + 0x48, 2, keys + 1, nine);
    if (k == 200) { static const long parts[] = { 2, 3, 4 }; static const long items[] = { 30, 31, 32 }; NewMap((D)o->at + 0x28, 3, parts, (const float*)items); } }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetAppearanceModifierList")) { Append(a[0], 21); Append(a[0], 22); } }
extern "C" D __fastcall Subject(D self, D edx, A2 a);
#pragma comment(linker, "/alternatename:@Subject@16=?CalculateArmorValues@CTCInventoryClothing@@ABEXAAUArgPasser@1@J@Z")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@QAEIABW4EClothingSuitPart@@@Z=@SetErase@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetDefGlobalIndexFromName@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@GetNumberOfItemsOfTypeInInventory@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@BitTest@12")
#pragma comment(linker, "/alternatename:?GetAppearanceModifierList@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$list@JV?$allocator@J@std@@@std@@W4EHeroAttachableAppearanceModifierType@@@Z=@GetAppearanceModifierList@16")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@8")
#pragma comment(linker, "/alternatename:?IsValidStockItem@CTCShop@@QBE_NJ@Z=@IsValidStockItem@12")
#pragma comment(linker, "/alternatename:?GetCurrentBuyPrice@CTCShop@@QBEJJJ@Z=@GetCurrentBuyPrice@16")
#pragma comment(linker, "/alternatename:?GetTypeBalancedAttractiveness@CAppearanceModifierDef@@QBEMABV?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@@Z=@GetTypeBalancedAttractiveness@12")
#pragma comment(linker, "/alternatename:?GetTypeBalancedScariness@CAppearanceModifierDef@@QBEMABV?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@@Z=@GetTypeBalancedScariness@12")
#pragma comment(linker, "/alternatename:?GetTypeBalancedGoodstrength@CAppearanceModifierDef@@QBEMABV?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@@Z=@GetTypeBalancedGoodstrength@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex_2@16")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@std@@_N@2@ABW4EClothingSuitPart@@@Z=@SetInsert@16")
struct Case { const char* answers; int set; const char* log; const char* ends; };   // the log with other holders of the definitions; and what is ended without them: the place in that log and the name
static const Case g_cases[] = {
    { "part:CHeroSuitDef=0;GetDefGlobalIndexFromName=11,12,13;GetTypeBalancedAttractiveness=0.5,0.25;GetTypeBalancedScariness=0.75,0.125;GetTypeBalancedGoodstrength=2,3", 0, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') {values+c=0} {values+10=0} "
     "{values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} {values+28=0} {values+2c=0} GetDefinitionManager() modifiers.GetAppearanceModifierList(out,2) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) "
     "def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CStockItemDef') "
     "GetPDefFromGlobalIndex(104) {values+2c=1104} def4.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(104) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def104.GetTypeBalancedAttractiveness(stats+70) def104.GetTypeBalancedScariness(stats+70) "
     "def104.GetTypeBalancedGoodstrength(stats+70) def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) "
     "def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=750} {values+10=62} {values+14=50f} "
     "{values+18=25f} {values+1c=75f} {values+20=12f} {values+24=200f} {values+28=300f} ", "478 def21|623 def22|851 def11|1082 def12|1312 def13|1926 def8|1926 def9|2054 def104|2054 def121|2054 def122|2054 def111|2054 def112|2054 def113|2054 def4|" }, // a single piece against what is worn there
    { "part:CHeroSuitDef=0;GetDefGlobalIndexFromName=11,12,13,14,15;part:CStockItemDef=0", 1, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') {values+c=0} {values+10=0} "
     "{values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} {values+28=0} {values+2c=0} GetDefinitionManager() GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) "
     "def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) def14.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(114) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(15) "
     "def15.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(115) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CStockItemDef') "
     "def4.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(104) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def104.GetTypeBalancedAttractiveness(stats+70) def104.GetTypeBalancedScariness(stats+70) def104.GetTypeBalancedGoodstrength(stats+70) {values+c=750} {values+14=150f} "
     "{values+1c=150f} {values+24=150f} ", "518 def11|748 def12|979 def13|1212 def14|1442 def15|1807 def9|1873 def104|1873 def111|1873 def112|1873 def113|1873 def114|1873 def115|1873 def4|" }, // a hero without the component
    { "part:CHeroSuitDef=0;GetDefGlobalIndexFromName=11,12,13;GetCurrentBuyPrice=77", 2, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') {values+c=0} {values+10=0} "
     "{values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} {values+28=0} {values+2c=0} GetDefinitionManager() modifiers.GetAppearanceModifierList(out,2) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) "
     "def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CStockItemDef') "
     "GetPDefFromGlobalIndex(104) shop.IsValidStockItem(4) shop.GetCurrentBuyPrice(4,1) {values+2c=77} def4.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(104) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def104.GetTypeBalancedAttractiveness(stats+70) def104.GetTypeBalancedScariness(stats+70) "
     "def104.GetTypeBalancedGoodstrength(stats+70) def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) "
     "def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=750} {values+10=62} {values+14=150f} "
     "{values+18=150f} {values+1c=150f} {values+20=150f} {values+24=150f} {values+28=150f} ", "478 def21|623 def22|851 def11|1082 def12|1312 def13|1978 def8|1978 def9|2110 def104|2110 def121|2110 def122|2110 def111|2110 def112|2110 def113|2110 def4|" }, // inside a shop that sells it
    { "part:CHeroSuitDef=0;GetDefGlobalIndexFromName=11,12,13;GetCurrentBuyPrice=77;IsValidStockItem=0", 2, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') {values+c=0} {values+10=0} "
     "{values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} {values+28=0} {values+2c=0} GetDefinitionManager() modifiers.GetAppearanceModifierList(out,2) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) "
     "def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CStockItemDef') "
     "GetPDefFromGlobalIndex(104) shop.IsValidStockItem(4) {values+2c=1104} def4.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(104) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def104.GetTypeBalancedAttractiveness(stats+70) def104.GetTypeBalancedScariness(stats+70) "
     "def104.GetTypeBalancedGoodstrength(stats+70) def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) "
     "def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=750} {values+10=62} {values+14=150f} "
     "{values+18=150f} {values+1c=150f} {values+20=150f} {values+24=150f} {values+28=150f} ", "478 def21|623 def22|851 def11|1082 def12|1312 def13|1951 def8|1951 def9|2083 def104|2083 def121|2083 def122|2083 def111|2083 def112|2083 def113|2083 def4|" }, // a shop that does not sell it
    { "part:CHeroSuitDef=0;GetDefGlobalIndexFromName=11,12,13;GetCurrentBuyPrice=77", 6, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') {values+c=0} {values+10=0} "
     "{values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} {values+28=0} {values+2c=0} GetDefinitionManager() modifiers.GetAppearanceModifierList(out,2) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) "
     "def11.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(111) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(112) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CStockItemDef') "
     "GetPDefFromGlobalIndex(104) {values+2c=1104} def4.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(104) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def104.GetTypeBalancedAttractiveness(stats+70) def104.GetTypeBalancedScariness(stats+70) "
     "def104.GetTypeBalancedGoodstrength(stats+70) def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) "
     "def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=750} {values+10=62} {values+14=150f} "
     "{values+18=150f} {values+1c=150f} {values+20=150f} {values+24=150f} {values+28=150f} ", "478 def21|623 def22|851 def11|1082 def12|1312 def13|1926 def8|1926 def9|2058 def104|2058 def121|2058 def122|2058 def111|2058 def112|2058 def113|2058 def4|" }, // the shop is no more
    { "part:CHeroSuitDef=200;GetDefGlobalIndexFromName=50,51,52,53,54,55,56;GetNumberOfItemsOfTypeInInventory=1,0,2", 0, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') GetPDefFromGlobalIndex(200) "
     "{values+0=11111101} erase(2) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=1} GetNumberOfItemsOfTypeInInventory(30) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+4=1} erase(3) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=2} GetNumberOfItemsOfTypeInInventory(31) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(31) def31.Part('CInventoryItemDef') "
     "GetPDefFromGlobalIndex(131) erase(4) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=3} GetNumberOfItemsOfTypeInInventory(32) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+4=2} GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+c=0} {values+10=0} {values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} "
     "{values+28=0} {values+2c=0} GetDefinitionManager() modifiers.GetAppearanceModifierList(out,2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) "
     "def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(22) "
     "def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) def56.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(156) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) "
     "def56.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(156) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) def56.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(156) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) {values+2c=1130} def30.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) def121.GetTypeBalancedAttractiveness(stats+70) "
     "def121.GetTypeBalancedScariness(stats+70) def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "{values+c=375} {values+10=62} {values+14=150f} {values+18=150f} {values+1c=150f} {values+20=150f} {values+24=150f} {values+28=150f} GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(41) def41.Part('CStockItemDef') GetPDefFromGlobalIndex(141) {values+2c=2271} def41.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(141) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def141.GetTypeBalancedAttractiveness(stats+70) "
     "def141.GetTypeBalancedScariness(stats+70) def141.GetTypeBalancedGoodstrength(stats+70) def156.GetTypeBalancedAttractiveness(stats+70) "
     "def156.GetTypeBalancedScariness(stats+70) def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) "
     "def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=1125} {values+10=812} {values+14=300f} "
     "{values+18=300f} {values+1c=300f} {values+20=300f} {values+24=300f} {values+28=300f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) "
     "def32.Part('CStockItemDef') GetPDefFromGlobalIndex(132) {values+2c=3403} def32.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(132) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def132.GetTypeBalancedAttractiveness(stats+70) def132.GetTypeBalancedScariness(stats+70) "
     "def132.GetTypeBalancedGoodstrength(stats+70) def122.GetTypeBalancedAttractiveness(stats+70) def122.GetTypeBalancedScariness(stats+70) "
     "def122.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=1875} {values+10=1562} {values+14=450f} "
     "{values+18=450f} {values+1c=450f} {values+20=450f} {values+24=450f} {values+28=450f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) "
     "def56.Part('CStockItemDef') GetPDefFromGlobalIndex(156) {values+2c=4559} def56.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(156) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) "
     "def156.GetTypeBalancedGoodstrength(stats+70) def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) "
     "def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def156.GetTypeBalancedAttractiveness(stats+70) "
     "def156.GetTypeBalancedScariness(stats+70) def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=2625} {values+10=2312} {values+14=600f} {values+18=600f} {values+1c=600f} {values+20=600f} {values+24=600f} "
     "{values+28=600f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) def56.Part('CStockItemDef') GetPDefFromGlobalIndex(156) {values+2c=5715} "
     "def56.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(156) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) def156.GetTypeBalancedGoodstrength(stats+70) "
     "def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def156.GetTypeBalancedAttractiveness(stats+70) def156.GetTypeBalancedScariness(stats+70) "
     "def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def156.GetTypeBalancedAttractiveness(stats+70) "
     "def156.GetTypeBalancedScariness(stats+70) def156.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "{values+c=3375} {values+10=3062} {values+14=750f} {values+18=750f} {values+1c=750f} {values+20=750f} {values+24=750f} {values+28=750f} ", "2137 def131|2137 def31|3854 def21|3999 def22|4227 def56|4458 def56|4688 def56|5305 def8|5437 def130|5437 def30|6462 def9|6596 def141|6596 def41|7213 def9|7348 "
     "def132|7348 def32|8373 def9|8508 def56|9533 def9|9668 def56|9668 def121|9668 def122|9668 def156|9668 def200|9668 def4|" }, // a suit of three, one of them not owned
    { "part:CHeroSuitDef=200;GetDefGlobalIndexFromName=50,30,30,30;GetNumberOfItemsOfTypeInInventory=0,0,1", 0, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') GetPDefFromGlobalIndex(200) "
     "{values+0=11111101} erase(2) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetNumberOfItemsOfTypeInInventory(30) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CInventoryItemDef') GetPDefFromGlobalIndex(130) erase(3) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+8=1} GetNumberOfItemsOfTypeInInventory(31) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(31) def31.Part('CInventoryItemDef') GetPDefFromGlobalIndex(131) erase(4) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+8=2} GetNumberOfItemsOfTypeInInventory(32) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+4=1} GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+c=0} {values+10=0} {values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} {values+28=0} {values+2c=0} GetDefinitionManager() "
     "modifiers.GetAppearanceModifierList(out,2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) "
     "def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(41) def41.Part('CStockItemDef') GetPDefFromGlobalIndex(141) {values+2c=1141} def41.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(141) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def141.GetTypeBalancedAttractiveness(stats+70) "
     "def141.GetTypeBalancedScariness(stats+70) def141.GetTypeBalancedGoodstrength(stats+70) {values+c=750} {values+14=150f} {values+1c=150f} {values+24=150f} "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) def32.Part('CStockItemDef') GetPDefFromGlobalIndex(132) {values+2c=2273} "
     "def32.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(132) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def132.GetTypeBalancedAttractiveness(stats+70) def132.GetTypeBalancedScariness(stats+70) def132.GetTypeBalancedGoodstrength(stats+70) "
     "def122.GetTypeBalancedAttractiveness(stats+70) def122.GetTypeBalancedScariness(stats+70) def122.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=1500} {values+10=750} {values+14=300f} {values+18=150f} {values+1c=300f} {values+20=150f} {values+24=300f} "
     "{values+28=150f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) {values+2c=3403} "
     "def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) "
     "def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) "
     "def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=1875} {values+10=1125} {values+14=450f} {values+18=300f} {values+1c=450f} {values+20=300f} {values+24=450f} "
     "{values+28=300f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) {values+2c=4533} "
     "def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) "
     "def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) "
     "def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=2250} {values+10=1500} {values+14=600f} {values+18=450f} {values+1c=600f} {values+20=450f} {values+24=600f} "
     "{values+28=450f} ", "549 def130|549 def30|1301 def131|1301 def31|3018 def21|3163 def22|3391 def30|3622 def30|3852 def30|4265 def9|4331 def141|4331 def41|4948 def9|5082 def132|5082 def32|6311 "
     "def8|6446 def30|7675 def8|7810 def30|7810 def121|7810 def122|7810 def130|7810 def200|7810 def4|" }, // a suit with a bare part
    { "part:CHeroSuitDef=200;GetDefGlobalIndexFromName=4,30;GetNumberOfItemsOfTypeInInventory=1", 0, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') GetPDefFromGlobalIndex(200) "
     "{values+0=11111101} erase(2) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') {values+8=1} GetNumberOfItemsOfTypeInInventory(30) "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') erase(3) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+8=2} GetNumberOfItemsOfTypeInInventory(31) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+4=1} erase(4) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+8=3} GetNumberOfItemsOfTypeInInventory(32) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+4=2} GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+c=0} {values+10=0} {values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} {values+28=0} {values+2c=0} GetDefinitionManager() "
     "modifiers.GetAppearanceModifierList(out,2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) "
     "def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) {values+2c=1130} def30.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) def121.GetTypeBalancedAttractiveness(stats+70) "
     "def121.GetTypeBalancedScariness(stats+70) def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) "
     "def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "{values+c=375} {values+10=375} {values+14=150f} {values+18=150f} {values+1c=150f} {values+20=150f} {values+24=150f} {values+28=150f} GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(31) def31.Part('CStockItemDef') GetPDefFromGlobalIndex(131) {values+2c=2261} def31.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(131) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def131.GetTypeBalancedAttractiveness(stats+70) "
     "def131.GetTypeBalancedScariness(stats+70) def131.GetTypeBalancedGoodstrength(stats+70) {values+c=1125} {values+14=300f} {values+1c=300f} {values+24=300f} "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) def32.Part('CStockItemDef') GetPDefFromGlobalIndex(132) {values+2c=3393} "
     "def32.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(132) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def132.GetTypeBalancedAttractiveness(stats+70) def132.GetTypeBalancedScariness(stats+70) def132.GetTypeBalancedGoodstrength(stats+70) "
     "def122.GetTypeBalancedAttractiveness(stats+70) def122.GetTypeBalancedScariness(stats+70) def122.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=1875} {values+10=1125} {values+14=450f} {values+18=300f} {values+1c=450f} {values+20=300f} {values+24=450f} "
     "{values+28=300f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) {values+2c=4523} "
     "def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) "
     "def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) "
     "def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=2250} {values+10=1500} {values+14=600f} {values+18=450f} {values+1c=600f} {values+20=450f} {values+24=600f} "
     "{values+28=450f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) {values+2c=5653} "
     "def30.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) "
     "def121.GetTypeBalancedAttractiveness(stats+70) def121.GetTypeBalancedScariness(stats+70) def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) "
     "def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "def130.GetTypeBalancedAttractiveness(stats+70) def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(8) {values+c=2625} {values+10=1875} {values+14=750f} {values+18=600f} {values+1c=750f} {values+20=600f} {values+24=750f} "
     "{values+28=600f} ", "3432 def21|3577 def22|3805 def30|4036 def30|4266 def30|5495 def8|5628 def30|6041 def9|6108 def131|6108 def31|6725 def9|6860 def132|6860 def32|8089 def8|8224 def30|9453 "
     "def8|9588 def30|9588 def121|9588 def122|9588 def130|9588 def200|9588 def4|" }, // the bare suit
    { "part:CHeroSuitDef=200;part:CAppearanceModifierDef=0;GetDefGlobalIndexFromName=50,51,52,53,54,55,56;GetNumberOfItemsOfTypeInInventory=1", 0, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') GetPDefFromGlobalIndex(200) "
     "{values+0=11111101} erase(2) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=1} GetNumberOfItemsOfTypeInInventory(30) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+4=1} erase(3) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=2} GetNumberOfItemsOfTypeInInventory(31) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+4=2} erase(4) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=3} GetNumberOfItemsOfTypeInInventory(32) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+4=3} GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+c=0} {values+10=0} {values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} "
     "{values+28=0} {values+2c=0} GetDefinitionManager() modifiers.GetAppearanceModifierList(out,2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) "
     "def21.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAppearanceModifierDef') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) "
     "def56.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(56) def56.Part('CAppearanceModifierDef') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) "
     "def56.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(56) def56.Part('CAppearanceModifierDef') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) "
     "def56.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) "
     "{values+2c=1130} def30.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(31) def31.Part('CStockItemDef') "
     "GetPDefFromGlobalIndex(131) {values+2c=2261} def31.Part('CAppearanceModifierDef') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) "
     "def32.Part('CStockItemDef') GetPDefFromGlobalIndex(132) {values+2c=3393} def32.Part('CAppearanceModifierDef') GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(56) def56.Part('CStockItemDef') GetPDefFromGlobalIndex(156) {values+2c=4549} def56.Part('CAppearanceModifierDef') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(56) def56.Part('CStockItemDef') GetPDefFromGlobalIndex(156) {values+2c=5705} "
     "def56.Part('CAppearanceModifierDef') ", "4260 def21|4368 def22|4568 def56|4770 def56|4973 def56|5178 def56|5380 def56|5561 def130|5561 def30|5742 def131|5742 def31|5923 def132|5923 def32|6104 def156|6104 "
     "def56|6285 def156|6285 def56|6285 def200|6285 def4|" }, // a suit whose pieces have no looks and no armour
    { "part:CHeroSuitDef=200;GetDefGlobalIndexFromName=50,30,50,30,51;GetNumberOfItemsOfTypeInInventory=1", 0, "{values+0=11111100} {values+4=0} {values+8=0} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(4) def4.Part('CHeroSuitDef') GetPDefFromGlobalIndex(200) "
     "{values+0=11111101} erase(2) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetNumberOfItemsOfTypeInInventory(30) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') erase(3) "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=1} GetNumberOfItemsOfTypeInInventory(31) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+4=1} erase(4) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+8=2} GetNumberOfItemsOfTypeInInventory(32) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('HERO_SUIT_NAKED') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_SHIRT') "
     "GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_TROUSERS') GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "{values+4=2} GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') {values+c=0} {values+10=0} {values+14=0} {values+18=0} {values+1c=0} {values+20=0} {values+24=0} "
     "{values+28=0} {values+2c=0} GetDefinitionManager() modifiers.GetAppearanceModifierList(out,2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) "
     "def21.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(121) erase(2) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(22) "
     "def22.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(122) erase(4) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_HAT') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(51) def51.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(151) GetDefinitionManager() "
     "GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_GLOVES') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(51) "
     "def51.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(151) GetDefinitionManager() GetDefinitionManager.GetDefGlobalIndexFromName('OBJECT_HERO_NO_BOOTS') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(51) def51.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(151) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(30) def30.Part('CStockItemDef') GetPDefFromGlobalIndex(130) {values+2c=1130} def30.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(130) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) def130.GetTypeBalancedAttractiveness(stats+70) "
     "def130.GetTypeBalancedScariness(stats+70) def130.GetTypeBalancedGoodstrength(stats+70) def121.GetTypeBalancedAttractiveness(stats+70) "
     "def121.GetTypeBalancedScariness(stats+70) def121.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(8) "
     "{values+c=375} {values+10=62} {values+14=150f} {values+18=150f} {values+1c=150f} {values+20=150f} {values+24=150f} {values+28=150f} GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(31) def31.Part('CStockItemDef') GetPDefFromGlobalIndex(131) {values+2c=2261} def31.Part('CAppearanceModifierDef') "
     "GetPDefFromGlobalIndex(131) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def131.GetTypeBalancedAttractiveness(stats+70) "
     "def131.GetTypeBalancedScariness(stats+70) def131.GetTypeBalancedGoodstrength(stats+70) def151.GetTypeBalancedAttractiveness(stats+70) "
     "def151.GetTypeBalancedScariness(stats+70) def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) "
     "def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=1125} {values+10=812} {values+14=300f} "
     "{values+18=300f} {values+1c=300f} {values+20=300f} {values+24=300f} {values+28=300f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) "
     "def32.Part('CStockItemDef') GetPDefFromGlobalIndex(132) {values+2c=3393} def32.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(132) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def132.GetTypeBalancedAttractiveness(stats+70) def132.GetTypeBalancedScariness(stats+70) "
     "def132.GetTypeBalancedGoodstrength(stats+70) def122.GetTypeBalancedAttractiveness(stats+70) def122.GetTypeBalancedScariness(stats+70) "
     "def122.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=1875} {values+10=1562} {values+14=450f} "
     "{values+18=450f} {values+1c=450f} {values+20=450f} {values+24=450f} {values+28=450f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(51) "
     "def51.Part('CStockItemDef') GetPDefFromGlobalIndex(151) {values+2c=4544} def51.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(151) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) "
     "def151.GetTypeBalancedGoodstrength(stats+70) def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) "
     "def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def151.GetTypeBalancedAttractiveness(stats+70) "
     "def151.GetTypeBalancedScariness(stats+70) def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) {values+c=2625} {values+10=2312} {values+14=600f} {values+18=600f} {values+1c=600f} {values+20=600f} {values+24=600f} "
     "{values+28=600f} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(51) def51.Part('CStockItemDef') GetPDefFromGlobalIndex(151) {values+2c=5695} "
     "def51.Part('CAppearanceModifierDef') GetPDefFromGlobalIndex(151) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) def151.GetTypeBalancedGoodstrength(stats+70) "
     "def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(9) def151.GetTypeBalancedAttractiveness(stats+70) def151.GetTypeBalancedScariness(stats+70) "
     "def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) def151.GetTypeBalancedAttractiveness(stats+70) "
     "def151.GetTypeBalancedScariness(stats+70) def151.GetTypeBalancedGoodstrength(stats+70) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(9) "
     "{values+c=3375} {values+10=3062} {values+14=750f} {values+18=750f} {values+1c=750f} {values+20=750f} {values+24=750f} {values+28=750f} ", "3511 def21|3656 def22|3884 def51|4115 def51|4345 def51|4962 def8|5094 def130|5094 def30|6119 def9|6253 def131|6253 def31|6870 def9|7005 def132|7005 def32|8030 def9|8165 "
     "def51|9190 def9|9325 def51|9325 def121|9325 def122|9325 def151|9325 def200|9325 def4|" }, // a suit of three owned pieces, the first one a bare part
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Object* thing = Make("thing", 0x100); FIELD(self, 4, D) = (D)thing->at; if (!(set & 1)) Component(thing, 0x5e, (D)Make("modifiers", 0x80)->at);
    Object* values = Make("values", 0x30); memset(values->at, 0x11, 0x30); if (set & 2) { Object* inside = Make("inside", 0x100); Object* tracker = Make("tracker", 0x40); for (int k = 0; k < 0x40; k += 4) FIELD(tracker->at, k, D) = (D)inside->at; Component(thing, 117, (D)tracker->at); Component(inside, 83, (D)Make("shop", 0x40)->at); if (set & 4) FIELD(inside->at, 0x91, char) = 1; }
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; { A2 a = { { (D)values->at, 4 } }; Subject(Fresh(self), 0, a); } g_inside = false; Look(); 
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

    if (g_fails) { printf("005b4eba FAIL\n"); return 1; }
    printf("005b4eba_TEST PASS\n");
    return 0;
}
