// Behaviour test of 0x0064A639, run on the object of the row: the guild seal flashes when the hero can rise a level: its reminder, the fading, the seal by the rings and at every place where it was earned
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "0064a639"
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

// Texts: a string object holds the address of a record { text, length } of the test; made and ended once.
static const void* g_live[600]; static int g_lives;
static const char* Keep(const char* a) { static char pool[200000]; static int at; for (int i = 0; i < at; i += (int)strlen(pool + i) + 1) if (!strcmp(pool + i, a)) return pool + i; char* p = pool + at; strcpy(p, a); at += (int)strlen(p) + 1; CHECK(at < 199000); return p; }
static D Word(const char* text) { static D recs[1500][2]; const char* k = Keep(text); int i = 0; for (; recs[i][0]; ++i) if (recs[i][0] == (D)k) return (D)recs[i]; CHECK(i < 1499); recs[i][0] = (D)k; recs[i][1] = strlen(k); return (D)recs[i]; }
static int Lives(const void* p) { for (int i = 0; i < g_lives; ++i) if (g_live[i] == p) return i; return -1; }
static void NewText(D s, const char* text) { CHECK(Lives((void*)s) < 0); *(D*)s = Word(text); g_live[g_lives++] = (void*)s; }
static void EndText(D s) { int i = Lives((void*)s); if (i < 0) { CHECK(!"ends a text that is not there"); return; } g_live[i] = g_live[--g_lives]; }
static const char* Text(D s) { const char** t = *(const char***)s; return t ? *t : ""; }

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
static void* t_Engine[24];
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

