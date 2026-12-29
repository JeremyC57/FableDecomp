// Behaviour test of 0x0066A1E0, which includes the source of the row (it works with an unnamed namespace, whose symbols change with the path): the height is looked for below every physical thing under the area, once in a search, that is not the source, collides as it does and overlaps the circle; true when one of them gave a height
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "0066a1e0"
#include "0066a1e0.cpp"
#define OWN_NAMES
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
typedef unsigned long D;
#define FIELD(base, offset, type) (*(type*)((char*)(base) + (offset)))
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("%s line %d: %s after %s\n", ROW, __LINE__, #c, g_log + (g_len > 300 ? g_len - 300 : 0)); } } while (0)

// The log: one word per call that leaves the function, with its arguments; what was written into a watched object since the last call stands before it.
static char g_log[60000]; static int g_len;
static void Put(const char* form, ...) { char b[600]; va_list a; va_start(a, form); int n = _vsnprintf(b, sizeof b - 1, form, a); va_end(a); b[sizeof b - 1] = 0; if (n < 0) n = (int)strlen(b); for (char* c = b; *c; ++c) if (*c == '\n') *c = '/'; else if (*c == '\r') *c = '^'; if (g_len + n < (int)sizeof g_log) { memcpy(g_log + g_len, b, n + 1); g_len += n; } }

// Watched objects. A counted one has its reference count at +4: that is not logged, it has to be the old one at the end. In the first run others hold five references
// beside those that the function gets; in the second nobody does, so the count starts at 1 and the last release has to end the object (g_ends: name and place in the log).
// In the third the count is one short: there the release of a copy has to end the object although one other place holds it.
static long g_others; static char g_ends[3000];
struct Object { char name[72]; char* at; int size; char* old; bool counted; };
static Object g_objects[400]; static int g_count; static char g_space[900000]; static int g_used;
static Object* Find(D p) { for (int i = g_count; i--; ) if (p >= (D)g_objects[i].at && p < (D)g_objects[i].at + g_objects[i].size) return &g_objects[i]; return 0; }
static Object* Named(const char* name) { for (int i = 0; i < g_count; ++i) if (!strcmp(g_objects[i].name, name)) return &g_objects[i]; return 0; }
static Object* Make(const char* name, int size, void** table = 0, bool counted = false)
{
    Object* o = &g_objects[g_count++]; CHECK(g_count < 400 && g_used + 2 * size < (int)sizeof g_space); strncpy(o->name, name, 71); o->name[71] = 0; o->size = size; o->at = g_space + g_used; o->old = o->at + size; g_used += 2 * size;
    memset(o->at, 0, 2 * size); if (table) *(void***)o->at = table; o->counted = counted; if (counted) *(long*)(o->at + 4) = g_others; return o;
}
static void Known(Object* o) { memcpy(o->old, o->at, o->size); }

// Memory: never given out twice, so nothing freed is read; everything has to be given back once.
static char g_heap[400000]; static unsigned g_top; struct Piece { char* at; unsigned size; bool live; }; static Piece g_pieces[3000]; static int g_piece; static bool g_inside;
static void* Take(unsigned size) { CHECK(!(size & 3)); Piece& p = g_pieces[g_piece++]; p.at = g_heap + g_top; p.size = size; p.live = true; g_top += (size + 15) & ~15u; CHECK(g_top < sizeof g_heap && g_piece < 3000); memset(p.at, 0x5a, size); return p.at; }
static Piece* Part(D a) { for (int i = g_piece; i--; ) if (a >= (D)g_pieces[i].at && a < (D)g_pieces[i].at + g_pieces[i].size) return &g_pieces[i]; return 0; }
static void Give(void* a) { if (!a) return; Piece* p = Part((D)a); if (!p || p->at != a || !p->live) { CHECK(!"gives back what is not there"); return; } p->live = false; }
extern "C" void* __cdecl malloc(unsigned size) { static char own[100000]; static unsigned at; if (g_inside) return Take(size); void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void* p) { if (g_inside) Give(p); }
static int g_new, g_lack;   // the call of new with this number finds no memory
void* __cdecl operator new(unsigned size) { if (g_inside && ++g_new == g_lack) return 0; return Take(size); }
void __cdecl operator delete(void* p) { Give(p); }

// Texts: a string object holds the address of a plain text of the test; made and ended once.
static const void* g_live[600]; static int g_lives;
static const char* Keep(const char* a) { static char pool[200000]; static int at; for (int i = 0; i < at; i += (int)strlen(pool + i) + 1) if (!strcmp(pool + i, a)) return pool + i; char* p = pool + at; strcpy(p, a); at += (int)strlen(p) + 1; CHECK(at < 199000); return p; }
static D Word(const char* text) { return (D)Keep(text); }
static int Lives(const void* p) { for (int i = 0; i < g_lives; ++i) if (g_live[i] == p) return i; return -1; }
static void NewText(D s, const char* text) { CHECK(Lives((void*)s) < 0); *(D*)s = Word(text); g_live[g_lives++] = (void*)s; }
static void EndText(D s) { int i = Lives((void*)s); if (i < 0) { CHECK(!"ends a text that is not there"); return; } g_live[i] = g_live[--g_lives]; }
static const char* Text(D s) { const char* t = *(const char**)s; return t ? t : ""; }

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
static void Value(D v, int depth); static void Real(float f);
static void Inside(char* at, int size, int depth) { Put("<"); for (int i = 0; i + 4 <= size; i += 4) { D v = *(D*)(at + i); if (i) Put(" "); if ((v == 0x5a5a5a5a || v == 0xa5a5a5a5)) Put("?"); else if (depth <= 0) Put("."); else Value(v, depth - 1); } Put(">"); }
static void* g_bare[2];   // the table that the constructor of a base class writes: the function has to write its own after it
static void Value(D v, int depth)
{
    if (v == (D)g_bare) { Put("bare"); return; } if (v == 0x5a5a5a5a || v == 0xa5a5a5a5) { Put("?"); return; }
    Object* o = Find(v); if (o) { Put(v == (D)o->at ? "%s" : "%s+%lx", o->name, v - (D)o->at); return; }
    Piece* p = Part(v); if (p) { if (v != (D)p->at) Put("+%lx of ", v - (D)p->at); if (!p->live) Put("gone"); else if (depth > 0) Inside(p->at, (int)p->size, depth); else Put("mem"); return; }
    if (v < 0x10000 || v > 0xffff0000) { Put("%ld", (long)v); return; }
    if (v >= 0x400000 && v < 0x2000000) { Put("static"); return; }
    if ((v & 0x7f800000) >= 0x30000000 && (v & 0x7f800000) <= 0x50000000) { Real(*(float*)&v); Put("f"); return; }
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
// A number that nobody has written is garbage of the stack: far too large or far too small.
static void Real(float f) { float g = f < 0 ? -f : f; if (f != 0 && !(g > 1e-20f && g < 1e15f) || *(D*)&f == 0xa5a5a5a5) Put("?"); else { char b[30]; sprintf(b, "%g", f); if ((float)atof(b) != f) sprintf(b, "%.9g", f); Put("%s", b); } }
static void Reals(const float* v, int n) { for (int i = 0; i < n; ++i) { if (i) Put(" "); Real(v[i]); } }
static bool Stack(D p) { char here; return p > (D)&here - 0x100 && p < (D)&here + 0x8000; }

struct Sig { const char* name; bool member; const char* args; char back; const char* cls; };
static void* t_Def[24];
static void* t_CTCPhysicsBase[100];
static void** Table(const char* cls, const char* name) { (void)cls; (void)name;    return 0; }
#define DEFTABLE t_Def
static void Special(const Sig& s, D self, D hidden, D* a);
static void Whose(const char* name, D self, bool known); static float g_shift; static bool Quiet(const char* name);                              // whose call it is, when the object is none of the test
static void Fill(Object* o, const char* name, const char* words, D* a);   // the row's own contents of a new object
static void Side(const char* name, D self, D* a);                         // what a call writes back
static float g_float;
static D Do(const Sig& s, D self, D second, D* stack)
{
    int g_len0 = g_len; D regs[2]; regs[0] = self; regs[1] = second; int used = 0, wide = 0; D hidden = 0, a[14]; Look(); g_len0 = g_len; bool big = strchr("SW23LXDOZ", s.back) != 0;
    if (s.member) { if (big) hidden = *stack++; Object* o = Find(self); if ((self == 0x5a5a5a5a || self == 0xa5a5a5a5)) Put("unset."); if (o && strcmp(o->name, "this")) Put(self == (D)o->at ? "%s." : "%s+%lx.", o->name, self - (D)o->at); else if (o && self != (D)o->at) Put("this+%lx.", self - (D)o->at);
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
        case 'd': { D* v = (D*)a[i]; Put("%ld", (long)v[0]); D* h = (D*)v[1]; for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; Give(k); } Give(h); break; }   // a deletion and its list of parents, by value: the called function ends it
        case 'R': Put("%s", Text(a[i] + 0x18)); break;
        case 'u': { char t[80]; int k = 0; for (const unsigned short* w = (const unsigned short*)a[i]; *w && k < 79; ++w) t[k++] = *w == '\n' ? '/' : (char)*w; t[k] = 0; Put("L'%s'", t); break; }
        case 't': Put("'%s'", Text(a[i])); if (!words[0]) strncpy(words, Text(a[i]), 70); EndText(a[i]); break;
        case 'f': Real(*(float*)&a[i]); break;
        case 'b': Put("%d", (int)(a[i] & 0xff)); break;
        case 'h': Put("#%08lx", a[i]); break;
        case '2': case 'v': { Reals((float*)a[i], 2); break; }
        case '3': case 'w': { Reals((float*)a[i], 3); break; }
        case '4': case 'q': { Reals((float*)a[i], 4); break; }
        case 'g': case 'G': { D* v = (D*)a[i]; Value(v[0], 7); if (v[1]) Put("*%ld", *(long*)v[1]); break; }
        case 'r': Put("%ld", *(long*)a[i]); break;
        case 'P': { long* v = (long*)a[i]; Put("(%ld,%ld)", v[0], v[1]); break; }
        case 'V': { D* v = (D*)a[i]; Put("["); for (D* e = (D*)v[0]; e < (D*)v[1]; ++e) { if (e != (D*)v[0]) Put(" "); Value(*e, 1); } Put("]"); break; }
        case 'L': { D* h = *(D**)a[i]; Put("["); for (D* e = (D*)h[0]; e != h; e = (D*)e[0]) { if (e != (D*)h[0]) Put(" "); Value(e[2], 1); } Put("]"); break; }
        case 'I': Value(((D*)a[i])[1], 0); break;
        case 'B': { long* v = (long*)a[i]; Put("%ld %ld %ld %ld", v[0], v[1], v[2], v[3]); break; }
        case 'e': Value(a[i], 0); if (a[i]) --*(long*)(a[i] + 4); break;   // a pointer to a definition by value: the called function lets it go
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
    case 'D': { if (!s.args[0]) { Special(s, self, hidden, a); break; } char b[72]; long k = (long)a[s.args[0] == 's' ? 1 : 0]; if (Answer("nodef", -1) == k || !k || !Answer(s.name, 1)) { *(D*)r = 0; break; } sprintf(b, "def%ld", k); Object* o = Named(b); if (!o) { int first = g_count; o = Make(b, 0x240, DEFTABLE, true); Fill(o, b, words, a); while (first < g_count) Known(&g_objects[first++]); } ++*(long*)(o->at + 4); *(D*)r = (D)o->at; break; }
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
            _snprintf(b, 71, full[0] ? "%s(%s)" : "%s", s.name, full); } b[70] = 0; Object* o = Named(b);
        if (o && !strncmp(s.name, "Create", 6)) { int k = 2; char c[72]; do _snprintf(c, 71, "%.60s#%d", b, k++); while (Named(c)); strcpy(b, c); o = 0; }
        if (!o) { int first = g_count; o = Make(b, 0x400, Table(s.cls, b)); Fill(o, s.name, words, a); while (first < g_count) Known(&g_objects[first++]); }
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
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; };

// What the test kept in memory is given back.
static void Rest() { int n = 0; for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++n; g_pieces[i].live = false; } Put("kept %d ", n); }
// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL(3, ClipAndConvertWorldMapAreaToLocalArea, SIG("ClipAndConvertWorldMapAreaToLocalArea", true, "pB", 'O', ""))
CALL(2, GetAllThingMapsInArea, SIG("GetAllThingMapsInArea", true, "BV", 'v', ""))
CALL(1, GetMapwhoPosition, SIG("GetMapwhoPosition", true, "", '3', ""))
CALL0(CanCollideWithThings, SIG("CanCollideWithThings", true, "", 'b', ""))
CALL0(CanCollideWithThingsOneWay, SIG("CanCollideWithThingsOneWay", true, "", 'b', ""))
extern "C" D g_SearchID[16]; D g_SearchID[16]; extern "C" D g_NoLookups[16]; D g_NoLookups[16]; extern "C" D g_NoThingsScanned[16]; D g_NoThingsScanned[16]; extern "C" D g_MaxLayers[16]; D g_MaxLayers[16];
static Object* g_maps[2]; static Object* g_who[12]; static int g_whos;
extern "C" D g_LayerInfo[8]; D g_LayerInfo[8] = { 2, 1, 0, 0, 4, 2, 0, 0 };           // two layers: cells of 2 and of 4 units
static void NewMapOf(int i, const char* name) { Object* m = g_maps[i] = Make(name, 0x34); char b[40]; sprintf(b, "levels of %s", name); Object* v = Make(b, 0x50); FIELD(v->at, 0x2c, long) = 0; FIELD(m->at, 4, D) = (D)v->at; FIELD(m->at, 8, D) = FIELD(m->at, 12, D) = (D)v->at + 0x28; FIELD(v->at, 4, long) = 4; FIELD(v->at, 8, long) = 4; FIELD(v->at, 0x18, long) = 2; FIELD(v->at, 0x1c, long) = 2;
    sprintf(b, "rows of %s", name); Object* c = Make(b, 24); FIELD(m->at, 0x14, D) = (D)c->at; FIELD(m->at, 0x18, D) = FIELD(m->at, 0x1c, D) = (D)c->at + 24; for (int k = 0; k < 2; ++k) { sprintf(b, "cells %d of %s", k, name); Object* g = Make(b, k ? 16 : 64); FIELD(c->at, 12 * k, D) = (D)g->at; FIELD(c->at, 12 * k + 4, D) = (D)g->at + g->size; } }
