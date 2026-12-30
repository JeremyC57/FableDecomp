// Behaviour test of 0x00600B60, run on the object of the row: the houses and shops of a region that belong to the hero or can be bought are counted, or read from the last count, and every kind that there are any of gets its line
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "00600b60"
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
static void* t_Manager[48];
static void* t_Observer[4];
static void* t_CComponent[134];
static void* t_CZoomingComponent[147];
static void* t_CList[188];
static void* t_CViewport[143];
static void* t_CComponentContainer[144];
static void* t_CText[151];
static void* t_CSprite[149];
static void* t_CMesh[149];
static void* t_CWorld[14];
static void* t_CWorldMap[20];
static void* t_CTCPhysicsBase[100];
static bool Like(const char* name, const char* whole) { int n = (int)strlen(whole); return !strncmp(name, whole, n) && (!name[n] || name[n] == '#'); }

static void** Table(const char* cls, const char* name) { (void)cls; (void)name;  if (strstr(name, "TEXT_INSIDE")) return t_CText; if (Like(name, "PC_WORLD_MAP") || Like(name, "UI_WORLD_MAP")) return t_CZoomingComponent; if (Like(name, "PC_SUB_LIST") || Like(name, "UI_SUB_LIST") || Like(name, "PC_MAP_LIST") || Like(name, "PC_TELEPORT_LIST") || Like(name, "UI_LIST_MAP") || Like(name, "UI_LIST_TELEPORT") || Like(name, "PC_QUESTS_MENU") || Like(name, "UI_QUESTS_SELECTION_MENU") || Like(name, "the list") || Like(name, "the frame list") || Like(name, "PC_LOGBOOK_CATEGORIES") || Like(name, "Category_Child_Sell_List")) return t_CList; if (strstr(name, "SPRITE") || strstr(name, "ICON") || strstr(name, "MARKER")) return t_CSprite; if (strstr(name, "VIEWPORT")) return t_CViewport; if (strstr(name, "CONTAINER")) return t_CComponentContainer; if (Like(name, "PC_MODEL")) return t_CMesh; if (strstr(name, "TITLE") || strstr(name, "ubtitle") || strstr(name, "_TEXT") || strstr(name, "FindFirstChildOfType") || strstr(name, "GOLD_AMOUNT") || Like(name, "PC_DESCRIPTION")) return t_CText; if (!strcmp(cls, "CComponent")) return t_CComponent; if (!strcmp(cls, "CWorld")) return t_CWorld; if (!strcmp(cls, "CWorldMap")) return t_CWorldMap; return 0; }
#define DEFTABLE t_Def
static void Special(const Sig& s, D self, D hidden, D* a);
static void Whose(const char* name, D self, bool known); static float g_shift; static bool Quiet(const char* name);                              // whose call it is, when the object is none of the test
static void Fill(Object* o, const char* name, const char* words, D* a);   // the row's own contents of a new object
static void Side(const char* name, D self, D* a);                         // what a call writes back
static void Action(D* a);
static void Held(D v);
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
        case 'g': case 'G': { D* v = (D*)a[i]; Held(v[0]); if (v[1]) Put("*%ld", *(long*)v[1]); break; }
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
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; }; struct A5 { D v[5]; };

