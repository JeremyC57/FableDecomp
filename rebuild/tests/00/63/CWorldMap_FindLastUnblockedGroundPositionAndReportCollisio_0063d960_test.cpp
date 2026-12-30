// Behaviour test of 0x0063D960, run on the object of the row: a way over the ground is followed cell by cell until the ground cuts it: the place and whether there is one, inside the map only
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "0063d960"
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
static void* t_CWorldMap[20];
static void** Table(const char* cls, const char* name) { (void)cls; (void)name;    return 0; }
#define DEFTABLE t_Def
static void Special(const Sig& s, D self, D hidden, D* a);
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

// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL(4, CreateLineSegment, SIG("CreateLineSegment", true, "pppp", 'b', ""))
FCALL(1, FindMaxGroundZInCell, SIG("FindMaxGroundZInCell", true, "p", 'f', ""))
CALL(1, IsPosInMap, SIG("IsPosInMap", true, "3", 'b', ""))
FCALL(1, GetGroundSizeZAt, SIG("GetGroundSizeZAt", true, "3", 'f', ""))
CALL(3, Initialise, SIG("Initialise", true, "333", 'b', ""))
CALL(3, GetIntersectionWithLine, SIG("GetIntersectionWithLine", true, "33p", 'b', ""))
CALL(3, PointIsWithinLineSegment, SIG("PointIsWithinLineSegment", true, "ppp", 'b', ""))
CALL(2, PointIsWithinCellTR, SIG("PointIsWithinCellTR", true, "pp", 'b', ""))
CALL(2, PointIsWithinCellBL, SIG("PointIsWithinCellBL", true, "pp", 'b', ""))
CALL(2, PointIsWithinCellTL, SIG("PointIsWithinCellTL", true, "pp", 'b', ""))
CALL(2, PointIsWithinCellBR, SIG("PointIsWithinCellBR", true, "pp", 'b', ""))
CALL(1, GetMapNumberAt, SIG("GetMapNumberAt", true, "p", 'i', ""))
extern "C" D g_GFastOneOverSqrtTable[128]; D g_GFastOneOverSqrtTable[128]; extern "C" double __cdecl sqrt(double);
static void SqrtTable() { for (unsigned i = 0; i < 128; ++i) { unsigned bits = (126U << 23) + (i << 17) + 0x10000U; float f = 1.0f / (float)sqrt(*(float*)&bits); g_GFastOneOverSqrtTable[i] = (*(unsigned*)&f & 0x7fffffU) >> 15; } }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a;  }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "CreateLineSegment")) { float* p = (float*)a[0]; float* q = (float*)a[2]; float* c = (float*)a[3]; Put("from %g %g %g ", p[0], p[1], p[2]); for (int i = 0; i < 3; ++i) q[i] = p[i] + 1; q[2] = (float)Answer("nz", 9); c[0] = (float)Answer("cx", 3.5); c[1] = (float)Answer("cy", 4.5); c[2] = 77; }
    if (!strcmp(name, "Initialise")) { float* n = (float*)self; float f = (float)Answer("facing", 1); n[0] = f; n[1] = 0.25f; n[2] = 0; n[3] = 5; }
    if (!strcmp(name, "GetIntersectionWithLine")) { float* c = (float*)a[2]; c[0] = 5.25f; c[1] = 6.5f; c[2] = 8.75f; }
    if (!strncmp(name, "PointIsWithin", 13)) { float* p = (float*)a[0]; float* q = (float*)a[1]; Put("%g %g %g in %g %g ", p[0], p[1], p[2], q[0], q[1]); } if (!strcmp(name, "GetMapNumberAt")) Put("%ld %ld ", ((long*)a[0])[0], ((long*)a[0])[1]); }
extern "C" D g_DELTA_NOTIONAL_ZERO[16]; D g_DELTA_NOTIONAL_ZERO[16];
 