// A thing with its place holder; the same holder can stand in more than one cell.
static Object* Placed(const char* name, unsigned flags, unsigned long searched) { Object* t = Make(name, 0x240); char b[40]; sprintf(b, "place of %s", name); Object* w = Make(b, 0x54); FIELD(w->at, 4, D) = (D)t->at; FIELD(w->at, 0x4c, D) = searched; FIELD(t->at, 0x6c, D) = flags; g_who[g_whos++ % 12] = w; return t; }
static void Put1(int map, int layer, int x, int y, const char* name) { char b[40]; sprintf(b, "place of %s", name); Object* w = Named(b); D cells = FIELD(FIELD(g_maps[map]->at, 0x14, D), 12 * layer, D) + 4 * (y * (layer ? 2 : 4) + x); static int n; sprintf(b, "node%d", n++); Object* o = Make(b, 16); FIELD(o->at, 0, D) = (D)w->at; FIELD(o->at, 4, D) = *(D*)cells; *(D*)cells = (D)o->at; }
static void Scene() { g_whos = 0; NewMapOf(0, "map one"); NewMapOf(1, "map two"); g_SearchID[0] = 7; g_NoLookups[0] = 3; g_NoThingsScanned[0] = 9; g_MaxLayers[0] = 2;
    Placed("near", 0xff, 0); Placed("wide", 0x43, 7); Placed("edge", 0x43, 2); Placed("beyond", 0xff, 0); Placed("plain", 0x40, 0); Placed("seen", 0xff, 8); Placed("coarse", 0xff, 0); Placed("coarse beyond", 0xff, 0); Placed("other map", 0x03, 0);
    Put1(0, 0, 0, 0, "near"); Put1(0, 0, 0, 0, "wide"); Put1(0, 0, 1, 0, "wide"); Put1(0, 0, 2, 1, "edge"); Put1(0, 0, 3, 0, "beyond"); Put1(0, 0, 0, 2, "beyond"); Put1(0, 0, 1, 1, "plain"); Put1(0, 0, 1, 1, "seen"); Put1(0, 1, 1, 0, "coarse"); Put1(0, 1, 0, 1, "coarse beyond"); Put1(0, 1, 1, 1, "coarse"); Put1(1, 0, 0, 0, "other map"); Put1(1, 0, 1, 0, "beyond"); }