// The components of a thing: the presence bit at +0x20 and the sorted map of (kind, component) at +0x44.
static void Component(Object* thing, long kind, D component) { static D pairs[16][64]; static int at; D* m = (D*)(thing->at + 0x44); if (!m[0]) { m[0] = m[1] = (D)pairs[at++ & 15]; m[2] = m[0] + 256; } ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31); D* e = (D*)m[1]; while (e > (D*)m[0] && (long)e[-2] > kind) { e[0] = e[-2]; e[1] = e[-1]; e -= 2; } e[0] = kind; e[1] = component; m[1] += 8; }
// A definition by number with one reference more, and the end of a vector whose entries of `step` words hold references at word `at`.
static void Numbers(Object* o, long base) { for (int k = 0; k < o->size; k += 4) if (!(o->counted && k < 8)) FIELD(o->at, k, long) = base + k; }
// A component of a thing with neighbours of the two next kinds, so that a wrong kind finds a wrong object. Where it is missing, the first bits of its byte and of its word are set, so that a wrong mask finds one.
static D Has(Object* thing, long kind, const char* name, bool there = true) { for (int k = -1; k < 2; ++k) { if (!k && !there) continue; D* m = (D*)(thing->at + 0x44); bool old = false; for (D* e = (D*)m[0]; e < (D*)m[1]; e += 2) if ((long)e[0] == kind + k) { if (!k) e[1] = (D)Make(name, 0x400)->at; old = true; } if (old) continue; char b[40]; sprintf(b, "kind%ld", kind + k); Component(thing, kind + k, (D)Make(k ? b : name, 0x400)->at); } if (!there) for (int b = 7; b < 32; b += 24) if (kind & b) ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31 & ~b); Object* o = Named(name); return there ? (D)o->at : 0; }
// What the test kept in memory is given back.
static void Set(D s, const char* text) { CHECK(Lives((void*)s) >= 0); *(D*)s = Word(text); }
// A map (head word, count) over nodes { colour, parent, left, right, key, value } in ascending order.
static void NewMap(D at, int n, const long* keys, const float* values) { D* h = (D*)Make("head", 0x18)->at; D* last = h; h[2] = h[3] = (D)h; for (int i = 0; i < n; ++i) { char b[16]; sprintf(b, "node%ld", keys[i]); D* e = (D*)Make(b, 0x18)->at; e[1] = (D)last; last[i ? 3 : 1] = (D)e; if (!i) h[2] = (D)e; h[3] = (D)e; e[4] = keys[i]; *(float*)&e[5] = values[i]; last = e; if (!i) ; } *(D**)at = h; ((D*)at)[1] = n; }
// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
// A ring { next, previous, value .. }: EndRing writes the values and gives it back.
static D* RingHead(D at) { D* h = (D*)Take(12); h[0] = h[1] = (D)h; *(D**)at = h; return h; }
static D* RingAdd(D at, int size) { D* h = *(D**)at; D* n = (D*)Take(size); memset(n, 0, size); n[0] = (D)h; n[1] = h[1]; ((D*)h[1])[0] = (D)n; h[1] = (D)n; return n; }
static void EndRing(D at, const char* name, int words) { D* h = *(D**)at; Put("%s ", name); D* before = h; for (D* n = (D*)h[0]; n != h; ) { CHECK(n[1] == (D)before); before = n; for (int i = 0; i < words; ++i) { Value(n[2 + i], 1); Put(i + 1 < words ? "," : " "); } D* k = n; n = (D*)n[0]; Give(k); } CHECK(h[1] == (D)before || h[1] == (D)h); Give(h); }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
extern "C" D __fastcall AssignText(D self, D, A1 a) { *(D*)self = *(D*)a.v[0]; return self; }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL0(GetInstance, SIG("GetInstance", false, "", 'p', "CManager"))
CALL0(Get, SIG("Get", false, "", 'p', "CGameDefinitionManager"))
CALL(2, GetGlobalIndexFromClassIndex, SIG("GetGlobalIndexFromClassIndex", true, "si", 'i', ""))
CALL0(PeekWorld, SIG("PeekWorld", true, "", 'p', "CWorld"))
CALL0(IsForSale, SIG("IsForSale", true, "", 'b', ""))
CALL(2, GetTextBySymbol, SIG("GetTextBySymbol", true, "s", 'S', ""))
CALL0(ConstructString, SIG("ConstructString", false, "si", 'b', ""))
CALL(2, CreateComponent, SIG("CreateComponent", true, "sb", 'p', "CComponent"))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(1, op, SIG("op", true, "p", 'b', ""))
CALL(1, op_2, SIG("op", true, "p", 'b', ""))
CALL(1, SetEvent, SIG("SetEvent", true, "i", 'v', ""))
CALL(1, Update, SIG("Update", true, "f", 'v', ""))
CALL(1, SetColour, SIG("SetColour", true, "p", 'v', ""))
CALL(1, AddChild, SIG("AddChild", true, "g", 'v', ""))
CALL0(GetStates, SIG("GetStates", true, "", 'p', "CUIState>>>"))
CALL(1, Update_2, SIG("Update", true, "f", 'v', ""))
CALL(1, SetMaxZoom, SIG("SetMaxZoom", true, "2", 'v', ""))
CALL(1, Update_3, SIG("Update", true, "f", 'v', ""))
CALL(1, AddScrollingChild, SIG("AddScrollingChild", true, "g", 'v', ""))
CALL(3, SetValue, SIG("SetValue", true, "sbb", 'v', ""))
CALL(1, SetHeight, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, Update_4, SIG("Update", true, "f", 'v', ""))
CALL(1, SetHeight_2, SIG("SetHeight", true, "i", 'v', ""))
CALL0(PostLoadInit, SIG("PostLoadInit", true, "", 'v', ""))
CALL0(PeekWorldMap, SIG("PeekWorldMap", true, "", 'p', "CWorldMap"))
CALL(2, OnSerialise, SIG("OnSerialise", true, "pb", 'v', ""))
CALL0(OnDie, SIG("OnDie", true, "", 'v', ""))
CALL0(CanCollideWithLandscape, SIG("CanCollideWithLandscape", true, "", 'b', ""))
CALL(2, ApplyControlledAcceleration, SIG("ApplyControlledAcceleration", true, "3f", 'v', ""))
// std::set<EClothingSuitPart>: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
static void Held(D v);
// What an action holds: its kind and the two rings of parameters. The parameters have kinds and values of their own.
static void EndRing(D* h, bool values) { for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; if (values) { Piece* p = Part(k[2]); if (p && p->live) { p->live = false; if (((long*)k[2])[1] == 4) EndText(k[2] + 8); } } Give(k); } Give(h); }
static void Action(D* a) { Put("[%ld:", (long)a[0]); for (D* n = (D*)*(D*)a[1]; n != (D*)a[1]; n = (D*)n[0]) { D* p = (D*)n[2]; if (!p) { Put(" none"); continue; } if (Find((D)p)) { Put(" "); Value((D)p, 0); continue; } if (p[0] == 0x5a5a5a5a) Put(" no table"); Put(" %ld", (long)p[1]); if (p[1] == 4) Put("='%s'", Text((D)&p[2])); else { Put("="); Value(p[2], 0); } } if (*(D*)a[2] != a[2]) { Put(" |"); for (D* m = (D*)*(D*)a[2]; m != (D*)a[2]; m = (D*)m[0]) Put(" %ld", (long)m[2]); } Put(" valid %d]", *(char*)&a[3]); }
extern "C" D __fastcall NoText(D self, D) { NewText(self, ""); return self; }
extern "C" D __fastcall NoState(D self, D) { memset((void*)self, 0, 0x24); return self; }
extern "C" D __fastcall CopyState(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x24); return self; }
extern "C" D __fastcall Shown(D self, D) { return self + 0x1c; }
static void* t_Pointer[2]; static int g_pointers;

