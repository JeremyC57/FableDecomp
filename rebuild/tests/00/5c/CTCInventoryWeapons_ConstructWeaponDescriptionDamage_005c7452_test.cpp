// Behaviour test of 0x005C7452, run on the object of the row: the damage of a weapon and its difference to the one in the hand are added to the description
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "005c7452"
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
static void Set(D s, const char* text) { CHECK(Lives((void*)s) >= 0); *(D*)s = Word(text); }
// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
// Every word of an object holds the address of the same place of a second object, whose name ends in "'s".
static void Through(Object* o) { char b[72]; _snprintf(b, 71, "%.60s's", o->name); b[71] = 0; Object* in = Make(b, o->size); for (int k = 0; k + 4 <= o->size; k += 4) FIELD(o->at, k, D) = (D)in->at + k; }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL0(RefreshActiveWeaponData, SIG("RefreshActiveWeaponData", true, "", 'v', ""))
CALL0(Get, SIG("Get", false, "", 'p', "CGameDefinitionManager"))
CALL(2, GetGlobalIndexFromClassIndex, SIG("GetGlobalIndexFromClassIndex", true, "si", 'i', ""))
CALL0(GetDefinitionManager, SIG("GetDefinitionManager", true, "", 'p', "CGameDefinitionManager"))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(2, resize, SIG("resize", true, "ir", 'v', ""))
CALL0(IsMeleeWeaponClass, SIG("IsMeleeWeaponClass", false, "i", 'b', ""))
FCALL0(GetDamageMultiplierFromAugmentationSet, SIG("GetDamageMultiplierFromAugmentationSet", false, "V", 'f', ""))
CALL(2, GetTextBySymbol, SIG("GetTextBySymbol", true, "s", 'S', ""))
CALL(2, GetPDefFromGlobalIndex_2, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
// Texts are joined and compared as they are.
static void Join(D to, const char* a, const char* b) { char t[2000]; _snprintf(t, 1999, "%s%s", a, b); t[1999] = 0; NewText(to, t); }
extern "C" D __fastcall JoinTexts(D to, D a, A1 b) { Join(to, Text(a), Text(b.v[0])); return to; }
extern "C" D __fastcall AddText(D self, D, A1 a) { char t[2000]; _snprintf(t, 1999, "%s%s", Text(self), Text(a.v[0])); t[1999] = 0; Set(self, t); return self; }
extern "C" D __fastcall NumberText(D to, D n) { Look(); Put("number(%ld) ", (long)n); char t[30]; sprintf(t, "%ld", (long)n); NewText(to, t); return to; }
static void Augment(char* def, long* first, long slots) { FIELD(def, 0x28, long) = slots; FIELD(def, 0x40, D) = (D)first; FIELD(def, 0x44, D) = FIELD(def, 0x48, D) = (D)(first + (long)Answer("have", 3)); }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; long k = atol(o->name + 3); if (k == 30) { static const int at[] = { 0x3c, 0x4c, 0x50, 0x54 }; static const char* words[] = { " ", "(", ")", "+" }; for (int i = 0; i < 4; ++i) FIELD(o->at, at[i], D) = Word(words[i]); }
    if (k > 100 && o->counted) { FIELD(o->at, 0x2c, long) = 3; FIELD(o->at, 0x44, float) = 12.5f; FIELD(o->at, 0xa0, long) = 77; static long first[] = { 81, 82, 83 }; FIELD(o->at, 0x2c, long) = 3; } if (k == 77) FIELD(o->at, 0x54, float) = 20.0f;
    if (k == 200) { static long first[] = { 81, 82, 83 }; Augment(o->at, first, (long)Answer("slots", 2)); } }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "resize")) { D* v = (D*)self; long n = (long)a[0]; long* p = n ? (long*)Take(4 * n) : 0; for (long i = 0; i < n; ++i) p[i] = *(long*)a[1]; v[0] = (D)p; v[1] = v[2] = (D)(p + n); } }
extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16];
extern "C" void __fastcall Subject(D self, D edx, A3 a);
#pragma comment(linker, "/alternatename:@Subject@20=?ConstructWeaponDescriptionDamage@CTCInventoryWeapons@@QBEXAAVCWideString@@JM@Z")
#pragma comment(linker, "/alternatename:?RefreshActiveWeaponData@CTCInventoryWeapons@@QBEXXZ=@RefreshActiveWeaponData@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Get@8")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z=@resize@16")
#pragma comment(linker, "/alternatename:?IsMeleeWeaponClass@CTCWeapon@@SI_NW4EWeaponClass@@@Z=@IsMeleeWeaponClass@8")
#pragma comment(linker, "/alternatename:?GetDamageMultiplierFromAugmentationSet@CTCObjectAugmentations@@SIMABV?$vector@JV?$allocator@J@std@@@std@@@Z=@GetDamageMultiplierFromAugmentationSet@8")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@JoinTexts@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@AddText@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@NumberText@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex_2@16")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_PMainGameComponent")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "GetGlobalIndexFromClassIndex=30;GetDamageMultiplierFromAugmentationSet=1.5;part:CObjectAugmentationsDef=200", 1500, "RefreshActiveWeaponData() Get() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get() Get.GetPDefFromGlobalIndex(30) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(5) def5.Part('CWeaponDef') GetPDefFromGlobalIndex(105) def5.Part('CObjectAugmentationsDef') GetPDefFromGlobalIndex(200) "
     "resize(2,0) IsMeleeWeaponClass(3) GetDamageMultiplierFromAugmentationSet([81 82]) game's+14.GetTextBySymbol('TEXT_GUI_MENU_DAMAGE') number(188) number(38) text 'Sword. "
     "TEXT_GUI_MENU_DAMAGE 188 (+38)' ", { "def200@325 def105@468 def5@468 def30@468 ", "def30@126 def105@248 def105@248 def200@313 def200@313 " } }, // a sword that is better
    { "GetGlobalIndexFromClassIndex=30;GetDamageMultiplierFromAugmentationSet=1.5;part:CObjectAugmentationsDef=200;slots=5", 2500, "RefreshActiveWeaponData() Get() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get() Get.GetPDefFromGlobalIndex(30) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(5) def5.Part('CWeaponDef') GetPDefFromGlobalIndex(105) def5.Part('CObjectAugmentationsDef') GetPDefFromGlobalIndex(200) "
     "resize(5,0) IsMeleeWeaponClass(3) GetDamageMultiplierFromAugmentationSet([81 82 83 0 0]) game's+14.GetTextBySymbol('TEXT_GUI_MENU_DAMAGE') number(188) number(-62) text "
     "'Sword. TEXT_GUI_MENU_DAMAGE 188 (-62)' ", { "def200@325 def105@476 def5@476 def30@476 ", "def30@126 def105@248 def105@248 def200@313 def200@313 " } }, // worse, with more slots than augmentations
    { "GetGlobalIndexFromClassIndex=30;GetDamageMultiplierFromAugmentationSet=1;IsMeleeWeaponClass=0;part:CObjectAugmentationsDef=0", 2000, "RefreshActiveWeaponData() Get() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get() Get.GetPDefFromGlobalIndex(30) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(5) def5.Part('CWeaponDef') GetPDefFromGlobalIndex(105) def5.Part('CObjectAugmentationsDef') IsMeleeWeaponClass(3) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(77) GetDamageMultiplierFromAugmentationSet([]) game's+14.GetTextBySymbol('TEXT_GUI_MENU_DAMAGE') "
     "number(200) number(0) text 'Sword. TEXT_GUI_MENU_DAMAGE 200 (0)' ", { "def77@378 def105@493 def5@493 def30@493 ", "def30@126 def105@248 def105@248 def77@378 " } }, // a bow, the same damage, no augmentations
    { "GetGlobalIndexFromClassIndex=30;GetDamageMultiplierFromAugmentationSet=1.0;part:CObjectAugmentationsDef=0", 1247, "RefreshActiveWeaponData() Get() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get() Get.GetPDefFromGlobalIndex(30) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(5) def5.Part('CWeaponDef') GetPDefFromGlobalIndex(105) def5.Part('CObjectAugmentationsDef') IsMeleeWeaponClass(3) "
     "GetDamageMultiplierFromAugmentationSet([]) game's+14.GetTextBySymbol('TEXT_GUI_MENU_DAMAGE') number(125) number(0) text 'Sword. TEXT_GUI_MENU_DAMAGE 125 (0)' ", { "def105@422 def5@422 def30@422 ", "def30@126 def105@248 def105@248 " } }, // rounded to the next number
    { "GetGlobalIndexFromClassIndex=30;GetDamageMultiplierFromAugmentationSet=1.0;part:CObjectAugmentationsDef=0;slots=0", 1254, "RefreshActiveWeaponData() Get() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get() Get.GetPDefFromGlobalIndex(30) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(5) def5.Part('CWeaponDef') GetPDefFromGlobalIndex(105) def5.Part('CObjectAugmentationsDef') IsMeleeWeaponClass(3) "
     "GetDamageMultiplierFromAugmentationSet([]) game's+14.GetTextBySymbol('TEXT_GUI_MENU_DAMAGE') number(125) number(0) text 'Sword. TEXT_GUI_MENU_DAMAGE 125 (0)' ", { "def105@422 def5@422 def30@422 ", "def30@126 def105@248 def105@248 " } }, // rounded down
    { "GetGlobalIndexFromClassIndex=30;GetDamageMultiplierFromAugmentationSet=1.5;part:CObjectAugmentationsDef=200;have=1;slots=2", 1500, "RefreshActiveWeaponData() Get() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get() Get.GetPDefFromGlobalIndex(30) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(5) def5.Part('CWeaponDef') GetPDefFromGlobalIndex(105) def5.Part('CObjectAugmentationsDef') GetPDefFromGlobalIndex(200) "
     "resize(2,0) IsMeleeWeaponClass(3) GetDamageMultiplierFromAugmentationSet([81 0]) game's+14.GetTextBySymbol('TEXT_GUI_MENU_DAMAGE') number(188) number(38) text 'Sword. "
     "TEXT_GUI_MENU_DAMAGE 188 (+38)' ", { "def200@325 def105@467 def5@467 def30@467 ", "def30@126 def105@248 def105@248 def200@313 def200@313 " } }, // one augmentation
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Object* game = Make("game", 0x200); Through(game); g_PMainGameComponent[0] = (D)game->at; static D text; NewText((D)&text, "Sword. ");
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A3 a = { { (D)&text, 5, 0 } }; *(float*)&a.v[2] = (float)(set / 100.0); Subject(self, 0, a); } g_inside = false; Look(); Put("text '%s' ", Text((D)&text)); EndText((D)&text);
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
    if (g_fails) { printf("005c7452 FAIL\n"); return 1; }
    printf("005c7452_TEST PASS\n");
    return 0;
}