static void EndScene() { Put("search %lu lookups %lu scanned %lu ", g_SearchID[0], g_NoLookups[0], g_NoThingsScanned[0]); }
static void Physics(const char* name, float place, float radius) { char b[40]; sprintf(b, "physics of %s", name); Object* p = Make(b, 0x100, t_CTCPhysicsBase); FIELD(p->at, 0x34, float) = radius; FIELD(p->at, 0x30, float) = 30; FIELD(p->at, 0x38, float) = place; FIELD(Named(name)->at, 0x60, D) = (D)p->at; }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a; if (!strcmp(s.name, "ClipAndConvertWorldMapAreaToLocalArea")) { long* r = (long*)hidden; if (a[0] == (D)g_maps[0]->at) { r[0] = 1; r[1] = 1; r[2] = 6; r[3] = (long)Answer("tall", 4); } else { r[0] = 0; r[1] = (long)Answer("flat", 0); r[2] = 2; r[3] = 2; } return; } printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a;  }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; g_shift = known && !strncmp(Find(self)->name, "physics of", 10) ? FIELD(Find(self)->at, 0x38, float) : 0; }
static bool Quiet(const char* name) { return strstr("", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetAllThingMapsInArea")) { D* v = (D*)a[1]; CHECK(v[0] == v[1]); D* p = (D*)Take(16); p[0] = (D)g_maps[0]->at; p[1] = (D)g_maps[1]->at; v[0] = (D)p; v[1] = (D)(p + (long)Answer("maps", 2)); v[2] = (D)(p + 4); } }
 
 
 
 
 
extern "C" D __fastcall Subject(D self, D edx, A3 a) { return ((const CThingSearchTools*)self)->ForEachInRoughArea<CThingPhysical>(*(const C2DBoxI*)a.v[0], *(const CFilter_Bind3<CThingFilter_SolidToThing, CThingFilter_PhysicsFlagsSolidToThing, CThingFilter_OverlappingCircle>*)a.v[1], *(const CThingFindHeightZBelowAt*)a.v[2]); }
namespace { bool CThingFindHeightZBelowAt::operator()(const CThing& thing) const { Look(); Put("height below("); Value((D)&thing, 0); Put(") "); CHECK(Height == 77); return Answer("height", 1) != 0; } }
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@ClipAndConvertWorldMapAreaToLocalArea@20")
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@GetAllThingMapsInArea@16")
#pragma comment(linker, "/alternatename:?GetMapwhoPosition@CTCPhysicsBase@@QBE?AVC3DVector@@XZ=@GetMapwhoPosition@12")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_g_MaxLayers")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_g_SearchID")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_g_NoThingsScanned")
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_g_NoLookups")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_g_LayerInfo")
#pragma comment(linker, "/alternatename:??RCThingFindHeightZBelowAt@?A0x6b5c18c8@@QBE_NABVCThing@@@Z=_Unused")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "GetMapwhoPosition=10", 0, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height below(near) {place of edge+4c=8} {place of plain+4c=8} "
     "{place of coarse+4c=8} physics of source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics of coarse.GetMapwhoPosition() height below(coarse) "
     "ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) {place of other map+4c=8} physics of source.CanCollideWithThings() physics of other "
     "map.CanCollideWithThings() physics of other map.GetMapwhoPosition() height below(other map) = 1 {this+10=mem} 8 8 8 0 8 8 8 0 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // some have no physics
    { "GetMapwhoPosition=10;height=0,0,1,0", 1, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height below(near) {place of edge+4c=8} {place of plain+4c=8} "
     "physics of source.CanCollideWithThings() physics of edge.CanCollideWithThings() physics of edge.GetMapwhoPosition() height below(edge) {place of coarse+4c=8} physics of "
     "source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics of coarse.GetMapwhoPosition() height below(coarse) "
     "ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) {place of other map+4c=8} physics of source.CanCollideWithThings() physics of other "
     "map.CanCollideWithThings() physics of other map.GetMapwhoPosition() height below(other map) = 1 {this+10=mem} 8 8 8 0 8 8 8 0 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // all have; one gives a height
    { "GetMapwhoPosition=10;height=0", 1, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height below(near) {place of edge+4c=8} {place of plain+4c=8} "
     "physics of source.CanCollideWithThings() physics of edge.CanCollideWithThings() physics of edge.GetMapwhoPosition() height below(edge) {place of coarse+4c=8} physics of "
     "source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics of coarse.GetMapwhoPosition() height below(coarse) "
     "ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) {place of other map+4c=8} physics of source.CanCollideWithThings() physics of other "
     "map.CanCollideWithThings() physics of other map.GetMapwhoPosition() height below(other map) = 0 {this+10=mem} 8 8 8 0 8 8 8 0 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // none gives a height
    { "GetMapwhoPosition=10", 2, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height below(near) {place of edge+4c=8} {place of plain+4c=8} "
     "{place of coarse+4c=8} ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) {place of other map+4c=8} physics of source.CanCollideWithThings() physics of other "
     "map.CanCollideWithThings() physics of other map.GetMapwhoPosition() height below(other map) = 1 {this+10=mem} 8 8 8 0 8 8 8 0 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // one is the source itself
    { "GetMapwhoPosition=10", 4, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "near+4c=8} {place of wide+4c=8} {place of edge+4c=8} {place of plain+4c=8} {place of coarse+4c=8} ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) = 0 "
     "{this+10=mem} {place of other map+4c=8} 8 8 8 0 8 8 8 0 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // the source has no physics
    { "GetMapwhoPosition=10;CanCollideWithThings=0", 0, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of source.CanCollideWithThingsOneWay() physics of wide.CanCollideWithThings() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of source.CanCollideWithThingsOneWay() physics of near.CanCollideWithThings() {place of edge+4c=8} {place of plain+4c=8} {place of "
     "coarse+4c=8} physics of source.CanCollideWithThings() physics of source.CanCollideWithThingsOneWay() physics of coarse.CanCollideWithThings() "
     "ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) {place of other map+4c=8} physics of source.CanCollideWithThings() physics of "
     "source.CanCollideWithThingsOneWay() physics of other map.CanCollideWithThings() = 0 {this+10=mem} 8 8 8 0 8 8 8 0 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // the source collides with nothing
    { "GetMapwhoPosition=10;CanCollideWithThings=0,0,0,1;CanCollideWithThingsOneWay=1", 0, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of source.CanCollideWithThingsOneWay() physics of wide.CanCollideWithThings() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of source.CanCollideWithThingsOneWay() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height "
     "below(near) {place of edge+4c=8} {place of plain+4c=8} {place of coarse+4c=8} physics of source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics "
     "of coarse.GetMapwhoPosition() height below(coarse) ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) {place of other map+4c=8} physics of "
     "source.CanCollideWithThings() physics of other map.CanCollideWithThings() physics of other map.GetMapwhoPosition() height below(other map) = 1 {this+10=mem} 8 8 8 0 8 8 "
     "8 0 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // the source collides one way
    { "maps=0", 0, "GetAllThingMapsInArea(100 200 300 400,[]) = 0 {this+c=mem} {this+10=mem} {this+14=static} 0 7 2 0 0 8 0 0 0 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // no maps
    { "GetMapwhoPosition=10;tall=8", 1, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+8 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height below(near) {place of edge+4c=8} {place of plain+4c=8} "
     "physics of source.CanCollideWithThings() physics of edge.CanCollideWithThings() physics of edge.GetMapwhoPosition() height below(edge) {place of beyond+4c=8} physics of "
     "source.CanCollideWithThings() physics of beyond.CanCollideWithThings() physics of beyond.GetMapwhoPosition() height below(beyond) {place of coarse+4c=8} physics of "
     "source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics of coarse.GetMapwhoPosition() height below(coarse) {place of coarse beyond+4c=8} "
     "ClipAndConvertWorldMapAreaToLocalArea(map two,100 200 300 400) {place of other map+4c=8} physics of source.CanCollideWithThings() physics of other "
     "map.CanCollideWithThings() physics of other map.GetMapwhoPosition() height below(other map) = 1 {this+10=mem} 8 8 8 8 8 8 8 8 8 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // a higher area: more rows of cells in both layers
    { "GetMapwhoPosition=12.85;maps=1", 0, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+4 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height below(near) {place of edge+4c=8} {place of plain+4c=8} "
     "{place of coarse+4c=8} physics of source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics of coarse.GetMapwhoPosition() = 1 {this+10=mem} 8 8 8 0 "
     "8 8 8 0 0 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // the nearest one is just outside
    { "GetMapwhoPosition=12.6;maps=1", 0, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+4 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() height below(near) {place of edge+4c=8} {place of plain+4c=8} "
     "{place of coarse+4c=8} physics of source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics of coarse.GetMapwhoPosition() = 1 {this+10=mem} 8 8 8 0 "
     "8 8 8 0 0 search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // and just inside
    { "GetMapwhoPosition=13.1;maps=1", 0, "GetAllThingMapsInArea(100 200 300 400,[]) {this+c=mem} {this+10=+4 of mem} {this+14=static} ClipAndConvertWorldMapAreaToLocalArea(map one,100 200 300 400) {place of "
     "wide+4c=8} physics of source.CanCollideWithThings() physics of wide.CanCollideWithThings() physics of wide.GetMapwhoPosition() {place of near+4c=8} physics of "
     "source.CanCollideWithThings() physics of near.CanCollideWithThings() physics of near.GetMapwhoPosition() {place of edge+4c=8} {place of plain+4c=8} {place of "
     "coarse+4c=8} physics of source.CanCollideWithThings() physics of coarse.CanCollideWithThings() physics of coarse.GetMapwhoPosition() = 0 {this+10=mem} 8 8 8 0 8 8 8 0 0 "
     "search 8 lookups 4 scanned 0 kept 1 ", { "", "" } }, // outside by both distances together
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Scene(); static float circle[4] = { 10, 11, 12, 5 }; Object* source = Make("source", 0x240); Physics("source", 0, 1); static D solid[2], flags[2], three[3], height[3]; solid[0] = set & 2 ? (D)Named("coarse")->at : (D)source->at; flags[0] = (D)source->at; flags[1] = set & 4 ? 0 : (D)Named("physics of source")->at; three[0] = (D)solid; three[1] = (D)flags; three[2] = (D)circle; height[2] = 0; *(float*)&height[2] = 77; static long area[4] = { 100, 200, 300, 400 };
    Physics("near", 1, 0.5f); Physics("wide", 6, 2); Physics("coarse", 3, 0.5f); Physics("other map", 2.5f, 1); Physics("beyond", 0, 9); if (set & 1) { Physics("plain", 0, 1); Physics("edge", -3, 1); }
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A3 a = { { (D)area, (D)three, (D)height } }; D r = Subject(self, 0, a) & 0xff; Put("= %ld ", r); } g_inside = false; Look(); for (int i = 0; i < g_whos; ++i) Put("%lu ", FIELD(g_who[i]->at, 0x4c, D)); EndScene(); Rest();
    CHECK(g_lives == 0); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && *(long*)(g_objects[i].at + 4) != g_others) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;
    for (i = 0; i < 100; ++i) t_CTCPhysicsBase[i] = (void*)Trap;
    t_CTCPhysicsBase[57] = (void*)CanCollideWithThings;
    t_CTCPhysicsBase[58] = (void*)CanCollideWithThingsOneWay;
    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        for (int run = 0; run < 3; ++run) {
            g_others = run ? 1 - run : 5;
            Run(g_cases[i]);
            if (strcmp(g_log, g_cases[i].log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, g_log, g_cases[i].log); }
            if (strcmp(g_ends, run ? g_cases[i].ends[run - 1] : "")) { ++g_fails; printf("case %d run %d ends %s\n", i, run, g_ends); }
        }
    }
    g_others = 5;
    if (g_fails) { printf("0066a1e0 FAIL\n"); return 1; }
    printf("0066a1e0_TEST PASS\n");
    return 0;
}