// The components of a thing: the presence bit at +0x20 and the sorted map of (kind, component) at +0x44.
static void Component(Object* thing, long kind, D component) { static D pairs[16][64]; static int at; D* m = (D*)(thing->at + 0x44); if (!m[0]) { m[0] = m[1] = (D)pairs[at++ & 15]; m[2] = m[0] + 256; } ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31); D* e = (D*)m[1]; while (e > (D*)m[0] && (long)e[-2] > kind) { e[0] = e[-2]; e[1] = e[-1]; e -= 2; } e[0] = kind; e[1] = component; m[1] += 8; }
// A component of a thing with neighbours of the two next kinds, so that a wrong kind finds a wrong object. Where it is missing, the first bits of its byte and of its word are set, so that a wrong mask finds one.
static D Has(Object* thing, long kind, const char* name, bool there = true) { for (int k = -1; k < 2; ++k) { if (!k && !there) continue; D* m = (D*)(thing->at + 0x44); bool old = false; for (D* e = (D*)m[0]; e < (D*)m[1]; e += 2) if ((long)e[0] == kind + k) { if (!k) e[1] = (D)Make(name, 0x400)->at; old = true; } if (old) continue; char b[40]; sprintf(b, "kind%ld", kind + k); Component(thing, kind + k, (D)Make(k ? b : name, 0x400)->at); } if (!there) for (int b = 7; b < 32; b += 24) if (kind & b) ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31 & ~b); Object* o = Named(name); return there ? (D)o->at : 0; }
// What the test kept in memory is given back.
static void Rest() { int n = 0; for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++n; g_pieces[i].live = false; } Put("kept %d ", n); }
// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
// A map by key: "0/8/12" makes nodes of `size` bytes, each the right child of the one before; EndTree writes all of them in order and gives them back.
static D* TreeHead(D at) { D* h = (D*)Take(16); h[0] = 0; h[1] = 0; h[2] = h[3] = (D)h; ((D*)at)[0] = (D)h; ((D*)at)[1] = 0; return h; }
static D* TreeAdd(D at, long key, int size) { D* h = *(D**)at; D* n = (D*)Take(size); memset(n, 0, size); n[4] = key; n[1] = h[1] ? h[3] : (D)h; if (h[1]) ((D*)h[3])[3] = (D)n; else { h[1] = (D)n; h[2] = (D)n; } h[3] = (D)n; ++((D*)at)[1]; return n; }
static void EndNodes(D* n, int words, int depth) { if (!n || depth > 40) return; EndNodes((D*)n[2], words, depth + 1); if (Find(n[4])) { Value(n[4], 0); Put(":"); } else Put("%ld:", (long)n[4]); for (int i = 0; i < words; ++i) { Value(n[5 + i], 1); Put(i + 1 < words ? "," : " "); } EndNodes((D*)n[3], words, depth + 1); Give(n); }
static void EndTree(D at, const char* name, int words) { D* h = *(D**)at; Put("%s(%ld) ", name, ((D*)at)[1]); if (h[1]) { D* a = (D*)h[1]; while (a[2]) a = (D*)a[2]; D* b = (D*)h[1]; while (b[3]) b = (D*)b[3]; CHECK(h[2] == (D)a && h[3] == (D)b && ((D*)h[1])[1] == (D)h); } else CHECK(h[2] == (D)h && h[3] == (D)h); EndNodes((D*)h[1], words, 0); Give(h); }
// Every word of an object holds the address of the same place of a second object, whose name ends in "'s".
static void Through(Object* o) { char b[72]; _snprintf(b, 71, "%.60s's", o->name); b[71] = 0; Object* in = Make(b, o->size); for (int k = 0; k + 4 <= o->size; k += 4) FIELD(o->at, k, D) = (D)in->at + k; }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
extern "C" D __fastcall BitTest(D self, D, A1 a) { return ((D*)self)[a.v[0] >> 5] >> (a.v[0] & 31) & 1; }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL0(PeekGuiDef, SIG("PeekGuiDef", false, "", 'p', "CPlayerGuiDef"))
CALL(1, SetEnabled, SIG("SetEnabled", true, "b", 'v', ""))
CALL(1, Update, SIG("Update", true, "f", 'v', ""))
CALL0(IsOpen, SIG("IsOpen", true, "", 'b', ""))
CALL(3, Open, SIG("Open", true, "ffh", 'v', ""))
FCALL0(GetFadeInOutAlpha, SIG("GetFadeInOutAlpha", true, "", 'f', ""))
CALL0(GetMainPlayer, SIG("GetMainPlayer", true, "", 'p', "CPlayer"))
CALL0(PeekPControlledCreature, SIG("PeekPControlledCreature", true, "", 'p', "CThingPlayerCreature"))
CALL0(IsChild, SIG("IsChild", true, "", 'b', ""))
CALL(1, GetDefGlobalIndexFromName, SIG("GetDefGlobalIndexFromName", true, "s", 'i', ""))
CALL(1, GetNumberOfItemsOfTypeInInventory, SIG("GetNumberOfItemsOfTypeInInventory", true, "i", 'i', ""))
CALL(1, ScaleAlpha, SIG("ScaleAlpha", true, "i", 'i', ""))
CALL(1, GetRenderTargetDimensions, SIG("GetRenderTargetDimensions", true, "", 'O', ""))
CALL(3, SetPersistentPrimitive, SIG("SetPersistentPrimitive", true, "ppi", 'v', ""))
extern "C" D __fastcall Less(D self, D, A1 a) { return strcmp(*(const char**)self, *(const char**)a.v[0]) < 0; }   // a string object holds the address of its record

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a; if (!strcmp(s.name, "GetRenderTargetDimensions")) { ((long*)hidden)[0] = 1280; ((long*)hidden)[1] = 960; return; } printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strcmp(name, "PeekPControlledCreature")) { FIELD(o->at, 0x91, char) = (char)Answer("dead", 2); Has(o, 17, "inventory", Answer("part", 1) != 0); } }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; g_shift = 0; }
static bool Quiet(const char* name) { return strstr("", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "SetPersistentPrimitive")) { D* p = (D*)a[1]; Put("sprite"); for (int k = 1; k < 21; ++k) { Put(" "); D v = p[k]; bool part = v >> 24 == 0x5a || v >> 24 == 0xa5; if (part) { D fill = v >> 24; int n = 1; while (n < 4 && (v >> (24 - 8 * n) & 0xff) == fill) ++n; v = n < 4 ? v & 0xffffffff >> 8 * n : 0; Put(n < 4 ? "?" : "? "); if (n == 4) continue; } if ( v >= 0x100000 && v < 0x2000000) Put("?"); else Value(v, 0); } Put("; "); } }
extern "C" D g_GPDisplayManager[16]; D g_GPDisplayManager[16];
extern "C" void __fastcall Subject(D self, D edx, A1 a);
#pragma comment(linker, "/alternatename:@Subject@12=?Draw@CDrawGuildSeal@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=@PeekGuiDef@8")
#pragma comment(linker, "/alternatename:?SetEnabled@CDrawGuildSeal@NPlayerGui@@QAEX_N@Z=@SetEnabled@12")
#pragma comment(linker, "/alternatename:?Update@CFadeInFadeOutBase@@QAEXM@Z=@Update@12")
#pragma comment(linker, "/alternatename:?IsOpen@CFadeInFadeOutBase@@QBE_NXZ=@IsOpen@8")
#pragma comment(linker, "/alternatename:?Open@CFadeInFadeOutBase@@QAEXMMVCRGBColour@@@Z=@Open@20")
#pragma comment(linker, "/alternatename:?GetFadeInOutAlpha@CFadeInFadeOutBase@@QBEMXZ=@GetFadeInOutAlpha@8")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@PeekPControlledCreature@8")
#pragma comment(linker, "/alternatename:?IsChild@CThingCreatureBase@@QBE_NXZ=@IsChild@8")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@BitTest@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetDefGlobalIndexFromName@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@GetNumberOfItemsOfTypeInInventory@12")
#pragma comment(linker, "/alternatename:?ScaleAlpha@CDrawBase@NPlayerGui@@QBEEE@Z=@ScaleAlpha@12")
#pragma comment(linker, "/alternatename:?GetRenderTargetDimensions@CDisplayManager@@QAE?BVC2DExtentsI@@XZ=@GetRenderTargetDimensions@12")
#pragma comment(linker, "/alternatename:??M?$CBasicString@D@@QBE_NABV0@@Z=@Less@12")
#pragma comment(linker, "/alternatename:?GPDisplayManager@@3PAVCDisplayManager@@A=_g_GPDisplayManager")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "IsOpen=1;IsChild=0;graphic=9", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') "
     "inventory.GetNumberOfItemsOfTypeInInventory(7) {this+18=1} display.GetRenderTargetDimensions() ScaleAlpha(126) engine.SetPersistentPrimitive(handles,out,192) sprite 0 ?0 "
     "37f 889f 37f 889f 68 602 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(126) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 9 0 0 0 2 "
     "07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(126) engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 9 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // it is open and begins to close; the reminder is not due
    { "IsOpen=0;time=4.6;IsChild=0", 0, "PeekGuiDef() {this+4c=5.0999999f} {this+5c=601} SetEnabled(1) PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+2c=2} this+30.Open(1.5,1.5,#ff000000) "
     "this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() players.GetMainPlayer.PeekPControlledCreature() "
     "players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') inventory.GetNumberOfItemsOfTypeInInventory(7) "
     "{this+18=1} display.GetRenderTargetDimensions() ScaleAlpha(126) engine.SetPersistentPrimitive(handles,out,192) sprite 0 ?0 37f 889f 37f 889f 68 603 0 0 0 2 07ffffff ?1 0 "
     "0 0 0 0 0; ScaleAlpha(126) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(126) "
     "engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // it is dark and opens again; the reminder is due
    { "IsOpen=0;cycles=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+2c=0} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() {this+18=1} {this+5c=601} ScaleAlpha(126) "
     "engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(126) "
     "engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; SetEnabled(0) kept 4 ", { "", "" } }, // the last flash is over
    { "IsOpen=0;fading=1;graphic=9;core=0", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() {this+18=1} ScaleAlpha(126) "
     "engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 9 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(126) "
     "engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 9 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 3 ", { "", "" } }, // it fades; the graphic is no quest
    { "paused=1;time=9", 0, "PeekGuiDef() this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() players.GetMainPlayer.PeekPControlledCreature() "
     "players.GetMainPlayer.PeekPControlledCreature.IsChild() {this+18=1} {this+5c=601} ScaleAlpha(126) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f "
     "11f 12f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(126) engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 601 0 0 0 2 07ffffff ?1 "
     "0 0 0 0 0 0; kept 4 ", { "", "" } }, // the world stands still
    { "GetFadeInOutAlpha=0;IsOpen=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() kept 4 ", { "", "" } }, // nothing to be seen
    { "enabled=0", 0, "PeekGuiDef() {this+4c=4.5f} kept 4 ", { "", "" } }, // it is off
    { "cycles=0", 0, "PeekGuiDef() {this+4c=4.5f} SetEnabled(0) kept 4 ", { "", "" } }, // no flash is left
    { "ready=0;IsOpen=1;time=9", 0, "PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} kept 4 ", { "", "" } }, // the hero cannot rise
    { "IsOpen=1;places=0;IsChild=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() kept 4 ", { "", "" } }, // a child, no places
    { "IsOpen=1;IsChild=0;GetNumberOfItemsOfTypeInInventory=0;places=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') "
     "inventory.GetNumberOfItemsOfTypeInInventory(7) {this+18=1} {this+5c=601} ScaleAlpha(126) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 "
     "601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // the hero has no seal
    { "IsOpen=1;IsChild=0;GetDefGlobalIndexFromName=0;places=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') "
     "{this+18=1} {this+5c=601} ScaleAlpha(126) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // there is no such thing as a seal
    { "IsOpen=1;IsChild=0;part=0;places=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() {this+18=1} {this+5c=601} ScaleAlpha(126) "
     "engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // the hero has no inventory
    { "IsOpen=1;IsChild=0;dead=3;places=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() {this+18=1} {this+5c=601} ScaleAlpha(126) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 "
     "601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // the hero is dead
    { "IsOpen=1;IsChild=0;graphic=601;GetFadeInOutAlpha=0.5", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') "
     "inventory.GetNumberOfItemsOfTypeInInventory(7) {this+18=1} display.GetRenderTargetDimensions() ScaleAlpha(127) engine.SetPersistentPrimitive(handles,out,192) sprite 0 ?0 "
     "37f 889f 37f 889f 68 603 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(127) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 601 0 0 0 2 "
     "07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(127) engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // the quest seal
    { "IsOpen=1;IsChild=0;graphic=5;GetFadeInOutAlpha=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') "
     "inventory.GetNumberOfItemsOfTypeInInventory(7) {this+18=1} display.GetRenderTargetDimensions() ScaleAlpha(255) engine.SetPersistentPrimitive(handles,out,192) sprite 0 ?0 "
     "37f 889f 37f 889f 68 602 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(255) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 5 0 0 0 2 "
     "07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(255) engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 5 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // the plain seal
    { "IsOpen=1;IsChild=0;core=0;graphic=601;GetFadeInOutAlpha=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') "
     "inventory.GetNumberOfItemsOfTypeInInventory(7) {this+18=1} display.GetRenderTargetDimensions() ScaleAlpha(255) engine.SetPersistentPrimitive(handles,out,192) sprite 0 ?0 "
     "37f 889f 37f 889f 68 602 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(255) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 601 0 0 0 2 "
     "07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(255) engine.SetPersistentPrimitive(handles+10,out,192) sprite 0 ?0 21f 22f 21f 22f 68 601 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; kept 3 ", { "", "" } }, // no such sprite is known
    { "IsOpen=1;IsChild=0;graphic=9;places=1", 0, "PeekGuiDef() {this+4c=4.5f} PeekGuiDef() this+30.Update(0.5) this+30.IsOpen() {this+3c=1} this+30.GetFadeInOutAlpha() {this+28=static} players.GetMainPlayer() "
     "players.GetMainPlayer.PeekPControlledCreature() players.GetMainPlayer.PeekPControlledCreature.IsChild() world's+10.GetDefGlobalIndexFromName('OBJECT_GUILD_SEAL_1') "
     "inventory.GetNumberOfItemsOfTypeInInventory(7) {this+18=1} display.GetRenderTargetDimensions() ScaleAlpha(126) engine.SetPersistentPrimitive(handles,out,192) sprite 0 ?0 "
     "37f 889f 37f 889f 68 602 0 0 0 2 07ffffff ?1 0 0 0 0 0 0; ScaleAlpha(126) engine.SetPersistentPrimitive(handles+8,out,192) sprite 0 ?0 11f 12f 11f 12f 68 9 0 0 0 2 "
     "07ffffff ?1 0 0 0 0 0 0; kept 4 ", { "", "" } }, // one place where a level was earned
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    FIELD(self, 8, D) = (D)Make("players", 0x10)->at; Object* world = Make("world", 0x400); Through(world); FIELD(world->at, 0xa4, char) = (char)Answer("paused", 0); FIELD(self, 0xc, D) = (D)world->at; FIELD(self, 0x18, D) = 0; Object* handles = Make("handles", 0x40); FIELD(self, 0x1c, D) = (D)handles->at; FIELD(self, 0x28, char) = (char)Answer("enabled", 1); FIELD(self, 0x29, char) = (char)Answer("ready", 1); FIELD(self, 0x2c, long) = (long)Answer("cycles", 3); FIELD(self, 0x30, char) = (char)Answer("fading", 0); FIELD(self, 0x4c, float) = (float)Answer("time", 4); FIELD(self, 0x5c, long) = (long)Answer("graphic", 0);
    static float places[2][2] = { { 11, 12 }, { 21, 22 } }; FIELD(self, 0x50, D) = (D)places; FIELD(self, 0x54, D) = (D)places + 8 * (D)(long)Answer("places", 2); Object* info = Make("info", 0x80); FIELD(info->at, 0, float) = 0.5f; FIELD(info->at, 0x34, D) = (D)Make("engine", 0x10, t_Engine)->at; g_GPDisplayManager[0] = (D)Make("display", 0x10)->at;
    Object* gui = Make("PeekGuiDef", 0x940); FIELD(gui->at, 0x6c, float) = 3; FIELD(gui->at, 0x70, float) = 5; FIELD(gui->at, 0x174, float) = 30; FIELD(gui->at, 0x178, float) = 400; FIELD(gui->at, 0x180, float) = 7; FIELD(gui->at, 0x184, float) = 9; FIELD(gui->at, 0x1bc, long) = 601; FIELD(gui->at, 0x1f4, long) = 602; FIELD(gui->at, 0x1f8, long) = 603;
    TreeHead((D)gui->at + 0x934); static const char* keys[] = { "HUD_ORB", "HUD_ORB_QUEST_CORE", "HUD_X" }; for (int k = 0; k < 3; ++k) if (k != 1 || Answer("core", 1)) { D* n = TreeAdd((D)gui->at + 0x934, 0, 24); n[4] = Word(keys[k]); n[5] = k == 1 ? 601 : 700 + k; } FIELD(self, 0x3d, char) = 1;
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A1 a = { { (D)info->at } }; Subject(self, 0, a); } g_inside = false; Look(); Rest();
    CHECK(g_lives == 0); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && *(long*)(g_objects[i].at + 4) != g_others) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;
    for (i = 0; i < 24; ++i) t_Engine[i] = (void*)Trap;
    t_Engine[23] = (void*)SetPersistentPrimitive;
    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        for (int run = 0; run < 3; ++run) {
            g_others = run ? 1 - run : 5;
            Run(g_cases[i]);
            if (strcmp(g_log, g_cases[i].log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, g_log, g_cases[i].log); }
            if (strcmp(g_ends, run ? g_cases[i].ends[run - 1] : "")) { ++g_fails; printf("case %d run %d ends %s\n", i, run, g_ends); }
        }
    }
    g_others = 5;
    if (g_fails) { printf("0064a639 FAIL\n"); return 1; }
    printf("0064a639_TEST PASS\n");
    return 0;
}