// Everything that a component holds in its states at the end, by key.
static void States(D* h, D* n) { if (!n) return; States(h, (D*)n[2]); Put("%ld:%g %g/", n[4], *(float*)&n[7], *(float*)&n[8]); for (int k = 0; k < 9; ++k) if (k != 2 && k != 3 && (k == 8 ? n[5 + k] & 0xff : n[5 + k])) { Put(" +%x=", 4 * k); Value(k == 8 ? n[5 + k] & 0xff : n[5 + k], 0); } Put("; "); States(h, (D*)n[3]); Give(n); }
static void AllStates() { Look(); for (int i = 0; i < g_count; ++i) { D* m = (D*)(g_objects[i].at + 0x24); D* h = g_objects[i].size == 0x400 ? (D*)m[0] : 0; Object* o = h ? Find((D)h) : 0; if (!o || strcmp(o->name, "states") || !h[1]) continue; Put("states of %s ", g_objects[i].name); States(h, (D*)h[1]); h[1] = 0; h[2] = h[3] = (D)h; m[1] = 0; Known(o); } Known(Named("this")); }
static void NoStates(D* m) { Object* h = Make("states", 0x40); D* p = (D*)h->at; p[2] = p[3] = (D)p; m[0] = (D)p; m[1] = 0; Known(h); }
// The copies that the function ends itself: the four texts and the head of the map belong to the copy.
static void Numbers(D set, const char* name) { static long key[9]; static const char* names[] = { "%s", "%s.1", "%s.2", "%s.3", "%s.4", 0 }; for (int i = 0; names[i]; ++i) { char b[60]; sprintf(b, names[i], name); if (i) if (long k = (long)Answer(b, 0)) { D* v[40]; int n = Nodes(*(D**)set, v); v[n] = (D*)malloc(20); v[n][0] = 1; v[n][4] = k; Chain((D*)set, v, n + 1); } } }
static void Whom(D region) { Put("%s", Text(region + 0x18)); }
extern "C" D __fastcall EndObject(D self, D, A1 a) { Look(); Object* o = Find(self); Put("%s.end(%ld) ", o ? o->name : "?", a.v[0]); return self; }
static void Held(D v) { if (!v) { Put("0"); return; } Object* o = Find(v); if (o) Put("%s", o->name); else Action((D*)v); }
static D g_all; static void One(const char* name, unsigned state, unsigned flags) { Object* o = Named(name); if (!o) o = Make(name, 0x240); FIELD(o->at, 0x91, char) = (char)state; FIELD(o->at, 0x6c, D) = flags; RingAdd((D)&g_all, 12)[2] = (D)o->at; }
static void Everybody(unsigned flags) { RingHead((D)&g_all); One("one", 12, flags); One("still", 8, flags); One("asleep", 4, flags); One("dead", 13, flags); One("in limbo", 0x2c, flags); One("other kind", 12, flags & (flags - 1)); One("two", 12, 0xffffffff); One("three", 12, flags); }
extern "C" D __fastcall TypeList(D self, D, A1 a) { Look(); Value(self, 0); Put(".PeekTypeList(%ld) ", (long)a.v[0]); return (D)&g_all; }
// A state for a key that has none yet: { node of a tree, key, state }.
extern "C" D __fastcall InsertState(D* m, D, A3 a) { D* pair = (D*)a.v[2]; D* h = (D*)m[0]; CHECK(h[1] == 0 && a.v[1] == (D)h); D* n = (D*)Take(0x38); n[0] = 1; n[1] = (D)h; n[2] = n[3] = 0; memcpy(n + 4, pair, 0x28); ((char*)(n + 5))[0x18] = 1; h[1] = h[2] = h[3] = (D)n; m[1] = 1; *(D*)a.v[0] = (D)n; return a.v[0]; }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strncmp(name, "Create", 6) || !strcmp(name, "FindChild") || !strncmp(name, "Construct", 9) || !strncmp(name, "GetMenuEntry", 12) || !strcmp(name, "FindFirstChildOfType")) { NoStates((D*)(o->at + 0x24)); FIELD(o->at, 4, D) = (D)t_Observer; FIELD(o->at, 0xb0, D) = 0x20000; FIELD(o->at, 0xb4, D) = 0x20000 + 24; }
    if (!strcmp(name, "GetRegion")) { long n = atol(words[0] ? words : o->name + 10); char b[40]; const char* form = "Region%ld"; sprintf(b, n == (long)Answer("guild", 5) ? "HeroGuildComplexInside" : form, n); FIELD(o->at, 0x18, D) = Word(b); sprintf(b, "Shown%ld", n); FIELD(o->at, 0x1c, D) = Word(b); sprintf(b, "definition%ld", n); FIELD(o->at, 0x20, D) = Word(b); FIELD(o->at, 0x54, char) = n != (long)Answer("offmap", -1); }
    if (!strcmp(name, "GetPControlledCreature")) { FIELD(o->at, 0x60, D) = (D)Make("physics", 0x20, t_CTCPhysicsBase)->at; }
    if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager;
    if (!strcmp(name, "PeekWorld") && Answer("recall", 0)) { FIELD(o->at, 0x154, float) = 3; FIELD(o->at, 0x158, float) = 4; }
    if (o->counted) { static const float ring[] = { 100, 200, 300, 400 }; memcpy(o->at + 0xe0, ring, 16); FIELD(o->at, 0x1f8, float) = 10; FIELD(o->at, 0x1fc, float) = 20; FIELD(o->at, 0x200, float) = 5; static const long way[] = { 1002 }, picture[] = { 55 }; NewMap((D)o->at + 0x188, 1, way, (const float*)picture); }  if (!strcmp(name, "PeekWorld")) { FIELD(o->at, 0x20, D) = (D)Make("search tools", 0x10)->at; FIELD(o->at, 0x24, D) = (D)Make("not the search tools", 0x10)->at; } }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; if (strstr("GetWorldMapOffset GetWorldMapNameGraphic GetNameGraphicOffset", name)) { if (!known) { Whom(self); Put("."); } const char* t = Text(self + 0x18); for (; *t; ++t) if (*t >= '0' && *t <= '9') g_shift = 100.0f * (*t - 48); } }