extern "C" D g_LineCollisionAround4Square[16]; D g_LineCollisionAround4Square[16];
extern "C" D __fastcall Subject(D self, D edx, A3 a);
#pragma comment(linker, "/alternatename:@Subject@20=?FindLastUnblockedGroundPositionAndReportCollision@CWorldMap@@QBE_NABVC3DVector@@0AAV2@@Z")
#pragma comment(linker, "/alternatename:?CreateLineSegment@CWorldMap@@IBE_NPBVC3DVector@@0PAV2@1@Z=@CreateLineSegment@24")
#pragma comment(linker, "/alternatename:?FindMaxGroundZInCell@CWorldMap@@IBEMPBVC3DVector@@@Z=@FindMaxGroundZInCell@12")
#pragma comment(linker, "/alternatename:?IsPosInMap@CWorldMap@@QBE_NABVC3DVector@@@Z=@IsPosInMap@12")
#pragma comment(linker, "/alternatename:?GetGroundSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z=@GetGroundSizeZAt@12")
#pragma comment(linker, "/alternatename:?Initialise@CPlane@@QAE_NABVC3DVector@@00@Z=@Initialise@20")
#pragma comment(linker, "/alternatename:?GetIntersectionWithLine@CPlane@@QBE_NABVC3DVector@@0PAV2@@Z=@GetIntersectionWithLine@20")
#pragma comment(linker, "/alternatename:?PointIsWithinLineSegment@CWorldMap@@IBE_NPBVC3DVector@@00@Z=@PointIsWithinLineSegment@20")
#pragma comment(linker, "/alternatename:?PointIsWithinCellTR@CWorldMap@@IBE_NPBVC3DVector@@0@Z=@PointIsWithinCellTR@16")
#pragma comment(linker, "/alternatename:?PointIsWithinCellBL@CWorldMap@@IBE_NPBVC3DVector@@0@Z=@PointIsWithinCellBL@16")
#pragma comment(linker, "/alternatename:?PointIsWithinCellTL@CWorldMap@@IBE_NPBVC3DVector@@0@Z=@PointIsWithinCellTL@16")
#pragma comment(linker, "/alternatename:?PointIsWithinCellBR@CWorldMap@@IBE_NPBVC3DVector@@0@Z=@PointIsWithinCellBR@16")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_DELTA_NOTIONAL_ZERO")
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_g_GFastOneOverSqrtTable")
#pragma comment(linker, "/alternatename:?LineCollisionAround4Square@CWorldMap@@1QBVC2DCoordI@@B=_g_LineCollisionAround4Square")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "CreateLineSegment=1,0;nz=11;FindMaxGroundZInCell=10", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 4 ?) GetGroundSizeZAt(3 4 ?) "
     "IsPosInMap(4 4 ?) GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) Initialise(3 4 1.5,4 4 1.5,4 5 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 PointIsWithinCellTR(out,out) 5.25 6.5 8.75 in 3 4 "
     "{result+0=5.25f} {result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 1 ", { "", "" } }, // the way goes up: the lower end counts
    { "CreateLineSegment=1,0;nz=11;FindMaxGroundZInCell=8,10", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) CreateLineSegment(out,static,out,out) from 2 3 11 "
     "FindMaxGroundZInCell(out) GetMapNumberAt(out) 7 10 = 0 ", { "", "" } }, // the way goes up over lower ground
    { "CreateLineSegment=0;tx=70;FindMaxGroundZInCell=8", 0, "{result+0=70f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) = 0 ", { "", "" } }, // the end is past the right edge of the map
    { "CreateLineSegment=0;ty=40;FindMaxGroundZInCell=8", 0, "{result+0=7f} {result+4=40f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) = 0 ", { "", "" } }, // the end is past the lower edge
    { "CreateLineSegment=1,1,0;FindMaxGroundZInCell=8", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) CreateLineSegment(out,static,out,out) from 2 3 9 "
     "FindMaxGroundZInCell(out) CreateLineSegment(out,static,out,out) from 3 4 9 FindMaxGroundZInCell(out) GetMapNumberAt(out) 7 10 = 0 ", { "", "" } }, // three cells, the ground is always lower
    { "FindMaxGroundZInCell=8,9.5", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) CreateLineSegment(out,static,out,out) from 2 3 9 "
     "FindMaxGroundZInCell(out) IsPosInMap(3 4 ?) GetGroundSizeZAt(3 4 ?) IsPosInMap(4 4 ?) GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) "
     "GetGroundSizeZAt(3 5 ?) Initialise(3 4 1.5,4 4 1.5,4 5 1.5) GetIntersectionWithLine(2 3 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 "
     "8.75 in 2 3 PointIsWithinCellTR(out,out) 5.25 6.5 8.75 in 3 4 {result+0=5.25f} {result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 1 ", { "", "" } }, // the ground cuts the way in the second cell
    { "nz=7;FindMaxGroundZInCell=8;facing=-1,1", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 4 ?) GetGroundSizeZAt(3 4 ?) "
     "IsPosInMap(4 4 ?) GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) Initialise(3 4 1.5,4 4 1.5,4 5 1.5) "
     "Initialise(3 4 1.5,4 5 1.5,3 5 1.5) GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 "
     "PointIsWithinCellBL(out,out) 5.25 6.5 8.75 in 3 4 {result+0=5.25f} {result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 1 ", { "", "" } }, // the way goes down; the first half of the cell faces away
    { "cy=5.5;FindMaxGroundZInCell=10", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) "
     "IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(4 6 ?) GetGroundSizeZAt(4 6 ?) IsPosInMap(3 6 ?) GetGroundSizeZAt(3 6 ?) Initialise(3 5 1.5,4 5 1.5,3 6 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 PointIsWithinCellTL(out,out) 5.25 6.5 8.75 in 3 5 "
     "{result+0=5.25f} {result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 1 ", { "", "" } }, // a cell of the other kind
    { "cy=5.5;FindMaxGroundZInCell=10;PointIsWithinCellTL=0", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) "
     "IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(4 6 ?) GetGroundSizeZAt(4 6 ?) IsPosInMap(3 6 ?) GetGroundSizeZAt(3 6 ?) Initialise(3 5 1.5,4 5 1.5,3 6 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 PointIsWithinCellTL(out,out) 5.25 6.5 8.75 in 3 5 "
     "Initialise(4 5 1.5,4 6 1.5,3 6 1.5) GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 "
     "PointIsWithinCellBR(out,out) 5.25 6.5 8.75 in 3 5 {result+0=5.25f} {result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 1 ", { "", "" } }, // its second half
    { "CreateLineSegment=1,0;FindMaxGroundZInCell=10;PointIsWithinCellTR=0;PointIsWithinCellBL=0", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 4 ?) GetGroundSizeZAt(3 4 ?) "
     "IsPosInMap(4 4 ?) GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) Initialise(3 4 1.5,4 4 1.5,4 5 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 PointIsWithinCellTR(out,out) 5.25 6.5 8.75 in 3 4 "
     "Initialise(3 4 1.5,4 5 1.5,3 5 1.5) GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 "
     "PointIsWithinCellBL(out,out) 5.25 6.5 8.75 in 3 4 CreateLineSegment(out,static,out,out) from 2 3 9 FindMaxGroundZInCell(out) IsPosInMap(3 4 1.5) GetGroundSizeZAt(3 4 "
     "1.5) IsPosInMap(4 4 ?) GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) Initialise(3 4 1.5,4 4 1.5,4 5 1.5) "
     "GetIntersectionWithLine(2 3 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 2 3 PointIsWithinCellTR(out,out) 5.25 6.5 8.75 in 3 4 "
     "Initialise(3 4 1.5,4 5 1.5,3 5 1.5) GetIntersectionWithLine(2 3 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 2 3 "
     "PointIsWithinCellBL(out,out) 5.25 6.5 8.75 in 3 4 GetMapNumberAt(out) 7 10 = 0 ", { "", "" } }, // outside both halves
    { "CreateLineSegment=0;cy=5.5;FindMaxGroundZInCell=10;PointIsWithinLineSegment=0", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) "
     "IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(4 6 ?) GetGroundSizeZAt(4 6 ?) IsPosInMap(3 6 ?) GetGroundSizeZAt(3 6 ?) Initialise(3 5 1.5,4 5 1.5,3 6 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 Initialise(4 5 1.5,4 6 1.5,3 6 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 GetMapNumberAt(out) 7 10 = 0 ", { "", "" } }, // behind the end
    { "CreateLineSegment=0;cy=5.5;FindMaxGroundZInCell=10;facing=0", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) "
     "IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(4 6 ?) GetGroundSizeZAt(4 6 ?) IsPosInMap(3 6 ?) GetGroundSizeZAt(3 6 ?) Initialise(3 5 1.5,4 5 1.5,3 6 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 PointIsWithinCellTL(out,out) 5.25 6.5 8.75 in 3 5 "
     "{result+0=5.25f} {result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 1 ", { "", "" } }, // the cell stands on edge
    { "CreateLineSegment=0;FindMaxGroundZInCell=10;GetIntersectionWithLine=0", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 4 ?) GetGroundSizeZAt(3 4 ?) "
     "IsPosInMap(4 4 ?) GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) Initialise(3 4 1.5,4 4 1.5,4 5 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) Initialise(3 4 1.5,4 5 1.5,3 5 1.5) GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) "
     "GetMapNumberAt(out) 7 10 = 0 ", { "", "" } }, // no intersection
    { "IsPosInMap=0,1;FindMaxGroundZInCell=10", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 4 ?) IsPosInMap(4 4 ?) "
     "GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) Initialise(3 4 0,4 4 1.5,4 5 1.5) GetIntersectionWithLine(1 2 "
     "9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 PointIsWithinCellTR(out,out) 5.25 6.5 8.75 in 3 4 {result+0=5.25f} "
     "{result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 1 ", { "", "" } }, // one corner is outside the map
    { "", 1, "{result+0=1f} {result+4=2f} {result+8=9f} GetMapNumberAt(out) 1 2 = 0 ", { "", "" } }, // no way at all
    { "CreateLineSegment=0;FindMaxGroundZInCell=8;tx=64", 0, "{result+0=64f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) = 0 ", { "", "" } }, // the end is outside the area
    { "CreateLineSegment=0;FindMaxGroundZInCell=8;ty=-1", 0, "{result+0=7f} {result+4=-1f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) = 0 ", { "", "" } }, // the end is before the area
    { "FindMaxGroundZInCell=10;GetMapNumberAt=0", 0, "{result+0=7f} {result+4=10f} {result+8=9f} CreateLineSegment(out,static,out,out) from 1 2 9 FindMaxGroundZInCell(out) IsPosInMap(3 4 ?) GetGroundSizeZAt(3 4 ?) "
     "IsPosInMap(4 4 ?) GetGroundSizeZAt(4 4 ?) IsPosInMap(4 5 ?) GetGroundSizeZAt(4 5 ?) IsPosInMap(3 5 ?) GetGroundSizeZAt(3 5 ?) Initialise(3 4 1.5,4 4 1.5,4 5 1.5) "
     "GetIntersectionWithLine(1 2 9,0.599986315 0.799981713 0,out) PointIsWithinLineSegment(out,out,out) 5.25 6.5 8.75 in 1 2 PointIsWithinCellTR(out,out) 5.25 6.5 8.75 in 3 4 "
     "{result+0=5.25f} {result+4=6.5f} {result+8=8.75f} GetMapNumberAt(out) 5 6 = 0 ", { "", "" } }, // no map there
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    FIELD(self, 0, D) = (D)t_CWorldMap; SqrtTable(); *(float*)g_DELTA_NOTIONAL_ZERO = 0.0001f; static const long square[] = { 0, 0, 1, 0, 1, 1, 0, 1 }; memcpy(g_LineCollisionAround4Square, square, 32); FIELD(self, 0x58, long) = 50; FIELD(self, 0x5c, long) = 0; FIELD(self, 0x60, long) = 0; FIELD(self, 0x64, long) = 64; FIELD(self, 0x68, long) = 32;
    static float from[3], to[3]; from[0] = 1; from[1] = 2; from[2] = 9; to[0] = (float)Answer("tx", 7); to[1] = (float)Answer("ty", 10); to[2] = 9; if (set & 1) memcpy(to, from, 12); Object* result = Make("result", 12);
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A3 a = { { (D)from, (D)to, (D)result->at } }; D r = Subject(self, 0, a) & 0xff; Put("= %ld ", r); } g_inside = false; Look(); 
    CHECK(g_lives == 0); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && *(long*)(g_objects[i].at + 4) != g_others) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;
    for (i = 0; i < 20; ++i) t_CWorldMap[i] = (void*)Trap;
    t_CWorldMap[17] = (void*)GetMapNumberAt;
    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        for (int run = 0; run < 3; ++run) {
            g_others = run ? 1 - run : 5;
            Run(g_cases[i]);
            if (strcmp(g_log, g_cases[i].log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, g_log, g_cases[i].log); }
            if (strcmp(g_ends, run ? g_cases[i].ends[run - 1] : "")) { ++g_fails; printf("case %d run %d ends %s\n", i, run, g_ends); }
        }
    }
    g_others = 5;
    if (g_fails) { printf("0063d960 FAIL\n"); return 1; }
    printf("0063d960_TEST PASS\n");
    return 0;
}
