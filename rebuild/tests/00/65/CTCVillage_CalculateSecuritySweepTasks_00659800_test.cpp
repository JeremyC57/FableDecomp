// Behaviour test of 0x00659800, run on the object of the row: the guards of the village get places round the hero, on a circle that shrinks with the time and ends before the nearest exit; a place that cannot be reached is turned aside
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "00659800"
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
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; }; struct A4 { D v[4]; };

// The components of a thing: the presence bit at +0x20 and the sorted map of (kind, component) at +0x44.
static void Component(Object* thing, long kind, D component) { static D pairs[16][64]; static int at; D* m = (D*)(thing->at + 0x44); if (!m[0]) { m[0] = m[1] = (D)pairs[at++ & 15]; m[2] = m[0] + 256; } ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31); D* e = (D*)m[1]; while (e > (D*)m[0] && (long)e[-2] > kind) { e[0] = e[-2]; e[1] = e[-1]; e -= 2; } e[0] = kind; e[1] = component; m[1] += 8; }
// A component of a thing with neighbours of the two next kinds, so that a wrong kind finds a wrong object. Where it is missing, the first bits of its byte and of its word are set, so that a wrong mask finds one.
static D Has(Object* thing, long kind, const char* name, bool there = true) { for (int k = -1; k < 2; ++k) { if (!k && !there) continue; D* m = (D*)(thing->at + 0x44); bool old = false; for (D* e = (D*)m[0]; e < (D*)m[1]; e += 2) if ((long)e[0] == kind + k) { if (!k) e[1] = (D)Make(name, 0x400)->at; old = true; } if (old) continue; char b[40]; sprintf(b, "kind%ld", kind + k); Component(thing, kind + k, (D)Make(k ? b : name, 0x400)->at); } if (!there) for (int b = 7; b < 32; b += 24) if (kind & b) ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31 & ~b); Object* o = Named(name); return there ? (D)o->at : 0; }
// What the test kept in memory is given back.
static void Rest() { int n = 0; for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++n; g_pieces[i].live = false; } Put("kept %d ", n); }
// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
// A ring { next, previous, value .. }: EndRing writes the values and gives it back.
static D* RingHead(D at) { D* h = (D*)Take(12); h[0] = h[1] = (D)h; *(D**)at = h; return h; }
static D* RingAdd(D at, int size) { D* h = *(D**)at; D* n = (D*)Take(size); memset(n, 0, size); n[0] = (D)h; n[1] = h[1]; ((D*)h[1])[0] = (D)n; h[1] = (D)n; return n; }
static void EndRing(D at, const char* name, int words) { D* h = *(D**)at; Put("%s ", name); D* before = h; for (D* n = (D*)h[0]; n != h; ) { CHECK(n[1] == (D)before); before = n; for (int i = 0; i < words; ++i) { Value(n[2 + i], 1); Put(i + 1 < words ? "," : " "); } D* k = n; n = (D*)n[0]; Give(k); } CHECK(h[1] == (D)before || h[1] == (D)h); Give(h); }
// Every word of an object holds the address of the same place of a second object, whose name ends in "'s".
static void Through(Object* o) { char b[72]; _snprintf(b, 71, "%.60s's", o->name); b[71] = 0; Object* in = Make(b, o->size); for (int k = 0; k + 4 <= o->size; k += 4) FIELD(o->at, k, D) = (D)in->at + k; }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall BitTest(D self, D, A1 a) { return ((D*)self)[a.v[0] >> 5] >> (a.v[0] & 31) & 1; }
extern "C" D __fastcall Item(D self, D) { return *(D*)(self + 4); }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL0(GetPlayerManager, SIG("GetPlayerManager", true, "", 'p', "CPlayerManager"))
CALL0(GetMainPlayer, SIG("GetMainPlayer", true, "", 'p', "CPlayer"))
CALL0(GetPControlledCreature, SIG("GetPControlledCreature", true, "", 'p', "CThingPlayerCreature"))
CALL0(GetPos, SIG("GetPos", true, "", 'p', "C3DVector"))
CALL0(PeekMyPlayer, SIG("PeekMyPlayer", true, "", 'p', "CPlayer"))
CALL0(GetWorld, SIG("GetWorld", true, "", 'p', "CWorld"))
CALL0(PeekWorld, SIG("PeekWorld", true, "", 'p', "CWorld"))
CALL0(GetFrame, SIG("GetFrame", false, "", 'i', ""))
CALL(3, GetNearestNavigablePosTo, SIG("GetNearestNavigablePosTo", true, "3f3", 'b', ""))
CALL(4, MakeCVillageTaskSecuritySweep, SIG("MakeCVillageTaskSecuritySweep", true, "3f3f", 'T', ""))
CALL(1, op, SIG("op", true, "p", 'b', ""))
static void* t_Pointer[2]; static int g_pointers;
extern "C" void __fastcall EndPointer(D self, D) { Look(); --g_pointers; if (FIELD(self, 0, D) == (D)g_bare) Put("bare "); Put("~"); Value(FIELD(self, 4, D), 0); Put(" "); }
extern "C" D __fastcall DropPointer(D self, D, A1 a) { EndPointer(self, 0); if (a.v[0] & 1) operator delete((void*)self); return self; }
extern "C" D __fastcall MakePointer(D* self, D) { t_Pointer[0] = g_bare[0] = (void*)DropPointer; self[0] = (D)g_bare; self[1] = 0; ++g_pointers; return (D)self; }
extern "C" void __fastcall SetPointer(D* self, D, A1 a) { self[1] = a.v[0]; }
static void Pointer(D* at, D thing) { MakePointer(at, 0); at[0] = (D)t_Pointer; at[1] = thing; }
static D g_all; static void One(const char* name, unsigned state, unsigned flags) { Object* o = Named(name); if (!o) o = Make(name, 0x240); FIELD(o->at, 0x91, char) = (char)state; FIELD(o->at, 0x6c, D) = flags; RingAdd((D)&g_all, 12)[2] = (D)o->at; }
static void Everybody(unsigned flags) { RingHead((D)&g_all); One("one", 12, flags); One("still", 8, flags); One("asleep", 4, flags); One("dead", 13, flags); One("in limbo", 0x2c, flags); One("other kind", 12, flags & (flags - 1)); One("two", 12, 0xffffffff); One("three", 12, flags); }
extern "C" D g_GFastOneOverSqrtTable[128]; D g_GFastOneOverSqrtTable[128]; extern "C" double __cdecl sqrt(double);
static void SqrtTable() { for (unsigned i = 0; i < 128; ++i) { unsigned bits = (126U << 23) + (i << 17) + 0x10000U; float f = 1.0f / (float)sqrt(*(float*)&bits); g_GFastOneOverSqrtTable[i] = (*(unsigned*)&f & 0x7fffffU) >> 15; } }
extern "C" double __cdecl sin(double); extern "C" double __cdecl cos(double);
extern "C" D __fastcall ClassList(D self, D) { Look(); Value(self, 0); Put(".PeekClassList() "); return (D)&g_all; }
static bool Guards(D thing) { return thing && FIELD(thing, 0x90, char) == 1; }
extern "C" D __fastcall IsGuard(D, D, A2 a) { bool guard = Guards(a.v[1]); EndPointer((D)a.v, 0); return guard; }   // the pointer comes by value: it ends here
extern "C" void __fastcall RotateXY(float* v, D, A1 a) { double t = *(float*)&a.v[0] * 6.283185307; float x = v[0], y = v[1]; v[0] = (float)(x * cos(t) - y * sin(t)); v[1] = (float)(x * sin(t) + y * cos(t)); Look(); Put("turn %.3f ", *(float*)&a.v[0]); }
extern "C" D __fastcall CountTask(D* p, D, A1 a) { p[0] = a.v[0]; p[1] = 0; if (a.v[0]) { D* c = (D*)Take(12); c[0] = 1; c[1] = 0; c[2] = a.v[0]; p[1] = (D)c; } return (D)p; }
extern "C" void __fastcall LetTask(D* p, D) { D* c = (D*)p[1]; Look(); if (c) Put("let go *%ld ", --*(long*)c); p[0] = p[1] = 0; }
class CThingAICreature; struct HasGuardProperty { char none; }; namespace std { template <class T> struct _Nonconst_traits; template <class T, class R> struct _List_iterator { D node; }; template <class I, class P> int __fastcall count_if(I first, I last, P property); }
template <class T> class CIntelligentPointer; typedef std::_List_iterator<CIntelligentPointer<CThingAICreature>, std::_Nonconst_traits<CIntelligentPointer<CThingAICreature> > > CPeople;
template <> int __fastcall std::count_if(CPeople first, CPeople last, HasGuardProperty) { int n = 0; for (D k = first.node; k != last.node; k = *(D*)k) if (Guards(((D*)k)[3])) ++n; Look(); Put("count_if=%d ", n); return n; }
static void Place(const char* name, float x, float y, float z) { char b[72]; sprintf(b, "%.40s.GetPos", name); Object* o = Make(b, 0x400); FIELD(o->at, 0, float) = x; FIELD(o->at, 4, float) = y; FIELD(o->at, 8, float) = z; }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strcmp(name, "GetPControlledCreature")) { Place(o->name, 10, 20, 5); } if (!strcmp(name, "GetWorld")) Through(o); }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; g_shift = 0; }
static bool Quiet(const char* name) { return strstr("", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetNearestNavigablePosTo")) { float* p = (float*)a[2]; float* q = (float*)a[0]; p[0] = q[0] + 0.5f; p[1] = q[1]; p[2] = 77; } if (!strcmp(name, "op")) Put("by %ld ", *(long*)self); if (!strncmp(name, "MakeCVillageTask", 16)) memset((void*)self, 0, Part(self)->size); }
extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16];
extern "C" D g_ConstantFPS[16]; D g_ConstantFPS[16];
 
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?CalculateSecuritySweepTasks@CTCVillage@@AAEXXZ")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@8")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@BitTest@12")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=@GetPlayerManager@8")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetPControlledCreature@8")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@8")
#pragma comment(linker, "/alternatename:?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ=@PeekMyPlayer@8")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@8")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@8")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@8")
#pragma comment(linker, "/alternatename:?GetNearestNavigablePosTo@CTCCreatureNavigation@@QBE_NABVC3DVector@@MAAV2@@Z=@GetNearestNavigablePosTo@20")
#pragma comment(linker, "/alternatename:?RotateXY@C3DVector@@QAEXM@Z=@RotateXY@12")
#pragma comment(linker, "/alternatename:??0CVillageTaskSecuritySweep@@QAE@ABVC3DVector@@M0M@Z=@MakeCVillageTaskSecuritySweep@24")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCVillageTaskSecuritySweep@@@@QAE@PAVCVillageTaskSecuritySweep@@@Z=@CountTask@12")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskSecuritySweep@@@@QAEXXZ=@LetTask@8")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@ClassList@8")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=@op@12")
#pragma comment(linker, "/alternatename:??RHasGuardProperty@@QBE_NV?$CIntelligentPointer@VCThingAICreature@@@@@Z=@IsGuard@16")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPointer@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_PMainGameComponent")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_ConstantFPS")
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_g_GFastOneOverSqrtTable")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@8")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unused")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "GetFrame=200;op=1", 2, "count_if=2 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 "
     "one.GetPos() other kind.GetPos() op(two) by 221 op(two) by 100 one.GetPos() two.GetPos() op(three) by 221 op(three) by 100 one.GetPos() three.GetPos() PeekWorld() "
     "GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 one.GetPos() two.GetPos() op(three) by 180 one.GetPos() three.GetPos() one.GetPos() "
     "one.GetPos() navigation.GetNearestNavigablePosTo(16.2286949 28.304924 5.62286949,5,? ? ?) MakeCVillageTaskSecuritySweep(16.7286949 28.304924 77,5,10 20 5,0.25) let go *1 "
     "turn 0.500 navigation.GetNearestNavigablePosTo(3.77130604 11.695075 5.62286949,5,16.7286949 28.304924 77) MakeCVillageTaskSecuritySweep(4.27130604 11.695075 77,5,10 20 "
     "5,0.25) let go *1 turn 0.500 people static,farmer static,guard static,second guard static,third guard tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> <0 0 0 0 0 0 0 0 0 0 0 0 0> kept "
     "13 pointers 4 ", { "", "" } }, // two guards, the circle is still wide; the second is asked for the exit first
    { "GetFrame=900;op=1", 3, "count_if=3 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 "
     "one.GetPos() other kind.GetPos() op(two) by 221 op(two) by 100 one.GetPos() two.GetPos() op(three) by 221 op(three) by 100 one.GetPos() three.GetPos() PeekWorld() "
     "GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 one.GetPos() two.GetPos() op(three) by 180 one.GetPos() three.GetPos() one.GetPos() "
     "one.GetPos() navigation.GetNearestNavigablePosTo(11.1978254 21.5971012 5.11978245,5,? ? ?) MakeCVillageTaskSecuritySweep(11.6978254 21.5971012 77,5,10 20 5,0.25) let go "
     "*1 turn 0.333 navigation.GetNearestNavigablePosTo(8.01795673 20.2387962 5.11978245,5,11.6978254 21.5971012 77) MakeCVillageTaskSecuritySweep(8.51795673 20.2387962 "
     "77,5,10 20 5,0.25) let go *1 turn 0.333 navigation.GetNearestNavigablePosTo(10.7842178 18.1641026 5.11978245,5,8.51795673 20.2387962 77) "
     "MakeCVillageTaskSecuritySweep(11.2842178 18.1641026 77,5,10 20 5,0.25) let go *1 turn 0.333 people static,farmer static,guard static,second guard static,third guard "
     "tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> <0 0 0 0 0 0 0 0 0 0 0 0 0> <0 0 0 0 0 0 0 0 0 0 0 0 0> kept 15 pointers 4 ", { "", "" } }, // three guards later
    { "GetFrame=200;op=1;GetNearestNavigablePosTo=0,0,1,0", 2, "count_if=2 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 "
     "one.GetPos() other kind.GetPos() op(two) by 221 op(two) by 100 one.GetPos() two.GetPos() op(three) by 221 op(three) by 100 one.GetPos() three.GetPos() PeekWorld() "
     "GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 one.GetPos() two.GetPos() op(three) by 180 one.GetPos() three.GetPos() one.GetPos() "
     "one.GetPos() navigation.GetNearestNavigablePosTo(16.2286949 28.304924 5.62286949,5,? ? ?) turn 0.100 navigation.GetNearestNavigablePosTo(10.1576071 30.3799591 "
     "5.62286949,5,16.7286949 28.304924 77) turn 0.200 navigation.GetNearestNavigablePosTo(4.02631903 28.4902039 5.62286949,5,10.6576071 30.3799591 77) "
     "MakeCVillageTaskSecuritySweep(4.52631903 28.4902039 77,5,10 20 5,0.25) let go *1 turn 0.500 navigation.GetNearestNavigablePosTo(3.77130604 11.695075 "
     "5.62286949,5,4.52631903 28.4902039 77) turn 0.100 navigation.GetNearestNavigablePosTo(9.84239292 9.62003994 5.62286949,5,4.27130604 11.695075 77) turn 0.200 "
     "navigation.GetNearestNavigablePosTo(15.9736805 11.5097971 5.62286949,5,10.3423929 9.62003994 77) turn 0.300 navigation.GetNearestNavigablePosTo(19.8232269 16.6425247 "
     "5.62286949,5,16.4736805 11.5097971 77) turn 0.400 navigation.GetNearestNavigablePosTo(19.9206314 23.0576916 5.62286949,5,20.3232269 16.6425247 77) turn 0.500 people "
     "static,farmer static,guard static,second guard static,third guard tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> kept 11 pointers 4 ", { "", "" } }, // the first place is found at the third attempt, the second at none
    { "GetFrame=200;op=1;radius=60;exit=14", 1, "count_if=1 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 "
     "one.GetPos() other kind.GetPos() op(two) by 221 op(two) by 100 one.GetPos() two.GetPos() op(three) by 221 op(three) by 100 one.GetPos() three.GetPos() PeekWorld() "
     "GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 one.GetPos() two.GetPos() op(three) by 180 one.GetPos() three.GetPos() one.GetPos() "
     "{this+b8=41.7994995f} one.GetPos() navigation.GetNearestNavigablePosTo(13.9889011 59.8890038 7.99167538,5,? ? ?) MakeCVillageTaskSecuritySweep(14.4889011 59.8890038 "
     "77,5,10 20 5,0.25) let go *1 turn 1.000 people static,farmer static,guard static,second guard static,third guard tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> kept 11 pointers 4 ", { "", "" } }, // the exit is nearer than the circle
    { "GetFrame=200;op=1", 18, "count_if=2 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 "
     "one.GetPos() other kind.GetPos() op(two) by 221 op(two) by 100 one.GetPos() two.GetPos() op(three) by 221 op(three) by 100 one.GetPos() three.GetPos() PeekWorld() "
     "GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 one.GetPos() two.GetPos() op(three) by 180 one.GetPos() three.GetPos() one.GetPos() "
     "one.GetPos() navigation.GetNearestNavigablePosTo(11.1978254 21.5971012 5.11978245,5,? ? ?) MakeCVillageTaskSecuritySweep(11.6978254 21.5971012 77,5,10 20 5,0.25) let go "
     "*1 turn 0.500 navigation.GetNearestNavigablePosTo(8.80217457 18.4028988 5.11978245,5,11.6978254 21.5971012 77) MakeCVillageTaskSecuritySweep(9.30217457 18.4028988 "
     "77,5,10 20 5,0.25) let go *1 turn 0.500 people static,farmer static,guard static,second guard static,third guard tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> <0 0 0 0 0 0 0 0 0 0 0 "
     "0 0> kept 13 pointers 4 ", { "", "" } }, // the sweep is urgent
    { "GetFrame=200;op=0", 2, "count_if=2 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 op(two) "
     "by 221 op(two) by 100 op(three) by 221 op(three) by 100 people static,farmer static,guard static,second guard static,third guard tasks kept 9 pointers 4 ", { "", "" } }, // no exit
    { "GetFrame=200;op=0,0,0,1,0", 1, "count_if=1 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 op(two) "
     "by 221 op(two) by 100 op(three) by 221 op(three) by 100 PeekWorld() GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 op(three) by 180 "
     "other kind.GetPos() navigation.GetNearestNavigablePosTo(17.5498428 27.152483 5,5,? ? ?) MakeCVillageTaskSecuritySweep(18.0498428 27.152483 77,5,10 20 5,0.25) let go *1 "
     "turn 1.000 people static,farmer static,guard static,second guard static,third guard tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> kept 11 pointers 4 ", { "", "" } }, // an exit by the second filter, no guard near
    { "GetFrame=200", 0, "count_if=0 ~farmer ~guard ~second guard ~third guard people static,farmer static,guard static,second guard static,third guard tasks kept 9 pointers 4 ", { "", "" } }, // no guards
    { "GetFrame=200;GetPControlledCreature=0", 1, "count_if=1 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() people static,farmer static,guard "
     "static,second guard static,third guard tasks kept 9 pointers 4 ", { "", "" } }, // no hero
    { "GetFrame=200;op=1;third=10;third y=70.1", 2, "count_if=2 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 "
     "one.GetPos() other kind.GetPos() op(two) by 221 op(two) by 100 one.GetPos() two.GetPos() op(three) by 221 op(three) by 100 one.GetPos() three.GetPos() PeekWorld() "
     "GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 one.GetPos() two.GetPos() op(three) by 180 one.GetPos() three.GetPos() one.GetPos() "
     "one.GetPos() navigation.GetNearestNavigablePosTo(16.2286949 28.304924 5.62286949,5,? ? ?) MakeCVillageTaskSecuritySweep(16.7286949 28.304924 77,5,10 20 5,0.25) let go *1 "
     "turn 0.500 navigation.GetNearestNavigablePosTo(3.77130604 11.695075 5.62286949,5,16.7286949 28.304924 77) MakeCVillageTaskSecuritySweep(4.27130604 11.695075 77,5,10 20 "
     "5,0.25) let go *1 turn 0.500 people static,farmer static,guard static,second guard static,third guard tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> <0 0 0 0 0 0 0 0 0 0 0 0 0> kept "
     "13 pointers 4 ", { "", "" } }, // two exits nearly as far: the height decides
    { "GetFrame=200;op=1,1,0;radius=80", 1, "count_if=1 ~farmer ~guard GetPlayerManager() GetPlayerManager.GetMainPlayer() GetPlayerManager.GetMainPlayer.GetPControlledCreature() "
     "GetPlayerManager.GetMainPlayer.GetPControlledCreature.GetPos() {this+14=10f} {this+18=20f} {this+1c=5f} game's+24.PeekMyPlayer() "
     "game's.PeekMyPlayer.GetPControlledCreature() GetWorld() GetWorld's+20.PeekClassList() op(one) by 221 op(one) by 100 op(other kind) by 221 op(other kind) by 100 op(two) "
     "by 221 op(two) by 100 op(three) by 221 op(three) by 100 PeekWorld() GetFrame() GetWorld() GetWorld's+20.PeekClassList() op(one) by 180 op(two) by 180 op(three) by 180 "
     "one.GetPos() navigation.GetNearestNavigablePosTo(33.9565163 51.9420242 7.39565182,5,? ? ?) MakeCVillageTaskSecuritySweep(34.4565163 51.9420242 77,5,10 20 5,0.25) let go "
     "*1 turn 1.000 people static,farmer static,guard static,second guard static,third guard tasks <0 0 0 0 0 0 0 0 0 0 0 0 0> kept 11 pointers 4 ", { "", "" } }, // the exit is inside the circle, and no guard is near
};
// The same cases when one call of new finds no memory: { case, number of the call, characters that stay at the start and at the end of the log, what stands between them }.
struct Lack { int at, call, head, tail; const char* log; };
static const Lack g_lacks[] = {
    { 0, 1, 842, 12, "turn 0.500 navigation.GetNearestNavigablePosTo(3.77130604 11.695075 5.62286949,5,16.7286949 28.304924 77) MakeCVillageTaskSecuritySweep(4.27130604 11.695075 77,5,10 20 "
     "5,0.25) let go *1 turn 0.500 people static,farmer static,guard static,second guard static,third guard tasks 0 <0 0 0 0 0 0 0 0 0 0 0 0 0> kept 11" },
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Everybody(0x1f); SqrtTable(); Object* game = Make("game", 0x200); Through(game); g_PMainGameComponent[0] = (D)game->at; g_ConstantFPS[0] = 25; FIELD(self, 0x10, long) = 100; FIELD(self, 0xb4, char) = (char)(set >> 4 & 1); FIELD(self, 0xb8, float) = (float)Answer("radius", 12);
    RingHead(self + 0x2c); static const char* names[] = { "farmer", "guard", "second guard", "third guard" }; for (int k = 0; k < 4; ++k) { Object* o = Make(names[k], 0x240); FIELD(o->at, 0x90, char) = (char)(k && k <= (set & 15)); Pointer(RingAdd(self + 0x2c, 16) + 2, (D)o->at); if (k == 1) Has(o, 7, "navigation"); } RingHead(self + 0x5c);
    Place("hero", 10, 20, 5); Place("one", (float)Answer("exit", 40), 60, 8); Place("other kind", 200, 200, 5); Place("two", 100, 90, 5); Place("three", (float)Answer("third", 10), (float)Answer("third y", 200), 0);
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); Subject(self, 0); g_inside = false; Look(); EndRing(self + 0x2c, "people", 2); EndRing(self + 0x5c, "tasks", 1); Give((void*)0); Rest(); Put("pointers %d ", g_pointers); g_pointers = 0;
    CHECK(g_lives == 0); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && *(long*)(g_objects[i].at + 4) != g_others) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;

    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        for (int run = 0; run < 3; ++run) {
            g_others = run ? 1 - run : 5;
            Run(g_cases[i]);
            if (strcmp(g_log, g_cases[i].log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, g_log, g_cases[i].log); }
            if (strcmp(g_ends, run ? g_cases[i].ends[run - 1] : "")) { ++g_fails; printf("case %d run %d ends %s\n", i, run, g_ends); }
        }
    }
    g_others = 5;
    for (i = 0; i < (int)(sizeof g_lacks / sizeof *g_lacks); ++i) {
        const Lack& l = g_lacks[i]; const char* whole = g_cases[l.at].log; int n = (int)strlen(l.log);
        g_lack = l.call; Run(g_cases[l.at]); g_lack = 0;
        if (g_len != l.head + n + l.tail || memcmp(g_log, whole, l.head) || memcmp(g_log + l.head, l.log, n) || strcmp(g_log + l.head + n, whole + strlen(whole) - l.tail)) { ++g_fails; printf("case %d without memory for call %d ran\n%s\n", l.at, l.call, g_log); }
    }
    if (g_fails) { printf("00659800 FAIL\n"); return 1; }
    printf("00659800_TEST PASS\n");
    return 0;
}