static bool Quiet(const char* name) { return strstr("GetInstance,PeekWorld,PeekWorldMap,GetWorldMap,GetStates,GetChildren,GetMainPlayer,", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetRegionsToDisplay")) Numbers(a[0], "show"); 
    if (!strcmp(name, "CreateMapMarkers")) { D* v = (D*)a[1]; Put("for"); for (D r = v[0]; r < v[1]; r += 0x58) { Put(" "); Whom(r); } Put("; "); } if (!strcmp(name, "ConstructString")) { char b[200]; sprintf(b, "%s of %ld", Text(a[0]), (long)a[1]); Set(a[0], b); } if (!strcmp(name, "op") && self) { Put("by "); Value(*(D*)self, 0); if (Find(*(D*)self)) Put(" %ld", ((long*)self)[1]); Put(" "); } }
extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16];
extern "C" void __fastcall Subject(D self, D edx, A5 a);
#pragma comment(linker, "/alternatename:@Subject@28=?ConstructRegionDescriptionBuyableBuildings@CTCInventoryMap@@IAEXPAVCComponent@NUISystem@@AAVCRegion@@PAVCUIRegionInfo@1@_N3@Z")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@NoText@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Get@8")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@8")
#pragma comment(linker, "/alternatename:?IsForSale@CTCBuyableHouse@@QBE_NXZ=@IsForSale@8")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@J@Z=@ConstructString@8")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@CreateComponent@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=@TypeList@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=@op@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_InMap@@QBE_NABVCThing@@@Z=@op_2@12")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@XZ=@NoState@8")
#pragma comment(linker, "/alternatename:?insert@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z=@InsertState@20")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@ABV01@@Z=@CopyState@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_PMainGameComponent")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "maps=1;op=1", 807, "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) search tools.PeekTypeList(3) op(one) by 213 op(one) by PeekWorld.PeekWorldMap 71 "
     "op(other kind) by 213 op(other kind) by PeekWorld.PeekWorldMap 71 op(two) by 213 op(two) by PeekWorld.PeekWorldMap 71 op(three) by 213 op(three) by "
     "PeekWorld.PeekWorldMap 71 house other kind.IsForSale() {info+14=0} {info+20=2} texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSES_OWNED') "
     "ConstructString('TEXT_GUI_MENU_HOUSES_OWNED',2) GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE.SetValue('TEXT_GUI_MENU_HOUSES_OWNED of 2',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE*1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_SHOP_OWNED') GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) PC_TEXT_INSIDE_CONTAINER_TEMPLATE.end(1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2.SetValue('TEXT_GUI_MENU_SHOP_OWNED',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2*1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSE_FOR_SALE1') GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2.end(1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3.SetValue('TEXT_GUI_MENU_HOUSE_FOR_SALE1',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3*1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3.end(1) states of PC_TEXT_INSIDE_CONTAINER_TEMPLATE 0:0 0/; states of PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2 0:0 0/; states of "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3 0:0 0/ +18=32896; 8 nodes left ", { "def7@1301 ", "def7@87 " } }, // one map: two houses and a shop of the hero, for the PC
    { "op=1;IsForSale=1,1,1,0,1,0", 288, "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) search tools.PeekTypeList(3) op(one) by 213 op(one) by PeekWorld.PeekWorldMap 71 "
     "op(other kind) by 213 op(other kind) by PeekWorld.PeekWorldMap 71 op(two) by 213 op(two) by PeekWorld.PeekWorldMap 71 op(three) by 213 op(three) by "
     "PeekWorld.PeekWorldMap 71 house one.IsForSale() house other kind.IsForSale() house two.IsForSale() house three.IsForSale() search tools.PeekTypeList(3) op(one) by 213 "
     "op(one) by PeekWorld.PeekWorldMap 72 op(other kind) by 213 op(other kind) by PeekWorld.PeekWorldMap 72 op(two) by 213 op(two) by PeekWorld.PeekWorldMap 72 op(three) by "
     "213 op(three) by PeekWorld.PeekWorldMap 72 house one.IsForSale() house other kind.IsForSale() house two.IsForSale() house three.IsForSale() {info+18=3} {info+1c=0} "
     "{info+20=0} texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSES_FOR_SALE') ConstructString('TEXT_GUI_MENU_HOUSES_FOR_SALE',3) "
     "GetInstance.CreateComponent('UI_TEXT_INSIDE_CONTAINER_TEMPLATE',0) UI_TEXT_INSIDE_CONTAINER_TEMPLATE.SetValue('TEXT_GUI_MENU_HOUSES_FOR_SALE of 3',1,1) the "
     "parent.AddChild(UI_TEXT_INSIDE_CONTAINER_TEMPLATE*1) texts.GetTextBySymbol('TEXT_GUI_MENU_SHOP_FOR_SALE1') "
     "GetInstance.CreateComponent('UI_TEXT_INSIDE_CONTAINER_TEMPLATE',0) UI_TEXT_INSIDE_CONTAINER_TEMPLATE.end(1) "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2.SetValue('TEXT_GUI_MENU_SHOP_FOR_SALE1',1,1) the parent.AddChild(UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2*1) "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2.end(1) states of UI_TEXT_INSIDE_CONTAINER_TEMPLATE 0:0 0/ +18=32896; states of UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2 0:0 0/ +18=32896; "
     "8 nodes left ", { "def7@1444 ", "def7@87 " } }, // two maps: houses and a shop for sale
    { "op=1,1,1,0,0,1,1,1,0,1;IsForSale=1", 881, "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) search tools.PeekTypeList(3) op(one) by 213 op(one) by PeekWorld.PeekWorldMap 71 "
     "op(other kind) by 213 op(other kind) by PeekWorld.PeekWorldMap 71 op(two) by 213 op(three) by 213 op(three) by PeekWorld.PeekWorldMap 71 house three.IsForSale() search "
     "tools.PeekTypeList(3) op(one) by 213 op(one) by PeekWorld.PeekWorldMap 72 op(other kind) by 213 op(other kind) by PeekWorld.PeekWorldMap 72 op(two) by 213 op(two) by "
     "PeekWorld.PeekWorldMap 72 op(three) by 213 op(three) by PeekWorld.PeekWorldMap 72 house other kind.IsForSale() house two.IsForSale() house three.IsForSale() {info+14=3} "
     "{info+20=0} texts.GetTextBySymbol('TEXT_GUI_MENU_SHOP_OWNED') GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE.SetValue('TEXT_GUI_MENU_SHOP_OWNED',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE*1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSE_FOR_SALE1') GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) PC_TEXT_INSIDE_CONTAINER_TEMPLATE.end(1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2.SetValue('TEXT_GUI_MENU_HOUSE_FOR_SALE1',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2*1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_SHOPS_FOR_SALEQ1') ConstructString('TEXT_GUI_MENU_SHOPS_FOR_SALEQ1',3) "
     "GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2.end(1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3.SetValue('TEXT_GUI_MENU_SHOPS_FOR_SALEQ1 of 3',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3*1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3.end(1) states of PC_TEXT_INSIDE_CONTAINER_TEMPLATE 0:0 0/; states of PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2 0:0 0/ +18=32896; states of "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3 0:0 0/ +18=32896; 8 nodes left ", { "def7@1601 ", "def7@87 " } }, // some are on another map; only shops
    { "maps=0", 256, "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) {info+14=0} {info+18=0} {info+1c=0} {info+20=0} 8 nodes left ", { "def7@87 ", "def7@87 " } }, // no map
    { "known=2", 0, "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSES_OWNED') "
     "ConstructString('TEXT_GUI_MENU_HOUSES_OWNED',10) GetInstance.CreateComponent('UI_TEXT_INSIDE_CONTAINER_TEMPLATE',0) "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE.SetValue('TEXT_GUI_MENU_HOUSES_OWNED of 10',1,1) the parent.AddChild(UI_TEXT_INSIDE_CONTAINER_TEMPLATE*1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_SHOPS_OWNED') ConstructString('TEXT_GUI_MENU_SHOPS_OWNED',9) GetInstance.CreateComponent('UI_TEXT_INSIDE_CONTAINER_TEMPLATE',0) "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE.end(1) UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2.SetValue('TEXT_GUI_MENU_SHOPS_OWNED of 9',1,1) the "
     "parent.AddChild(UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2*1) texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSES_FOR_SALE') ConstructString('TEXT_GUI_MENU_HOUSES_FOR_SALE',8) "
     "GetInstance.CreateComponent('UI_TEXT_INSIDE_CONTAINER_TEMPLATE',0) UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2.end(1) "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE#3.SetValue('TEXT_GUI_MENU_HOUSES_FOR_SALE of 8',1,1) the parent.AddChild(UI_TEXT_INSIDE_CONTAINER_TEMPLATE#3*1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_SHOPS_FOR_SALEQ1') ConstructString('TEXT_GUI_MENU_SHOPS_FOR_SALEQ1',7) "
     "GetInstance.CreateComponent('UI_TEXT_INSIDE_CONTAINER_TEMPLATE',0) UI_TEXT_INSIDE_CONTAINER_TEMPLATE#3.end(1) "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE#4.SetValue('TEXT_GUI_MENU_SHOPS_FOR_SALEQ1 of 7',1,1) the parent.AddChild(UI_TEXT_INSIDE_CONTAINER_TEMPLATE#4*1) "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE#4.end(1) states of UI_TEXT_INSIDE_CONTAINER_TEMPLATE 0:0 0/; states of UI_TEXT_INSIDE_CONTAINER_TEMPLATE#2 0:0 0/; states of "
     "UI_TEXT_INSIDE_CONTAINER_TEMPLATE#3 0:0 0/ +18=32896; states of UI_TEXT_INSIDE_CONTAINER_TEMPLATE#4 0:0 0/ +18=32896; 8 nodes left ", { "def7@1470 ", "def7@87 " } }, // from the last count: two to eleven of each kind
    { "known=1", 512, "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSE_OWNED') "
     "GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) PC_TEXT_INSIDE_CONTAINER_TEMPLATE.SetValue('TEXT_GUI_MENU_HOUSE_OWNED',1,1) the "
     "parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE*1) texts.GetTextBySymbol('TEXT_GUI_MENU_SHOP_OWNED') GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE.end(1) PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2.SetValue('TEXT_GUI_MENU_SHOP_OWNED',1,1) the "
     "parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2*1) texts.GetTextBySymbol('TEXT_GUI_MENU_HOUSE_FOR_SALE1') "
     "GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2.end(1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3.SetValue('TEXT_GUI_MENU_HOUSE_FOR_SALE1',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3*1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_SHOP_FOR_SALE1') GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0) PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3.end(1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#4.SetValue('TEXT_GUI_MENU_SHOP_FOR_SALE1',1,1) the parent.AddChild(PC_TEXT_INSIDE_CONTAINER_TEMPLATE#4*1) "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#4.end(1) states of PC_TEXT_INSIDE_CONTAINER_TEMPLATE 0:0 0/; states of PC_TEXT_INSIDE_CONTAINER_TEMPLATE#2 0:0 0/; states of "
     "PC_TEXT_INSIDE_CONTAINER_TEMPLATE#3 0:0 0/ +18=32896; states of PC_TEXT_INSIDE_CONTAINER_TEMPLATE#4 0:0 0/ +18=32896; 8 nodes left ", { "def7@1242 ", "def7@87 " } }, // from the last count: one of each, for the PC
    { "known=0", 0, "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) 8 nodes left ", { "def7@87 ", "def7@87 " } }, // from the last count: none
};
// The same cases when one call of new finds no memory: { case, number of the call, characters that stay at the start and at the end of the log, what stands between them }.
struct Lack { int at, call, head, tail; const char* log; };
static const Lack g_lacks[] = {
    { 0, 1, 697, 670, ") texts.GetTextBySymbol('TEXT_GUI_MENU_SHOP_OWNED') GetInstance.CreateComponent('PC_TEXT_INSIDE_CONTAINER_TEMPLATE',0" },
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Object* game = Make("game", 0x60); g_PMainGameComponent[0] = (D)game->at; FIELD(game->at, 0x14, D) = (D)Make("texts", 0x10)->at; FIELD(game->at, 0x1c, D) = (D)Make("players", 0x10)->at; Object* hero = Make("hero", 0x240); FIELD(self, 4, D) = (D)hero->at; Everybody(7); static const char* names[] = { "one", "two", "three", "other kind" }; for (int k = 0; k < 4; ++k) { Object* o = Named(names[k]); char b[30]; sprintf(b, "house %s", names[k]); D h = Has(o, 213, b); FIELD(h, 0x11, char) = (char)(set >> k & 1); if (set >> (4 + k) & 1) { sprintf(b, "shop %s", names[k]); Has(o, 83, b); } }
    static char region[0x58]; memset(region, 0, 0x58); static long maps[] = { 71, 72 }; FIELD(region, 0x0, D) = (D)maps; FIELD(region, 0x4, D) = FIELD(region, 0x8, D) = (D)(maps + (long)Answer("maps", 2)); Object* info = Make("info", 40); for (int k = 0; k < 10; ++k) FIELD(info->at, 4 * k, long) = (long)Answer("known", 1) + ((long)Answer("known", 1) > 1 ? k : 0); Object* parent = Make("the parent", 0x400, t_CComponent);
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A5 a = { { (D)parent->at, (D)region, (D)info->at, 0x5a5a5a00 + (set >> 8 & 1), 0x5a5a5a00 + (set >> 9 & 1) } }; Subject(self, 0, a); } g_inside = false; Look(); AllStates(); Give((void*)g_all); { int left = 0; for (int i = 0; i < g_piece; ++i) if (g_pieces[i].size == 12 && g_pieces[i].live) { ++left; g_pieces[i].live = false; } Put("%d nodes left ", left); } CHECK(g_pointers == 0); g_pointers = 0;
    CHECK(g_lives == 0); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && *(long*)(g_objects[i].at + 4) != g_others) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;
    for (i = 0; i < 48; ++i) t_Manager[i] = (void*)Trap;
    for (i = 0; i < 4; ++i) t_Observer[i] = (void*)Trap;
    for (i = 0; i < 134; ++i) t_CComponent[i] = (void*)Trap;
    for (i = 0; i < 147; ++i) t_CZoomingComponent[i] = (void*)Trap;
    for (i = 0; i < 188; ++i) t_CList[i] = (void*)Trap;
    for (i = 0; i < 143; ++i) t_CViewport[i] = (void*)Trap;
    for (i = 0; i < 144; ++i) t_CComponentContainer[i] = (void*)Trap;
    for (i = 0; i < 151; ++i) t_CText[i] = (void*)Trap;
    for (i = 0; i < 149; ++i) t_CSprite[i] = (void*)Trap;
    for (i = 0; i < 149; ++i) t_CMesh[i] = (void*)Trap;
    for (i = 0; i < 14; ++i) t_CWorld[i] = (void*)Trap;
    for (i = 0; i < 20; ++i) t_CWorldMap[i] = (void*)Trap;
    for (i = 0; i < 100; ++i) t_CTCPhysicsBase[i] = (void*)Trap;
    t_Manager[0] = (void*)SetEvent;
    t_CComponent[1] = (void*)Update;
    t_CComponent[13] = (void*)SetColour;
    t_CComponent[59] = (void*)AddChild;
    t_CComponent[82] = (void*)GetStates;
    t_CZoomingComponent[1] = (void*)Update_2;
    t_CZoomingComponent[13] = (void*)SetColour;
    t_CZoomingComponent[59] = (void*)AddChild;
    t_CZoomingComponent[82] = (void*)GetStates;
    t_CZoomingComponent[144] = (void*)SetMaxZoom;
    t_CList[1] = (void*)Update_3;
    t_CList[13] = (void*)SetColour;
    t_CList[59] = (void*)AddChild;
    t_CList[82] = (void*)GetStates;
    t_CList[144] = (void*)AddScrollingChild;
    t_CViewport[1] = (void*)Update_2;
    t_CViewport[13] = (void*)SetColour;
    t_CViewport[59] = (void*)AddChild;
    t_CViewport[82] = (void*)GetStates;
    t_CComponentContainer[1] = (void*)Update_2;
    t_CComponentContainer[13] = (void*)SetColour;
    t_CComponentContainer[59] = (void*)AddChild;
    t_CComponentContainer[82] = (void*)GetStates;
    t_CText[1] = (void*)Update_2;
    t_CText[13] = (void*)SetColour;
    t_CText[59] = (void*)AddChild;
    t_CText[82] = (void*)GetStates;
    t_CText[144] = (void*)SetValue;
    t_CSprite[1] = (void*)Update_2;
    t_CSprite[13] = (void*)SetColour;
    t_CSprite[59] = (void*)AddChild;
    t_CSprite[82] = (void*)GetStates;
    t_CSprite[144] = (void*)SetHeight;
    t_CMesh[1] = (void*)Update_4;
    t_CMesh[13] = (void*)SetColour;
    t_CMesh[59] = (void*)AddChild;
    t_CMesh[82] = (void*)GetStates;
    t_CMesh[144] = (void*)SetHeight_2;
    t_CWorld[1] = (void*)PostLoadInit;
    t_CWorld[13] = (void*)PeekWorldMap;
    t_CTCPhysicsBase[1] = (void*)OnSerialise;
    t_CTCPhysicsBase[13] = (void*)OnDie;
    t_CTCPhysicsBase[59] = (void*)CanCollideWithLandscape;
    t_CTCPhysicsBase[82] = (void*)ApplyControlledAcceleration;
    t_CComponent[0] = (void*)EndObject;
    t_CZoomingComponent[0] = (void*)EndObject;
    t_CList[0] = (void*)EndObject;
    t_CViewport[0] = (void*)EndObject;
    t_CComponentContainer[0] = (void*)EndObject;
    t_CText[0] = (void*)EndObject;
    t_CSprite[0] = (void*)EndObject;
    t_CMesh[0] = (void*)EndObject;
    t_CWorld[0] = (void*)EndObject;
    t_CTCPhysicsBase[0] = (void*)EndObject;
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
    if (g_fails) { printf("00600b60 FAIL\n"); return 1; }
    printf("00600b60_TEST PASS\n");
    return 0;
}
