// Behaviour test of 0x00607330, run on the object of the row: the console screen of the log book is built: the texts go into the window, the books and the kinds of entries get lists, and what has none cannot be chosen
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "00607330"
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

static void** Table(const char* cls, const char* name) { (void)cls; (void)name;  if (Like(name, "UI_SUB_LIST") || Like(name, "UI_LOGBOOK_CATEGORIES")) return t_CList; if (Like(name, "UI_ITEM_MODEL_TEMPLATE_NEW")) return t_CMesh; if (strstr(name, "VIEWPORT")) return t_CViewport; if (strstr(name, "SPRITE")) return t_CSprite; if (strstr(name, "UI_TEXT_")) return t_CText; if (strstr(name, "UI_")) return t_CComponent; if (Like(name, "PC_WORLD_MAP") || Like(name, "UI_WORLD_MAP")) return t_CZoomingComponent; if (Like(name, "PC_SUB_LIST") || Like(name, "UI_SUB_LIST") || Like(name, "PC_MAP_LIST") || Like(name, "PC_TELEPORT_LIST") || Like(name, "UI_LIST_MAP") || Like(name, "UI_LIST_TELEPORT") || Like(name, "PC_QUESTS_MENU") || Like(name, "UI_QUESTS_SELECTION_MENU") || Like(name, "the list") || Like(name, "the frame list") || Like(name, "PC_LOGBOOK_CATEGORIES") || Like(name, "Category_Child_Sell_List")) return t_CList; if (strstr(name, "SPRITE") || strstr(name, "ICON") || strstr(name, "MARKER")) return t_CSprite; if (strstr(name, "VIEWPORT")) return t_CViewport; if (strstr(name, "CONTAINER")) return t_CComponentContainer; if (Like(name, "PC_MODEL")) return t_CMesh; if (strstr(name, "TITLE") || strstr(name, "ubtitle") || strstr(name, "_TEXT") || strstr(name, "FindFirstChildOfType") || strstr(name, "GOLD_AMOUNT") || Like(name, "PC_DESCRIPTION")) return t_CText; if (!strcmp(cls, "CComponent")) return t_CComponent; if (!strcmp(cls, "CWorld")) return t_CWorld; if (!strcmp(cls, "CWorldMap")) return t_CWorldMap; return 0; }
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
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; }; struct A4 { D v[4]; }; struct A8 { D v[8]; };

// The components of a thing: the presence bit at +0x20 and the sorted map of (kind, component) at +0x44.
static void Component(Object* thing, long kind, D component) { static D pairs[16][64]; static int at; D* m = (D*)(thing->at + 0x44); if (!m[0]) { m[0] = m[1] = (D)pairs[at++ & 15]; m[2] = m[0] + 256; } ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31); D* e = (D*)m[1]; while (e > (D*)m[0] && (long)e[-2] > kind) { e[0] = e[-2]; e[1] = e[-1]; e -= 2; } e[0] = kind; e[1] = component; m[1] += 8; }
// A definition by number with one reference more, and the end of a vector whose entries of `step` words hold references at word `at`.
static void Numbers(Object* o, long base) { for (int k = 0; k < o->size; k += 4) if (!(o->counted && k < 8)) FIELD(o->at, k, long) = base + k; }
// A component of a thing with neighbours of the two next kinds, so that a wrong kind finds a wrong object. Where it is missing, the first bits of its byte and of its word are set, so that a wrong mask finds one.
static D Has(Object* thing, long kind, const char* name, bool there = true) { for (int k = -1; k < 2; ++k) { if (!k && !there) continue; D* m = (D*)(thing->at + 0x44); bool old = false; for (D* e = (D*)m[0]; e < (D*)m[1]; e += 2) if ((long)e[0] == kind + k) { if (!k) e[1] = (D)Make(name, 0x400)->at; old = true; } if (old) continue; char b[40]; sprintf(b, "kind%ld", kind + k); Component(thing, kind + k, (D)Make(k ? b : name, 0x400)->at); } if (!there) for (int b = 7; b < 32; b += 24) if (kind & b) ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31 & ~b); Object* o = Named(name); return there ? (D)o->at : 0; }
// std::list<long>: a head word that holds the address of a ring of nodes { next, previous, value }.
static void Append(D list, long value) { D* end = *(D**)list; D* n = (D*)malloc(12); n[0] = (D)end; n[1] = end[1]; n[2] = value; ((D*)end[1])[0] = (D)n; end[1] = (D)n; }
// A map (head word, count) over nodes { colour, parent, left, right, key, value } in ascending order.
static void NewMap(D at, int n, const long* keys, const float* values) { D* h = (D*)Make("head", 0x18)->at; D* last = h; h[2] = h[3] = (D)h; for (int i = 0; i < n; ++i) { char b[16]; sprintf(b, "node%ld", keys[i]); D* e = (D*)Make(b, 0x18)->at; e[1] = (D)last; last[i ? 3 : 1] = (D)e; if (!i) h[2] = (D)e; h[3] = (D)e; e[4] = keys[i]; *(float*)&e[5] = values[i]; last = e; if (!i) ; } *(D**)at = h; ((D*)at)[1] = n; }
// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
// A map by key: "0/8/12" makes nodes of `size` bytes, each the right child of the one before; EndTree writes all of them in order and gives them back.
static D* TreeHead(D at) { D* h = (D*)Take(16); h[0] = 0; h[1] = 0; h[2] = h[3] = (D)h; ((D*)at)[0] = (D)h; ((D*)at)[1] = 0; return h; }
static D* TreeAdd(D at, long key, int size) { D* h = *(D**)at; D* n = (D*)Take(size); memset(n, 0, size); n[4] = key; n[1] = h[1] ? h[3] : (D)h; if (h[1]) ((D*)h[3])[3] = (D)n; else { h[1] = (D)n; h[2] = (D)n; } h[3] = (D)n; ++((D*)at)[1]; return n; }
static void EndNodes(D* n, int words, int depth) { if (!n || depth > 40) return; EndNodes((D*)n[2], words, depth + 1); if (Find(n[4])) { Value(n[4], 0); Put(":"); } else Put("%ld:", (long)n[4]); for (int i = 0; i < words; ++i) { Value(n[5 + i], 1); Put(i + 1 < words ? "," : " "); } EndNodes((D*)n[3], words, depth + 1); Give(n); }
static void EndTree(D at, const char* name, int words) { D* h = *(D**)at; Put("%s(%ld) ", name, ((D*)at)[1]); if (h[1]) { D* a = (D*)h[1]; while (a[2]) a = (D*)a[2]; D* b = (D*)h[1]; while (b[3]) b = (D*)b[3]; CHECK(h[2] == (D)a && h[3] == (D)b && ((D*)h[1])[1] == (D)h); } else CHECK(h[2] == (D)h && h[3] == (D)h); EndNodes((D*)h[1], words, 0); Give(h); }
static void EndRing(D at, const char* name, int words) { D* h = *(D**)at; Put("%s ", name); D* before = h; for (D* n = (D*)h[0]; n != h; ) { CHECK(n[1] == (D)before); before = n; for (int i = 0; i < words; ++i) { Value(n[2 + i], 1); Put(i + 1 < words ? "," : " "); } D* k = n; n = (D*)n[0]; Give(k); } CHECK(h[1] == (D)before || h[1] == (D)h); Give(h); }
// Every word of an object holds the address of the same place of a second object, whose name ends in "'s".
static void Through(Object* o) { char b[72]; _snprintf(b, 71, "%.60s's", o->name); b[71] = 0; Object* in = Make(b, o->size); for (int k = 0; k + 4 <= o->size; k += 4) FIELD(o->at, k, D) = (D)in->at + k; }
extern "C" void __cdecl Rebalance(D node, D* root) { *(char*)node = 1; }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" D __fastcall CopyText(D self, D, A1 a) { NewText(self, Text(a.v[0])); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL0(GetInstance, SIG("GetInstance", false, "", 'p', "CManager"))
CALL0(GetMainPlayer, SIG("GetMainPlayer", true, "", 'p', "CPlayer"))
CALL(2, CreateComponent, SIG("CreateComponent", true, "sb", 'p', "CComponent"))
CALL(1, GetAllItems, SIG("GetAllItems", true, "V", 'v', ""))
CALL0(IsBook, SIG("IsBook", false, "i", 'b', ""))
CALL0(GetDescription, SIG("GetDescription", false, "i", 'S', ""))
CALL(8, CreateMenuEntryComponent, SIG("CreateMenuEntryComponent", true, "sffsftft", 'p', "CComponent"))
CALL0(GetDefinitionManager, SIG("GetDefinitionManager", true, "", 'p', "CGameDefinitionManager"))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL0(GetStartingRightHandedSet, SIG("GetStartingRightHandedSet", false, "i", 'O', ""))
CALL(3, GetAnim, SIG("GetAnim", true, "sip", 'p', "CAnimationEntry"))
CALL0(GetDetails, SIG("GetDetails", false, "i", 'S', ""))
CALL0(GetEngineGraphic, SIG("GetEngineGraphic", false, "i", 'O', ""))
CALL(2, GetMenuEntryFromCategory, SIG("GetMenuEntryFromCategory", true, "ip", 'p', "CComponent"))
CALL(2, GetPDefFromGlobalIndex_2, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(1, SetEvent, SIG("SetEvent", true, "i", 'v', ""))
CALL(1, ObserveEvent, SIG("ObserveEvent", true, "i", 'v', ""))
CALL(1, Update, SIG("Update", true, "f", 'v', ""))
CALL(1, FindChild, SIG("FindChild", true, "t", 'p', "CComponent"))
CALL0(GetColour, SIG("GetColour", true, "", 'i', ""))
CALL(1, AddChild, SIG("AddChild", true, "g", 'v', ""))
CALL(2, SetDeletion, SIG("SetDeletion", true, "d", 'v', ""))
CALL0(GetType, SIG("GetType", true, "", 'i', ""))
CALL0(MakeUnavailable, SIG("MakeUnavailable", true, "", 'v', ""))
CALL(1, Update_2, SIG("Update", true, "f", 'v', ""))
CALL(2, Pan, SIG("Pan", true, "v", 'v', ""))
CALL(1, SetMinZoom, SIG("SetMinZoom", true, "2", 'v', ""))
CALL(1, SetMaxZoom, SIG("SetMaxZoom", true, "2", 'v', ""))
CALL(1, SetZoomCenter, SIG("SetZoomCenter", true, "2", 'v', ""))
CALL(1, GetZoomCenter, SIG("GetZoomCenter", true, "", '2', ""))
CALL(1, Update_3, SIG("Update", true, "f", 'v', ""))
CALL0(GetSelectedChild, SIG("GetSelectedChild", true, "", 'i', ""))
CALL(1, AddScrollingChildDynamically, SIG("AddScrollingChildDynamically", true, "g", 'v', ""))
CALL(1, AddScrollingChild, SIG("AddScrollingChild", true, "g", 'v', ""))
CALL(1, AddNonScrollingChild, SIG("AddNonScrollingChild", true, "g", 'v', ""))
CALL(1, AddNonScrollingChildDynamically, SIG("AddNonScrollingChildDynamically", true, "g", 'v', ""))
CALL(1, GetPositionOffset, SIG("GetPositionOffset", true, "", '2', ""))
FCALL0(GetAlphaOffset, SIG("GetAlphaOffset", true, "", 'f', ""))
CALL(1, AddScrollingChildAndSetOffsets, SIG("AddScrollingChildAndSetOffsets", true, "g", 'v', ""))
CALL(1, InitialiseOffsets, SIG("InitialiseOffsets", true, "i", 'v', ""))
CALL(1, SetDefaultChild, SIG("SetDefaultChild", true, "i", 'v', ""))
CALL(1, AddFakeChild, SIG("AddFakeChild", true, "p", 'v', ""))
CALL(4, AddTextLine, SIG("AddTextLine", true, "shti", 'v', ""))
CALL(4, AddTextLine_2, SIG("AddTextLine", true, "shii", 'v', ""))
CALL0(GetValue, SIG("GetValue", true, "", 'p', "CWideString"))
CALL(3, SetValue, SIG("SetValue", true, "isb", 'v', ""))
CALL(3, SetValue_2, SIG("SetValue", true, "sbb", 'v', ""))
CALL(3, SetValue_3, SIG("SetValue", true, "sbb", 'v', ""))
CALL0(GetFont, SIG("GetFont", true, "", 'p', "CCountedPointer<CFontBank>"))
CALL(1, SetTextWindow, SIG("SetTextWindow", true, "4", 'v', ""))
CALL0(GetTextWindow, SIG("GetTextWindow", true, "", 'p', "C2DBoxF"))
CALL(1, SetAngle, SIG("SetAngle", true, "f", 'v', ""))
CALL(1, SetWidth, SIG("SetWidth", true, "i", 'v', ""))
CALL(1, SetHeight, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetGraphicIndex, SIG("SetGraphicIndex", true, "i", 'v', ""))
CALL0(GetGraphicIndex, SIG("GetGraphicIndex", true, "", 'i', ""))
CALL0(GetWidth, SIG("GetWidth", true, "", 'i', ""))
CALL0(GetHeight, SIG("GetHeight", true, "", 'i', ""))
CALL(1, Update_4, SIG("Update", true, "f", 'v', ""))
CALL0(GetMeshIndex, SIG("GetMeshIndex", true, "", 'i', ""))
CALL(1, SetMeshIndex, SIG("SetMeshIndex", true, "i", 'v', ""))
CALL(1, SetHeight_2, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetWidth_2, SIG("SetWidth", true, "i", 'v', ""))
CALL(1, SetAnimationIndex, SIG("SetAnimationIndex", true, "i", 'v', ""))
CALL(1, SetMeshType, SIG("SetMeshType", true, "i", 'v', ""))
CALL(1, SetOrientation, SIG("SetOrientation", true, "p", 'v', ""))
CALL0(PostLoadInit, SIG("PostLoadInit", true, "", 'v', ""))
CALL0(GetThingManager, SIG("GetThingManager", true, "", 'p', "CThingManager"))
CALL(2, OnSerialise, SIG("OnSerialise", true, "pb", 'v', ""))
CALL(1, ConstructFromParams, SIG("ConstructFromParams", true, "p", 'v', ""))
CALL0(OnKill, SIG("OnKill", true, "", 'v', ""))
CALL0(CanCollideWithLandscape, SIG("CanCollideWithLandscape", true, "", 'b', ""))
CALL0(IsPhysicsMeshImpassable, SIG("IsPhysicsMeshImpassable", true, "", 'b', ""))
FCALL0(GetFacingAngleXZ, SIG("GetFacingAngleXZ", true, "", 'f', ""))
CALL(2, HasCollidedWithLandscapeAt, SIG("HasCollidedWithLandscapeAt", true, "3p", 'b', ""))
// std::set<EClothingSuitPart>: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
static void Held(D v);
// What an action holds: its kind and the two rings of parameters. The parameters have kinds and values of their own.
static void EndRing(D* h, bool values) { for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; if (values) { Piece* p = Part(k[2]); if (p && p->live) { p->live = false; if (((long*)k[2])[1] == 4) EndText(k[2] + 8); } } Give(k); } Give(h); }
static void Action(D* a) { Put("[%ld:", (long)a[0]); for (D* n = (D*)*(D*)a[1]; n != (D*)a[1]; n = (D*)n[0]) { D* p = (D*)n[2]; if (!p) { Put(" none"); continue; } if (Find((D)p)) { Put(" "); Value((D)p, 0); continue; } if (p[0] == 0x5a5a5a5a) Put(" no table"); Put(" %ld", (long)p[1]); if (p[1] == 4) Put("='%s'", Text((D)&p[2])); else { Put("="); Value(p[2], 0); } } if (*(D*)a[2] != a[2]) { Put(" |"); for (D* m = (D*)*(D*)a[2]; m != (D*)a[2]; m = (D*)m[0]) Put(" %ld", (long)m[2]); } Put(" valid %d]", *(char*)&a[3]); }
extern "C" D __fastcall Shown(D self, D) { return self + 0x1c; }
static void* t_Pointer[2]; static int g_pointers;

// Everything that a component holds in its states at the end, by key.
static void States(D* h, D* n) { if (!n) return; States(h, (D*)n[2]); Put("%ld:%g %g/", n[4], *(float*)&n[7], *(float*)&n[8]); for (int k = 0; k < 9; ++k) if (k != 2 && k != 3 && (k == 8 ? n[5 + k] & 0xff : n[5 + k])) { Put(" +%x=", 4 * k); Value(k == 8 ? n[5 + k] & 0xff : n[5 + k], 0); } Put("; "); States(h, (D*)n[3]); Give(n); }
static void AllStates() { Look(); for (int i = 0; i < g_count; ++i) { D* m = (D*)(g_objects[i].at + 0x24); D* h = g_objects[i].size == 0x400 ? (D*)m[0] : 0; Object* o = h ? Find((D)h) : 0; if (!o || strcmp(o->name, "states") || !h[1]) continue; Put("states of %s ", g_objects[i].name); States(h, (D*)h[1]); h[1] = 0; h[2] = h[3] = (D)h; m[1] = 0; Known(o); } Known(Named("this")); }
static void NoStates(D* m) { Object* h = Make("states", 0x40); D* p = (D*)h->at; p[2] = p[3] = (D)p; m[0] = (D)p; m[1] = 0; Known(h); }
static D NewHead(int size) { D* h = (D*)Take(size); memset(h, 0, size); h[2] = h[3] = (D)h; return (D)h; }
// The copies that the function ends itself: the four texts and the head of the map belong to the copy.
static void Numbers(D set, const char* name) { static long key[9]; static const char* names[] = { "%s", "%s.1", "%s.2", "%s.3", "%s.4", 0 }; for (int i = 0; names[i]; ++i) { char b[60]; sprintf(b, names[i], name); if (i) if (long k = (long)Answer(b, 0)) { D* v[40]; int n = Nodes(*(D**)set, v); v[n] = (D*)malloc(20); v[n][0] = 1; v[n][4] = k; Chain((D*)set, v, n + 1); } } }
static void Whom(D region) { Put("%s", Text(region + 0x18)); }
extern "C" D __fastcall EndObject(D self, D, A1 a) { Look(); Object* o = Find(self); Put("%s.end(%ld) ", o ? o->name : "?", a.v[0]); return self; }
static void Held(D v) { if (!v) { Put("0"); return; } Object* o = Find(v); if (o) Put("%s", o->name); else Action((D*)v); }
// The entries of the log book: a map from the kind to a vector of entries of three texts; the copy belongs to the function.
extern "C" D __fastcall CopyEntries(D* self, D, A1 from) { Look(); Put("entries of "); Value(from.v[0], 0); Put(" "); self[0] = NewHead(0x20); D* v[40]; int n = 0; for (long kind = 0; kind < 8; ++kind) { char b[20]; sprintf(b, "kind%ld", kind); int m = (int)Answer(b, 0); if (!m) continue; D* k = (D*)Take(0x20); k[0] = 1; k[4] = kind; k[5] = (D)Take(12 * m + 12); k[6] = k[5] + 12 * m; k[7] = k[6] + 12; for (int i = 0; i < m; ++i) for (int t = 0; t < 3; ++t) { static const char* what[] = { "name", "short", "text" }; char c[40]; sprintf(c, "%s %ld.%d", what[t], kind, i); NewText(k[5] + 12 * i + 4 * t, c); } v[n++] = k; } Chain(self, v, n); return (D)self; }
namespace NUISystem { class CComponent; } namespace std { template <class T> struct _Nonconst_traits; template <class T> struct _Const_traits; template <class T, class R> struct _List_iterator { D node; }; struct __false_type { }; template <class T> class allocator;
template <class T, class A> class list { public: typedef _List_iterator<T, _Nonconst_traits<T> > iterator; D head; template <class I> void _M_insert_dispatch(iterator at, I first, I last, const __false_type&); }; }
typedef NUISystem::CComponent* CShown; typedef std::_List_iterator<CShown, std::_Const_traits<CShown> > CFrom;
template <> template <> void std::list<CShown, std::allocator<CShown> >::_M_insert_dispatch<CFrom>(std::list<CShown, std::allocator<CShown> >::iterator at, CFrom first, CFrom last, const std::__false_type&) { CHECK(at.node == head && ((D*)head)[1] == head && ((D*)last.node)[1] == last.node); for (D n = first.node; n != last.node; n = *(D*)n) Append((D)&head, ((D*)n)[2]); }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a; if (!strcmp(s.name, "GetEngineGraphic")) { memset((void*)hidden, 0, 14); *(long*)hidden = a[0] == (D)(long)Answer("no picture", 32) ? 0 : 900 + a[0]; return; } if (!strcmp(s.name, "GetStartingRightHandedSet")) { for (int k = 0; k < 6; ++k) ((float*)hidden)[k] = (float)(a[0] + k); return; }  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strncmp(name, "Create", 6) || !strcmp(name, "FindChild") || !strncmp(name, "Construct", 9) || !strncmp(name, "GetMenuEntry", 12) || !strcmp(name, "FindFirstChildOfType")) { NoStates((D*)(o->at + 0x24)); FIELD(o->at, 4, D) = (D)t_Observer; FIELD(o->at, 0xb0, D) = 0x20000; FIELD(o->at, 0xb4, D) = 0x20000 + 24; }
    if (!strcmp(name, "GetRegion")) { long n = atol(words[0] ? words : o->name + 10); char b[40]; const char* form = "Region%ld"; sprintf(b, n == (long)Answer("guild", 5) ? "HeroGuildComplexInside" : form, n); FIELD(o->at, 0x18, D) = Word(b); sprintf(b, "Shown%ld", n); FIELD(o->at, 0x1c, D) = Word(b); sprintf(b, "definition%ld", n); FIELD(o->at, 0x20, D) = Word(b); FIELD(o->at, 0x54, char) = n != (long)Answer("offmap", -1); }
    if (!strcmp(name, "GetPControlledCreature")) { FIELD(o->at, 0x60, D) = (D)Make("physics", 0x20, t_CTCPhysicsBase)->at; }
    if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager;
    if (!strcmp(name, "PeekWorld") && Answer("recall", 0)) { FIELD(o->at, 0x154, float) = 3; FIELD(o->at, 0x158, float) = 4; }
    if (o->counted) { static const float ring[] = { 100, 200, 300, 400 }; memcpy(o->at + 0xe0, ring, 16); FIELD(o->at, 0x1f8, float) = 10; FIELD(o->at, 0x1fc, float) = 20; FIELD(o->at, 0x200, float) = 5; static const long way[] = { 1002 }, picture[] = { 55 }; NewMap((D)o->at + 0x188, 1, way, (const float*)picture); } if (!strcmp(name, "GetMainPlayer")) Through(o); if (o->counted) { long book = atol(o->name + 3); if (book > 30 && book < 40) { FIELD(o->at, 0x70, long) = 500 + book; FIELD(o->at, 0x7d, char) = book == 32 ? 4 : 1; } } if (!strcmp(name, "GetAnim")) FIELD(o->at, 0, long) = 444; }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; if (strstr("GetWorldMapOffset GetWorldMapNameGraphic GetNameGraphicOffset", name)) { if (!known) { Whom(self); Put("."); } const char* t = Text(self + 0x18); for (; *t; ++t) if (*t >= '0' && *t <= '9') g_shift = 100.0f * (*t - 48); } }
static bool Quiet(const char* name) { return strstr("GetInstance,PeekWorld,PeekWorldMap,GetWorldMap,GetStates,GetChildren,GetMainPlayer,", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetRegionsToDisplay")) Numbers(a[0], "show"); 
    if (!strcmp(name, "CreateMapMarkers")) { D* v = (D*)a[1]; Put("for"); for (D r = v[0]; r < v[1]; r += 0x58) { Put(" "); Whom(r); } Put("; "); } if (!strcmp(name, "GetAllItems")) { D* v = (D*)a[0]; int n = (int)Answer("items", 3); long* k = (long*)Take(8 * n); v[0] = (D)k; v[1] = v[2] = (D)(k + 2 * n); for (int i = 0; i < n; ++i) { k[2 * i] = 31 + i; k[2 * i + 1] = 1; } } if (!strcmp(name, "SetOrientation")) { Put("facing "); for (int k = 0; k < 6; ++k) Put("%g ", ((float*)a[0])[k]); } }
extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16];
extern "C" D __fastcall Subject(D self, D edx, A1 a);
#pragma comment(linker, "/alternatename:@Subject@12=?ConstructLogbookList@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@PAV23@@Z")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@8")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@GetMainPlayer@8")
#pragma comment(linker, "/alternatename:??0?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAE@ABV01@@Z=@CopyEntries@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@CreateComponent@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@GetAllItems@12")
#pragma comment(linker, "/alternatename:?IsBook@CTCInventoryItem@@SI_NJ@Z=@IsBook@8")
#pragma comment(linker, "/alternatename:?GetDescription@CTCInventoryItem@@SI?AVCWideString@@J@Z=@GetDescription@8")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetStartingRightHandedSet@CTCInventoryItem@@SI?AVCRightHandedSet@@J@Z=@GetStartingRightHandedSet@8")
#pragma comment(linker, "/alternatename:?GetAnim@CAnimationSet@@QBEABVCAnimationEntry@@ABVCCharString@@JABVCAnimFilterBase@@@Z=@GetAnim@20")
#pragma comment(linker, "/alternatename:?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z=@GetDetails@8")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetEngineGraphic@CTCInventoryItem@@SI?AVCEngineGraphic@@J@Z=@GetEngineGraphic@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:?GetMenuEntryFromCategory@CTCInventoryMap@@IAEPAVCComponent@NUISystem@@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAV23@@Z=@GetMenuEntryFromCategory@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex_2@16")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_PMainGameComponent")
#pragma comment(linker, "/alternatename:??_GCAnimFilterBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCAnimFilterNoGroup@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterNoGroup@@UBEPAVCAnimFilterBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??RCAnimFilterNoGroup@@UBE_NABVCAnimationEntry@@@Z=_Unused")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "kind0=1;kind1=2;kind3=1;kind4=2;kind5=1;kind6=2;kind7=3;old=1;GetType=0", 0, "entries of players.GetMainPlayer's+108 GetInstance.CreateComponent('UI_LOGBOOK_CATEGORIES',0) UI_LOGBOOK_CATEGORIES.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BASICS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BASICS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_OBJECTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_OBJECTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_TOWNS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_TOWNS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_HERO_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_HERO_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_COMBAT_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_COMBAT_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_QUESTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_QUESTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_STORY_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_STORY_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BOOKS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BOOKS_DESC) {this+148=0} inventory.GetAllItems([]) "
     "IsBook(31) IsBook(32) IsBook(33) GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST.InitialiseOffsets(3) GetDescription(31) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(31)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(31) "
     "UI_ITEM_MODEL_TEMPLATE_NEW.SetMeshIndex(531) GetStartingRightHandedSet(31) UI_ITEM_MODEL_TEMPLATE_NEW.SetOrientation(out) facing 31 32 33 34 35 36 "
     "GetDescription(31).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(31) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.SetValue('GetDetails(31)',1,1) GetDescription(31).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW) GetEngineGraphic(31) "
     "GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) UI_TEXT_ITEM_NAME_TEMPLATE_NEW.SetValue('GetDescription(31)',1,1) "
     "GetDescription(31).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW*2) GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE.GetType() "
     "GetEngineGraphic(31) UI_ITEM_SPRITE_TEMPLATE.SetGraphicIndex(931) GetDescription(31).AddChild(UI_ITEM_SPRITE_TEMPLATE*1) UI_ITEM_SPRITE_TEMPLATE.end(1) "
     "UI_TEXT_ITEM_NAME_TEMPLATE_NEW.end(1) UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(31)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.end(1) "
     "UI_ITEM_MODEL_TEMPLATE_NEW.end(1) GetDescription(31).end(1) GetDescription(32) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(32)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#2.SetMeshIndex(532) GetStartingRightHandedSet(32) UI_ITEM_MODEL_TEMPLATE_NEW#2.SetOrientation(out) facing 32 33 34 35 36 37 "
     "def32.Part('CAppearanceDef') GetPDefFromGlobalIndex(132) def132+34.GetAnim('DEFAULT',0,out) UI_ITEM_MODEL_TEMPLATE_NEW#2.SetAnimationIndex(444) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#2.SetMeshType(4) GetDescription(32).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#2*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(32) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.SetValue('GetDetails(32)',1,1) "
     "GetDescription(32).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2*2) the screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2) GetEngineGraphic(32) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.SetValue('GetDescription(32)',1,1) "
     "GetDescription(32).AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW*2) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(32)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.end(1) UI_ITEM_MODEL_TEMPLATE_NEW#2.end(1) "
     "GetDescription(32).end(1) GetDescription(33) GetInstance.CreateMenuEntryComponent('GetDescription(33)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(33) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#3.SetMeshIndex(533) GetStartingRightHandedSet(33) UI_ITEM_MODEL_TEMPLATE_NEW#3.SetOrientation(out) facing 33 34 35 36 37 38 "
     "GetDescription(33).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#3*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(33) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3.SetValue('GetDetails(33)',1,1) GetDescription(33).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3) GetEngineGraphic(33) "
     "GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2.SetValue('GetDescription(33)',1,1) "
     "GetDescription(33).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2*2) GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE#2.GetType() "
     "GetEngineGraphic(33) UI_ITEM_SPRITE_TEMPLATE#2.SetGraphicIndex(933) GetDescription(33).AddChild(UI_ITEM_SPRITE_TEMPLATE#2*1) UI_ITEM_SPRITE_TEMPLATE#2.end(1) "
     "UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2.end(1) UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(33)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3.end(1) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#3.end(1) GetDescription(33).end(1) GetInstance.CreateComponent('UI_BOOKS_CATEGORIES_TITLE',0) "
     "UI_SUB_LIST.AddNonScrollingChild(UI_BOOKS_CATEGORIES_TITLE*1) GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST.AddNonScrollingChild(UI_BACK_FOR_LIST*1) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') UI_MENU_ENTRY_LOGBOOK_BOOKS.AddChild(UI_SUB_LIST*1) UI_BACK_FOR_LIST.end(1) "
     "UI_BOOKS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST#2.InitialiseOffsets(1) "
     "GetInstance.CreateComponent('UI_BASICS_CATEGORIES_TITLE',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BASICS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BACK_FOR_LIST#2*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST*1) {this+148=1} "
     "UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST.end(1) UI_BACK_FOR_LIST#2.end(1) UI_BASICS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#3.InitialiseOffsets(2) GetInstance.CreateComponent('UI_OBJECTS_CATEGORIES_TITLE',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_OBJECTS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_BACK_FOR_LIST#3*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST*1) {this+148=2} "
     "UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST.end(1) UI_BACK_FOR_LIST#3.end(1) UI_OBJECTS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#4.InitialiseOffsets(1) GetInstance.CreateComponent('UI_TOWNS_CATEGORIES_TITLE',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_TOWNS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_BACK_FOR_LIST#4*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST*1) {this+148=3} "
     "UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST.end(1) UI_BACK_FOR_LIST#4.end(1) UI_TOWNS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#5.InitialiseOffsets(2) GetInstance.CreateComponent('UI_HERO_CATEGORIES_TITLE',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_HERO_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_BACK_FOR_LIST#5*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_HERO_FOR_LIST',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_HERO_FOR_LIST*1) {this+148=4} "
     "UI_RING_PIC_LOGBOOK_HERO_FOR_LIST.end(1) UI_BACK_FOR_LIST#5.end(1) UI_HERO_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#6.InitialiseOffsets(3) GetInstance.CreateComponent('UI_COMBAT_CATEGORIES_TITLE',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_COMBAT_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_BACK_FOR_LIST#6*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST*1) {this+148=5} "
     "UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST.end(1) UI_BACK_FOR_LIST#6.end(1) UI_COMBAT_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#7.InitialiseOffsets(1) GetInstance.CreateComponent('UI_QUESTS_CATEGORIES_TITLE',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_QUESTS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_BACK_FOR_LIST#7*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST*1) {this+148=6} "
     "UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST.end(1) UI_BACK_FOR_LIST#7.end(1) UI_QUESTS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#8.InitialiseOffsets(2) GetInstance.CreateComponent('UI_STORY_CATEGORIES_TITLE',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_STORY_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_BACK_FOR_LIST#8*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_STORY_FOR_LIST',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_STORY_FOR_LIST*1) {this+148=7} "
     "UI_RING_PIC_LOGBOOK_STORY_FOR_LIST.end(1) UI_BACK_FOR_LIST#8.end(1) UI_STORY_CATEGORIES_TITLE.end(1) UI_SUB_LIST#7.SetDefaultChild(0) "
     "GetInstance.CreateMenuEntryComponent('short 0.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4.SetValue('text 0.0',1,1) short 0.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2.SetValue('name 0.0',1,1) short "
     "0.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2*2) UI_SUB_LIST#7.AddScrollingChildAndSetOffsets(short 0.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4.end(1) short 0.0.end(1) UI_SUB_LIST#8.SetDefaultChild(1) GetInstance.CreateMenuEntryComponent('short "
     "1.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5.SetValue('text 1.0',1,1) short "
     "1.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#3.SetValue('name 1.0',1,1) short 1.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#3*2) UI_SUB_LIST#8.AddScrollingChildAndSetOffsets(short "
     "1.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#3.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5.end(1) short 1.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "1.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6.SetValue('text 1.1',1,1) short "
     "1.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#4.SetValue('name 1.1',1,1) short 1.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#4*2) UI_SUB_LIST#8.AddScrollingChildAndSetOffsets(short "
     "1.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#4.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6.end(1) short 1.1.end(1) UI_SUB_LIST#2.SetDefaultChild(0) "
     "GetInstance.CreateMenuEntryComponent('short 3.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7.SetValue('text 3.0',1,1) short 3.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#5.SetValue('name 3.0',1,1) short "
     "3.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#5*2) UI_SUB_LIST#2.AddScrollingChildAndSetOffsets(short 3.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#5.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7.end(1) short 3.0.end(1) UI_SUB_LIST#3.SetDefaultChild(1) GetInstance.CreateMenuEntryComponent('short "
     "4.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8.SetValue('text 4.0',1,1) short "
     "4.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#6.SetValue('name 4.0',1,1) short 4.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#6*2) UI_SUB_LIST#3.AddScrollingChildAndSetOffsets(short "
     "4.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#6.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8.end(1) short 4.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "4.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9.SetValue('text 4.1',1,1) short "
     "4.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#7.SetValue('name 4.1',1,1) short 4.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#7*2) UI_SUB_LIST#3.AddScrollingChildAndSetOffsets(short "
     "4.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#7.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9.end(1) short 4.1.end(1) UI_SUB_LIST#4.SetDefaultChild(0) "
     "GetInstance.CreateMenuEntryComponent('short 5.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10.SetValue('text 5.0',1,1) short 5.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#8.SetValue('name 5.0',1,1) short "
     "5.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#8*2) UI_SUB_LIST#4.AddScrollingChildAndSetOffsets(short 5.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#8.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10.end(1) short 5.0.end(1) UI_SUB_LIST#5.SetDefaultChild(1) GetInstance.CreateMenuEntryComponent('short "
     "6.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11.SetValue('text 6.0',1,1) short "
     "6.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#9.SetValue('name 6.0',1,1) short 6.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#9*2) UI_SUB_LIST#5.AddScrollingChildAndSetOffsets(short "
     "6.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#9.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11.end(1) short 6.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "6.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12.SetValue('text 6.1',1,1) short "
     "6.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#10.SetValue('name 6.1',1,1) short 6.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#10*2) "
     "UI_SUB_LIST#5.AddScrollingChildAndSetOffsets(short 6.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#10.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12.end(1) short 6.1.end(1) "
     "UI_SUB_LIST#6.SetDefaultChild(2) GetInstance.CreateMenuEntryComponent('short 7.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13.SetValue('text 7.0',1,1) short 7.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#11.SetValue('name 7.0',1,1) short "
     "7.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#11*2) UI_SUB_LIST#6.AddScrollingChildAndSetOffsets(short 7.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#11.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13.end(1) short 7.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "7.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14.SetValue('text 7.1',1,1) short "
     "7.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#12.SetValue('name 7.1',1,1) short 7.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#12*2) "
     "UI_SUB_LIST#6.AddScrollingChildAndSetOffsets(short 7.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#12.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14.end(1) short 7.1.end(1) "
     "GetInstance.CreateMenuEntryComponent('short 7.2',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15.SetValue('text 7.2',1,1) short 7.2.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#13.SetValue('name 7.2',1,1) short "
     "7.2.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#13*2) UI_SUB_LIST#6.AddScrollingChildAndSetOffsets(short 7.2*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#13.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15.end(1) short 7.2.end(1) GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#7*1) UI_SUB_LIST#7.end(1) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#8*1) UI_SUB_LIST#8.end(1) GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#2*1) UI_SUB_LIST#2.end(1) GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#3*1) UI_SUB_LIST#3.end(1) GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#4*1) UI_SUB_LIST#4.end(1) GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#5*1) UI_SUB_LIST#5.end(1) GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#6*1) UI_SUB_LIST#6.end(1) UI_SUB_LIST.end(1) = UI_LOGBOOK_CATEGORIES categories(7) 0:UI_SUB_LIST#7 "
     "1:UI_SUB_LIST#8 3:UI_SUB_LIST#2 4:UI_SUB_LIST#3 5:UI_SUB_LIST#4 6:UI_SUB_LIST#5 7:UI_SUB_LIST#6 ", { "def31@2779 def132@3450 def32@4270 def33@5820 ", "def31@1591 def32@3111 def132@3319 def132@3319 def33@4604 " } }, // entries of all kinds and two books, the second with a model that moves and without a picture
    { "IsBook=0;kind3=2", 0, "entries of players.GetMainPlayer's+108 GetInstance.CreateComponent('UI_LOGBOOK_CATEGORIES',0) UI_LOGBOOK_CATEGORIES.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BASICS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BASICS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_OBJECTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_OBJECTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_TOWNS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_TOWNS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_HERO_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_HERO_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_COMBAT_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_COMBAT_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_QUESTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_QUESTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_STORY_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_STORY_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BOOKS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BOOKS_DESC) inventory.GetAllItems([]) IsBook(31) "
     "IsBook(32) IsBook(33) UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') UI_MENU_ENTRY_LOGBOOK_BOOKS.MakeUnavailable() "
     "UI_MENU_ENTRY_LOGBOOK_BOOKS.FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST.InitialiseOffsets(0) GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST#2.InitialiseOffsets(2) "
     "GetInstance.CreateComponent('UI_BASICS_CATEGORIES_TITLE',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BASICS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BACK_FOR_LIST*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST*1) {this+148=1} "
     "UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST.end(1) UI_BACK_FOR_LIST.end(1) UI_BASICS_CATEGORIES_TITLE.end(1) UI_SUB_LIST#2.SetDefaultChild(1) "
     "GetInstance.CreateMenuEntryComponent('short 3.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.SetValue('text 3.0',1,1) short 3.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.SetValue('name 3.0',1,1) short "
     "3.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW*2) UI_SUB_LIST#2.AddScrollingChildAndSetOffsets(short 3.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.end(1) short 3.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "3.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.SetValue('text 3.1',1,1) short "
     "3.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2.SetValue('name 3.1',1,1) short 3.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2*2) UI_SUB_LIST#2.AddScrollingChildAndSetOffsets(short "
     "3.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.end(1) short 3.1.end(1) GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "UI_SELECTION_ARROW_RIGHT.SetDeletion(1) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#2*1) UI_SUB_LIST#2.end(1) "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) UI_SUB_LIST.end(1) = "
     "UI_LOGBOOK_CATEGORIES categories(1) 3:UI_SUB_LIST#2 ", { "", "" } }, // no book, entries of one kind
    { "IsBook=1,0;UI_LOGBOOK_HERO_DESC=0;UI_LOGBOOK_BOOKS_DESC=0", 0, "entries of players.GetMainPlayer's+108 GetInstance.CreateComponent('UI_LOGBOOK_CATEGORIES',0) UI_LOGBOOK_CATEGORIES.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BASICS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BASICS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_OBJECTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_OBJECTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_TOWNS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_TOWNS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_HERO_DESC') UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_COMBAT_DESC') "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_COMBAT_DESC) UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_QUESTS_DESC') "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_QUESTS_DESC) UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_STORY_DESC') "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_STORY_DESC) UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BOOKS_DESC') inventory.GetAllItems([]) IsBook(31) "
     "IsBook(32) IsBook(33) GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST.InitialiseOffsets(1) GetDescription(31) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(31)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(31) "
     "UI_ITEM_MODEL_TEMPLATE_NEW.SetMeshIndex(531) GetStartingRightHandedSet(31) UI_ITEM_MODEL_TEMPLATE_NEW.SetOrientation(out) facing 31 32 33 34 35 36 "
     "GetDescription(31).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(31) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.SetValue('GetDetails(31)',1,1) GetDescription(31).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW) GetEngineGraphic(31) "
     "GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) UI_TEXT_ITEM_NAME_TEMPLATE_NEW.SetValue('GetDescription(31)',1,1) "
     "GetDescription(31).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW*2) GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE.GetType() "
     "GetDescription(31).AddChild(UI_ITEM_SPRITE_TEMPLATE*1) UI_ITEM_SPRITE_TEMPLATE.end(1) UI_TEXT_ITEM_NAME_TEMPLATE_NEW.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(31)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.end(1) UI_ITEM_MODEL_TEMPLATE_NEW.end(1) "
     "GetDescription(31).end(1) GetInstance.CreateComponent('UI_BOOKS_CATEGORIES_TITLE',0) UI_SUB_LIST.AddNonScrollingChild(UI_BOOKS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST.AddNonScrollingChild(UI_BACK_FOR_LIST*1) UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') "
     "UI_MENU_ENTRY_LOGBOOK_BOOKS.AddChild(UI_SUB_LIST*1) UI_BACK_FOR_LIST.end(1) UI_BOOKS_CATEGORIES_TITLE.end(1) GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "UI_SELECTION_ARROW_RIGHT.SetDeletion(1) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) UI_SUB_LIST.end(1) = "
     "UI_LOGBOOK_CATEGORIES categories(0) ", { "def31@2565 ", "def31@1443 " } }, // one book, no entries, two texts are missing
    { "IsBook=0;UI_SELECTION_ARROW_RIGHT=0;kind1=1", 0, "entries of players.GetMainPlayer's+108 GetInstance.CreateComponent('UI_LOGBOOK_CATEGORIES',0) UI_LOGBOOK_CATEGORIES.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BASICS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BASICS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_OBJECTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_OBJECTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_TOWNS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_TOWNS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_HERO_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_HERO_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_COMBAT_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_COMBAT_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_QUESTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_QUESTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_STORY_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_STORY_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BOOKS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BOOKS_DESC) inventory.GetAllItems([]) IsBook(31) "
     "IsBook(32) IsBook(33) UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') UI_MENU_ENTRY_LOGBOOK_BOOKS.MakeUnavailable() "
     "UI_MENU_ENTRY_LOGBOOK_BOOKS.FindChild('UI_SELECTION_ARROW_RIGHT') GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST.InitialiseOffsets(0) "
     "GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST#2.InitialiseOffsets(1) GetInstance.CreateComponent('UI_STORY_CATEGORIES_TITLE',0) "
     "UI_SUB_LIST#2.AddNonScrollingChild(UI_STORY_CATEGORIES_TITLE*1) GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BACK_FOR_LIST*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_STORY_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_STORY_FOR_LIST*1) {this+148=1} "
     "UI_RING_PIC_LOGBOOK_STORY_FOR_LIST.end(1) UI_BACK_FOR_LIST.end(1) UI_STORY_CATEGORIES_TITLE.end(1) UI_SUB_LIST#2.SetDefaultChild(0) "
     "GetInstance.CreateMenuEntryComponent('short 1.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.SetValue('text 1.0',1,1) short 1.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.SetValue('name 1.0',1,1) short "
     "1.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW*2) UI_SUB_LIST#2.AddScrollingChildAndSetOffsets(short 1.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.end(1) short 1.0.end(1) GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#2*1) UI_SUB_LIST#2.end(1) "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SUB_LIST.end(1) = UI_LOGBOOK_CATEGORIES categories(1) 1:UI_SUB_LIST#2 ", { "", "" } }, // nothing has an arrow
    { "IsBook=1;UI_SCROLLING_VIEWPORT_TEXT_AREA=0;UI_MENU_ENTRY_LOGBOOK_BOOKS=0;GetType=1", 0, "entries of players.GetMainPlayer's+108 GetInstance.CreateComponent('UI_LOGBOOK_CATEGORIES',0) UI_LOGBOOK_CATEGORIES.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "inventory.GetAllItems([]) IsBook(31) IsBook(32) IsBook(33) GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST.InitialiseOffsets(3) GetDescription(31) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(31)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(31) "
     "UI_ITEM_MODEL_TEMPLATE_NEW.SetMeshIndex(531) GetStartingRightHandedSet(31) UI_ITEM_MODEL_TEMPLATE_NEW.SetOrientation(out) facing 31 32 33 34 35 36 "
     "GetDescription(31).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(31) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.SetValue('GetDetails(31)',1,1) GetDescription(31).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') GetEngineGraphic(31) GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_ITEM_NAME_TEMPLATE_NEW.SetValue('GetDescription(31)',1,1) GetDescription(31).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW*2) "
     "GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE.GetType() GetDescription(31).AddChild(UI_ITEM_SPRITE_TEMPLATE*1) "
     "UI_ITEM_SPRITE_TEMPLATE.end(1) UI_TEXT_ITEM_NAME_TEMPLATE_NEW.end(1) UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(31)*1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.end(1) UI_ITEM_MODEL_TEMPLATE_NEW.end(1) GetDescription(31).end(1) GetDescription(32) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(32)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#2.SetMeshIndex(532) GetStartingRightHandedSet(32) UI_ITEM_MODEL_TEMPLATE_NEW#2.SetOrientation(out) facing 32 33 34 35 36 37 "
     "def32.Part('CAppearanceDef') GetPDefFromGlobalIndex(132) def132+34.GetAnim('DEFAULT',0,out) UI_ITEM_MODEL_TEMPLATE_NEW#2.SetAnimationIndex(444) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#2.SetMeshType(4) GetDescription(32).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#2*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(32) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.SetValue('GetDetails(32)',1,1) "
     "GetDescription(32).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2*2) the screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') GetEngineGraphic(32) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.SetValue('GetDescription(32)',1,1) "
     "GetDescription(32).AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW*2) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(32)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.end(1) UI_ITEM_MODEL_TEMPLATE_NEW#2.end(1) "
     "GetDescription(32).end(1) GetDescription(33) GetInstance.CreateMenuEntryComponent('GetDescription(33)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(33) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#3.SetMeshIndex(533) GetStartingRightHandedSet(33) UI_ITEM_MODEL_TEMPLATE_NEW#3.SetOrientation(out) facing 33 34 35 36 37 38 "
     "GetDescription(33).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#3*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(33) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3.SetValue('GetDetails(33)',1,1) GetDescription(33).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') GetEngineGraphic(33) GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2.SetValue('GetDescription(33)',1,1) GetDescription(33).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2*2) "
     "GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE#2.GetType() GetDescription(33).AddChild(UI_ITEM_SPRITE_TEMPLATE#2*1) "
     "UI_ITEM_SPRITE_TEMPLATE#2.end(1) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2.end(1) UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(33)*1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3.end(1) UI_ITEM_MODEL_TEMPLATE_NEW#3.end(1) GetDescription(33).end(1) "
     "GetInstance.CreateComponent('UI_BOOKS_CATEGORIES_TITLE',0) UI_SUB_LIST.AddNonScrollingChild(UI_BOOKS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST.AddNonScrollingChild(UI_BACK_FOR_LIST*1) UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') "
     "UI_BACK_FOR_LIST.end(1) UI_BOOKS_CATEGORIES_TITLE.end(1) GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "UI_SELECTION_ARROW_RIGHT.SetDeletion(1) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) UI_SUB_LIST.end(1) = "
     "UI_LOGBOOK_CATEGORIES categories(0) ", { "def31@1605 def132@2276 def32@3007 def33@4400 ", "def31@570 def32@1937 def132@2145 def132@2145 def33@3341 " } }, // three books, no window, no entry for the books
    { "IsBook=1;items=5", 0, "entries of players.GetMainPlayer's+108 GetInstance.CreateComponent('UI_LOGBOOK_CATEGORIES',0) UI_LOGBOOK_CATEGORIES.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BASICS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BASICS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_OBJECTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_OBJECTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_TOWNS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_TOWNS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_HERO_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_HERO_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_COMBAT_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_COMBAT_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_QUESTS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_QUESTS_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_STORY_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_STORY_DESC) "
     "UI_LOGBOOK_CATEGORIES.FindChild('UI_LOGBOOK_BOOKS_DESC') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_LOGBOOK_BOOKS_DESC) inventory.GetAllItems([]) IsBook(31) "
     "IsBook(32) IsBook(33) IsBook(34) IsBook(35) GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST.InitialiseOffsets(5) GetDescription(31) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(31)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(31) "
     "UI_ITEM_MODEL_TEMPLATE_NEW.SetMeshIndex(531) GetStartingRightHandedSet(31) UI_ITEM_MODEL_TEMPLATE_NEW.SetOrientation(out) facing 31 32 33 34 35 36 "
     "GetDescription(31).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(31) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.SetValue('GetDetails(31)',1,1) GetDescription(31).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW) GetEngineGraphic(31) "
     "GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) UI_TEXT_ITEM_NAME_TEMPLATE_NEW.SetValue('GetDescription(31)',1,1) "
     "GetDescription(31).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW*2) GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE.GetType() "
     "GetDescription(31).AddChild(UI_ITEM_SPRITE_TEMPLATE*1) UI_ITEM_SPRITE_TEMPLATE.end(1) UI_TEXT_ITEM_NAME_TEMPLATE_NEW.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(31)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.end(1) UI_ITEM_MODEL_TEMPLATE_NEW.end(1) "
     "GetDescription(31).end(1) GetDescription(32) GetInstance.CreateMenuEntryComponent('GetDescription(32)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(32) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#2.SetMeshIndex(532) GetStartingRightHandedSet(32) UI_ITEM_MODEL_TEMPLATE_NEW#2.SetOrientation(out) facing 32 33 34 35 36 37 "
     "def32.Part('CAppearanceDef') GetPDefFromGlobalIndex(132) def132+34.GetAnim('DEFAULT',0,out) UI_ITEM_MODEL_TEMPLATE_NEW#2.SetAnimationIndex(444) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#2.SetMeshType(4) GetDescription(32).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#2*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(32) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.SetValue('GetDetails(32)',1,1) "
     "GetDescription(32).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2*2) the screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2) GetEngineGraphic(32) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.SetValue('GetDescription(32)',1,1) "
     "GetDescription(32).AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW*2) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(32)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#2.end(1) UI_ITEM_MODEL_TEMPLATE_NEW#2.end(1) "
     "GetDescription(32).end(1) GetDescription(33) GetInstance.CreateMenuEntryComponent('GetDescription(33)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(33) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#3.SetMeshIndex(533) GetStartingRightHandedSet(33) UI_ITEM_MODEL_TEMPLATE_NEW#3.SetOrientation(out) facing 33 34 35 36 37 38 "
     "GetDescription(33).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#3*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(33) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3.SetValue('GetDetails(33)',1,1) GetDescription(33).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3) GetEngineGraphic(33) "
     "GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2.SetValue('GetDescription(33)',1,1) "
     "GetDescription(33).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2*2) GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE#2.GetType() "
     "GetDescription(33).AddChild(UI_ITEM_SPRITE_TEMPLATE#2*1) UI_ITEM_SPRITE_TEMPLATE#2.end(1) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#2.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(33)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#3.end(1) UI_ITEM_MODEL_TEMPLATE_NEW#3.end(1) "
     "GetDescription(33).end(1) GetDescription(34) GetInstance.CreateMenuEntryComponent('GetDescription(34)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(34) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#4.SetMeshIndex(534) GetStartingRightHandedSet(34) UI_ITEM_MODEL_TEMPLATE_NEW#4.SetOrientation(out) facing 34 35 36 37 38 39 "
     "GetDescription(34).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#4*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(34) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4.SetValue('GetDetails(34)',1,1) GetDescription(34).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4) GetEngineGraphic(34) "
     "GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#3.SetValue('GetDescription(34)',1,1) "
     "GetDescription(34).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW#3*2) GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE#3.GetType() "
     "GetDescription(34).AddChild(UI_ITEM_SPRITE_TEMPLATE#3*1) UI_ITEM_SPRITE_TEMPLATE#3.end(1) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#3.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(34)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4.end(1) UI_ITEM_MODEL_TEMPLATE_NEW#4.end(1) "
     "GetDescription(34).end(1) GetDescription(35) GetInstance.CreateMenuEntryComponent('GetDescription(35)',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_ITEM_MODEL_TEMPLATE_NEW',0) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(35) "
     "UI_ITEM_MODEL_TEMPLATE_NEW#5.SetMeshIndex(535) GetStartingRightHandedSet(35) UI_ITEM_MODEL_TEMPLATE_NEW#5.SetOrientation(out) facing 35 36 37 38 39 40 "
     "GetDescription(35).AddChild(UI_ITEM_MODEL_TEMPLATE_NEW#5*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) GetDetails(35) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5.SetValue('GetDetails(35)',1,1) GetDescription(35).AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5*2) the "
     "screen.FindChild('UI_SCROLLING_VIEWPORT_TEXT_AREA') UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5) GetEngineGraphic(35) "
     "GetInstance.CreateComponent('UI_TEXT_ITEM_NAME_TEMPLATE_NEW',0) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#4.SetValue('GetDescription(35)',1,1) "
     "GetDescription(35).AddChild(UI_TEXT_ITEM_NAME_TEMPLATE_NEW#4*2) GetInstance.CreateComponent('UI_ITEM_SPRITE_TEMPLATE',0) UI_ITEM_SPRITE_TEMPLATE#4.GetType() "
     "GetDescription(35).AddChild(UI_ITEM_SPRITE_TEMPLATE#4*1) UI_ITEM_SPRITE_TEMPLATE#4.end(1) UI_TEXT_ITEM_NAME_TEMPLATE_NEW#4.end(1) "
     "UI_SUB_LIST.AddScrollingChildAndSetOffsets(GetDescription(35)*1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5.end(1) UI_ITEM_MODEL_TEMPLATE_NEW#5.end(1) "
     "GetDescription(35).end(1) GetInstance.CreateComponent('UI_BOOKS_CATEGORIES_TITLE',0) UI_SUB_LIST.AddNonScrollingChild(UI_BOOKS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST.AddNonScrollingChild(UI_BACK_FOR_LIST*1) UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') "
     "UI_MENU_ENTRY_LOGBOOK_BOOKS.AddChild(UI_SUB_LIST*1) UI_BACK_FOR_LIST.end(1) UI_BOOKS_CATEGORIES_TITLE.end(1) GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "UI_SELECTION_ARROW_RIGHT.SetDeletion(1) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES) GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) UI_SUB_LIST.end(1) = "
     "UI_LOGBOOK_CATEGORIES categories(0) ", { "def31@2722 def132@3393 def32@4213 def33@5695 def34@7177 def35@8659 ", "def31@1600 def32@3054 def132@3262 def132@3262 def33@4547 def34@6029 def35@7511 " } }, // five books: the third and the fifth need a larger list of numbers
};
// The same cases when one call of new finds no memory: { case, number of the call, characters that stay at the start and at the end of the log, what stands between them }.
struct Lack { int at, call, head, tail; const char* log; };
static const Lack g_lacks[] = {
    { 0, 1, 6217, 158, ") UI_BACK_FOR_LIST.end(1) UI_BOOKS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) UI_SUB_LIST#2.InitialiseOffsets(1) "
     "GetInstance.CreateComponent('UI_BASICS_CATEGORIES_TITLE',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BASICS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BACK_FOR_LIST#2*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST*1) {this+148=1} "
     "UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST.end(1) UI_BACK_FOR_LIST#2.end(1) UI_BASICS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#3.InitialiseOffsets(2) GetInstance.CreateComponent('UI_OBJECTS_CATEGORIES_TITLE',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_OBJECTS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_BACK_FOR_LIST#3*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST*1) {this+148=2} "
     "UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST.end(1) UI_BACK_FOR_LIST#3.end(1) UI_OBJECTS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#4.InitialiseOffsets(1) GetInstance.CreateComponent('UI_TOWNS_CATEGORIES_TITLE',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_TOWNS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_BACK_FOR_LIST#4*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST*1) {this+148=3} "
     "UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST.end(1) UI_BACK_FOR_LIST#4.end(1) UI_TOWNS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#5.InitialiseOffsets(2) GetInstance.CreateComponent('UI_HERO_CATEGORIES_TITLE',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_HERO_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_BACK_FOR_LIST#5*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_HERO_FOR_LIST',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_HERO_FOR_LIST*1) {this+148=4} "
     "UI_RING_PIC_LOGBOOK_HERO_FOR_LIST.end(1) UI_BACK_FOR_LIST#5.end(1) UI_HERO_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#6.InitialiseOffsets(3) GetInstance.CreateComponent('UI_COMBAT_CATEGORIES_TITLE',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_COMBAT_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_BACK_FOR_LIST#6*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST*1) {this+148=5} "
     "UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST.end(1) UI_BACK_FOR_LIST#6.end(1) UI_COMBAT_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#7.InitialiseOffsets(1) GetInstance.CreateComponent('UI_QUESTS_CATEGORIES_TITLE',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_QUESTS_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_BACK_FOR_LIST#7*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST*1) {this+148=6} "
     "UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST.end(1) UI_BACK_FOR_LIST#7.end(1) UI_QUESTS_CATEGORIES_TITLE.end(1) GetInstance.CreateComponent('UI_SUB_LIST',0) "
     "UI_SUB_LIST#8.InitialiseOffsets(2) GetInstance.CreateComponent('UI_STORY_CATEGORIES_TITLE',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_STORY_CATEGORIES_TITLE*1) "
     "GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_BACK_FOR_LIST#8*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_STORY_FOR_LIST',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_STORY_FOR_LIST*1) {this+148=7} "
     "UI_RING_PIC_LOGBOOK_STORY_FOR_LIST.end(1) UI_BACK_FOR_LIST#8.end(1) UI_STORY_CATEGORIES_TITLE.end(1) UI_SUB_LIST#7.SetDefaultChild(0) "
     "GetInstance.CreateMenuEntryComponent('short 0.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4.SetValue('text 0.0',1,1) short 0.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2.SetValue('name 0.0',1,1) short "
     "0.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2*2) UI_SUB_LIST#7.AddScrollingChildAndSetOffsets(short 0.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4.end(1) short 0.0.end(1) UI_SUB_LIST#8.SetDefaultChild(1) GetInstance.CreateMenuEntryComponent('short "
     "1.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5.SetValue('text 1.0',1,1) short "
     "1.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#3.SetValue('name 1.0',1,1) short 1.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#3*2) UI_SUB_LIST#8.AddScrollingChildAndSetOffsets(short "
     "1.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#3.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#5.end(1) short 1.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "1.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6.SetValue('text 1.1',1,1) short "
     "1.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#4.SetValue('name 1.1',1,1) short 1.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#4*2) UI_SUB_LIST#8.AddScrollingChildAndSetOffsets(short "
     "1.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#4.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#6.end(1) short 1.1.end(1) UI_SUB_LIST#2.SetDefaultChild(0) "
     "GetInstance.CreateMenuEntryComponent('short 3.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7.SetValue('text 3.0',1,1) short 3.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#5.SetValue('name 3.0',1,1) short "
     "3.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#5*2) UI_SUB_LIST#2.AddScrollingChildAndSetOffsets(short 3.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#5.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#7.end(1) short 3.0.end(1) UI_SUB_LIST#3.SetDefaultChild(1) GetInstance.CreateMenuEntryComponent('short "
     "4.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8.SetValue('text 4.0',1,1) short "
     "4.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#6.SetValue('name 4.0',1,1) short 4.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#6*2) UI_SUB_LIST#3.AddScrollingChildAndSetOffsets(short "
     "4.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#6.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#8.end(1) short 4.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "4.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9.SetValue('text 4.1',1,1) short "
     "4.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#7.SetValue('name 4.1',1,1) short 4.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#7*2) UI_SUB_LIST#3.AddScrollingChildAndSetOffsets(short "
     "4.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#7.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#9.end(1) short 4.1.end(1) UI_SUB_LIST#4.SetDefaultChild(0) "
     "GetInstance.CreateMenuEntryComponent('short 5.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10.SetValue('text 5.0',1,1) short 5.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#8.SetValue('name 5.0',1,1) short "
     "5.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#8*2) UI_SUB_LIST#4.AddScrollingChildAndSetOffsets(short 5.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#8.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#10.end(1) short 5.0.end(1) UI_SUB_LIST#5.SetDefaultChild(1) GetInstance.CreateMenuEntryComponent('short "
     "6.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11.SetValue('text 6.0',1,1) short "
     "6.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#9.SetValue('name 6.0',1,1) short 6.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#9*2) UI_SUB_LIST#5.AddScrollingChildAndSetOffsets(short "
     "6.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#9.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#11.end(1) short 6.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "6.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12.SetValue('text 6.1',1,1) short "
     "6.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#10.SetValue('name 6.1',1,1) short 6.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#10*2) "
     "UI_SUB_LIST#5.AddScrollingChildAndSetOffsets(short 6.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#10.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#12.end(1) short 6.1.end(1) "
     "UI_SUB_LIST#6.SetDefaultChild(2) GetInstance.CreateMenuEntryComponent('short 7.0',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13.SetValue('text 7.0',1,1) short 7.0.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#11.SetValue('name 7.0',1,1) short "
     "7.0.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#11*2) UI_SUB_LIST#6.AddScrollingChildAndSetOffsets(short 7.0*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#11.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#13.end(1) short 7.0.end(1) GetInstance.CreateMenuEntryComponent('short "
     "7.1',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) "
     "UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14.SetValue('text 7.1',1,1) short "
     "7.1.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14*2) GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) "
     "UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#12.SetValue('name 7.1',1,1) short 7.1.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#12*2) "
     "UI_SUB_LIST#6.AddScrollingChildAndSetOffsets(short 7.1*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#12.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#14.end(1) short 7.1.end(1) "
     "GetInstance.CreateMenuEntryComponent('short 7.2',0,1,'UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW',0) UI_SCROLLING_VIEWPORT_TEXT_AREA.AddFakeChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15.SetValue('text 7.2',1,1) short 7.2.AddChild(UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15*2) "
     "GetInstance.CreateComponent('UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW',0) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#13.SetValue('name 7.2',1,1) short "
     "7.2.AddChild(UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#13*2) UI_SUB_LIST#6.AddScrollingChildAndSetOffsets(short 7.2*1) UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#13.end(1) "
     "UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#15.end(1) short 7.2.end(1) GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(0,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#7*1) UI_SUB_LIST#7.end(1) GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(1,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#8*1) UI_SUB_LIST#8.end(1) GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(3,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#2*1) UI_SUB_LIST#2.end(1) GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(4,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#3*1) UI_SUB_LIST#3.end(1) GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(5,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#4*1) UI_SUB_LIST#4.end(1) GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(6,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#5*1) UI_SUB_LIST#5.end(1) GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES) "
     "GetMenuEntryFromCategory(7,UI_LOGBOOK_CATEGORIES).AddChild(UI_SUB_LIST#6*1) UI_SUB_LIST#6" },
    { 0, 2, 2727, 18095, ") UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW.end(1) UI_ITEM_MODEL_TEMPLATE_NEW" },
    { 0, 6, 2593, 18300, "" },
    { 0, 16, 5999, 14656, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST.AddNonScrollingChild(UI_BACK_FOR_LIST*1) UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') "
     "UI_MENU_ENTRY_LOGBOOK_BOOKS.AddChild(UI_SUB_LIST*1) UI_BACK_FOR_LIST" },
    { 0, 17, 6102, 14684, ") UI_LOGBOOK_CATEGORIES.FindChild('UI_MENU_ENTRY_LOGBOOK_BOOKS') UI_MENU_ENTRY_LOGBOOK_BOOKS.AddChild(UI_SUB_LIST*" },
    { 0, 18, 6479, 14085, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_BACK_FOR_LIST#2*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST*1) {this+148=1} "
     "UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST.end(1) UI_BACK_FOR_LIST#2" },
    { 0, 19, 6586, 14119, ") GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST',0) UI_SUB_LIST#2.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST*1) {this+148=1} "
     "UI_RING_PIC_LOGBOOK_BASICS_FOR_LIST" },
    { 0, 20, 6729, 14138, ") {this+148=1}" },
    { 0, 21, 7052, 13508, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_BACK_FOR_LIST#3*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST*1) {this+148=2} "
     "UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST.end(1) UI_BACK_FOR_LIST#3" },
    { 0, 22, 7159, 13543, ") GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST',0) UI_SUB_LIST#3.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST*1) {this+148=2} "
     "UI_RING_PIC_LOGBOOK_OBJECTS_FOR_LIST" },
    { 0, 23, 7304, 13562, ") {this+148=2}" },
    { 0, 24, 7625, 12943, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_BACK_FOR_LIST#4*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST*1) {this+148=3} "
     "UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST.end(1) UI_BACK_FOR_LIST#4" },
    { 0, 25, 7732, 12976, ") GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST',0) UI_SUB_LIST#4.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST*1) {this+148=3} "
     "UI_RING_PIC_LOGBOOK_TOWNS_FOR_LIST" },
    { 0, 26, 7873, 12995, ") {this+148=3}" },
    { 0, 27, 8188, 12384, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_BACK_FOR_LIST#5*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_HERO_FOR_LIST',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_HERO_FOR_LIST*1) {this+148=4} "
     "UI_RING_PIC_LOGBOOK_HERO_FOR_LIST.end(1) UI_BACK_FOR_LIST#5" },
    { 0, 28, 8295, 12416, ") GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_HERO_FOR_LIST',0) UI_SUB_LIST#5.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_HERO_FOR_LIST*1) {this+148=4} "
     "UI_RING_PIC_LOGBOOK_HERO_FOR_LIST" },
    { 0, 29, 8434, 12435, ") {this+148=4}" },
    { 0, 30, 8751, 11813, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_BACK_FOR_LIST#6*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST*1) {this+148=5} "
     "UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST.end(1) UI_BACK_FOR_LIST#6" },
    { 0, 31, 8858, 11847, ") GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST',0) UI_SUB_LIST#6.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST*1) {this+148=5} "
     "UI_RING_PIC_LOGBOOK_COMBAT_FOR_LIST" },
    { 0, 32, 9001, 11866, ") {this+148=5}" },
    { 0, 33, 9322, 11242, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_BACK_FOR_LIST#7*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST*1) {this+148=6} "
     "UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST.end(1) UI_BACK_FOR_LIST#7" },
    { 0, 34, 9429, 11276, ") GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST',0) UI_SUB_LIST#7.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST*1) {this+148=6} "
     "UI_RING_PIC_LOGBOOK_QUESTS_FOR_LIST" },
    { 0, 35, 9572, 11295, ") {this+148=6}" },
    { 0, 36, 9891, 10677, ") GetInstance.CreateComponent('UI_BACK_FOR_LIST',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_BACK_FOR_LIST#8*1) "
     "GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_STORY_FOR_LIST',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_STORY_FOR_LIST*1) {this+148=7} "
     "UI_RING_PIC_LOGBOOK_STORY_FOR_LIST.end(1) UI_BACK_FOR_LIST#8" },
    { 0, 37, 9998, 10710, ") GetInstance.CreateComponent('UI_RING_PIC_LOGBOOK_STORY_FOR_LIST',0) UI_SUB_LIST#8.AddNonScrollingChild(UI_RING_PIC_LOGBOOK_STORY_FOR_LIST*1) {this+148=7} "
     "UI_RING_PIC_LOGBOOK_STORY_FOR_LIST" },
    { 0, 38, 10139, 10729, ") {this+148=7}" },
    { 0, 39, 10943, 9877, ") UI_TEXT_WEAPONS_NAME_TEMPLATE_NEW#2.end(1) UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW#4" },
    { 0, 75, 19850, 1053, "" },
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Object* game = Make("game", 0x60); g_PMainGameComponent[0] = (D)game->at; FIELD(game->at, 0x14, D) = (D)Make("texts", 0x10)->at; FIELD(game->at, 0x1c, D) = (D)Make("players", 0x10)->at; Object* hero = Make("hero", 0x240); FIELD(self, 4, D) = (D)hero->at; Has(hero, 17, "inventory"); TreeHead(self + 0x144); if (Answer("old", 0)) TreeAdd(self + 0x144, 2, 24); Object* screen = Make("the screen", 0x400, t_CComponent);
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A1 a = { { (D)screen->at } }; D r = Subject(self, 0, a); Put("= "); Value(r, 0); Put(" "); } g_inside = false; Look(); AllStates(); EndTree(self + 0x144, "categories", 1); CHECK(g_pointers == 0); g_pointers = 0;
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
    t_Observer[3] = (void*)ObserveEvent;
    t_CComponent[1] = (void*)Update;
    t_CComponent[3] = (void*)FindChild;
    t_CComponent[14] = (void*)GetColour;
    t_CComponent[59] = (void*)AddChild;
    t_CComponent[62] = (void*)SetDeletion;
    t_CComponent[65] = (void*)GetType;
    t_CComponent[92] = (void*)MakeUnavailable;
    t_CZoomingComponent[1] = (void*)Update_2;
    t_CZoomingComponent[3] = (void*)FindChild;
    t_CZoomingComponent[14] = (void*)GetColour;
    t_CZoomingComponent[59] = (void*)AddChild;
    t_CZoomingComponent[62] = (void*)SetDeletion;
    t_CZoomingComponent[65] = (void*)GetType;
    t_CZoomingComponent[92] = (void*)MakeUnavailable;
    t_CZoomingComponent[142] = (void*)Pan;
    t_CZoomingComponent[143] = (void*)SetMinZoom;
    t_CZoomingComponent[144] = (void*)SetMaxZoom;
    t_CZoomingComponent[145] = (void*)SetZoomCenter;
    t_CZoomingComponent[146] = (void*)GetZoomCenter;
    t_CList[1] = (void*)Update_3;
    t_CList[3] = (void*)FindChild;
    t_CList[14] = (void*)GetColour;
    t_CList[59] = (void*)AddChild;
    t_CList[62] = (void*)SetDeletion;
    t_CList[65] = (void*)GetType;
    t_CList[92] = (void*)MakeUnavailable;
    t_CList[142] = (void*)GetSelectedChild;
    t_CList[143] = (void*)AddScrollingChildDynamically;
    t_CList[144] = (void*)AddScrollingChild;
    t_CList[145] = (void*)AddNonScrollingChild;
    t_CList[146] = (void*)AddNonScrollingChildDynamically;
    t_CList[147] = (void*)GetPositionOffset;
    t_CList[148] = (void*)GetAlphaOffset;
    t_CList[152] = (void*)AddScrollingChildAndSetOffsets;
    t_CList[156] = (void*)InitialiseOffsets;
    t_CList[158] = (void*)SetDefaultChild;
    t_CViewport[1] = (void*)Update_2;
    t_CViewport[3] = (void*)FindChild;
    t_CViewport[14] = (void*)GetColour;
    t_CViewport[59] = (void*)AddChild;
    t_CViewport[62] = (void*)SetDeletion;
    t_CViewport[65] = (void*)GetType;
    t_CViewport[92] = (void*)MakeUnavailable;
    t_CViewport[142] = (void*)AddFakeChild;
    t_CComponentContainer[1] = (void*)Update_2;
    t_CComponentContainer[3] = (void*)FindChild;
    t_CComponentContainer[14] = (void*)GetColour;
    t_CComponentContainer[59] = (void*)AddChild;
    t_CComponentContainer[62] = (void*)SetDeletion;
    t_CComponentContainer[65] = (void*)GetType;
    t_CComponentContainer[92] = (void*)MakeUnavailable;
    t_CComponentContainer[142] = (void*)AddTextLine;
    t_CComponentContainer[143] = (void*)AddTextLine_2;
    t_CText[1] = (void*)Update_2;
    t_CText[3] = (void*)FindChild;
    t_CText[14] = (void*)GetColour;
    t_CText[59] = (void*)AddChild;
    t_CText[62] = (void*)SetDeletion;
    t_CText[65] = (void*)GetType;
    t_CText[92] = (void*)MakeUnavailable;
    t_CText[142] = (void*)GetValue;
    t_CText[143] = (void*)SetValue;
    t_CText[144] = (void*)SetValue_2;
    t_CText[145] = (void*)SetValue_3;
    t_CText[146] = (void*)GetFont;
    t_CText[147] = (void*)SetTextWindow;
    t_CText[148] = (void*)GetTextWindow;
    t_CSprite[1] = (void*)Update_2;
    t_CSprite[3] = (void*)FindChild;
    t_CSprite[14] = (void*)GetColour;
    t_CSprite[59] = (void*)AddChild;
    t_CSprite[62] = (void*)SetDeletion;
    t_CSprite[65] = (void*)GetType;
    t_CSprite[92] = (void*)MakeUnavailable;
    t_CSprite[142] = (void*)SetAngle;
    t_CSprite[143] = (void*)SetWidth;
    t_CSprite[144] = (void*)SetHeight;
    t_CSprite[145] = (void*)SetGraphicIndex;
    t_CSprite[146] = (void*)GetGraphicIndex;
    t_CSprite[147] = (void*)GetWidth;
    t_CSprite[148] = (void*)GetHeight;
    t_CMesh[1] = (void*)Update_4;
    t_CMesh[3] = (void*)FindChild;
    t_CMesh[14] = (void*)GetColour;
    t_CMesh[59] = (void*)AddChild;
    t_CMesh[62] = (void*)SetDeletion;
    t_CMesh[65] = (void*)GetType;
    t_CMesh[92] = (void*)MakeUnavailable;
    t_CMesh[142] = (void*)GetMeshIndex;
    t_CMesh[143] = (void*)SetMeshIndex;
    t_CMesh[144] = (void*)SetHeight_2;
    t_CMesh[145] = (void*)SetWidth_2;
    t_CMesh[146] = (void*)SetAnimationIndex;
    t_CMesh[147] = (void*)SetMeshType;
    t_CMesh[148] = (void*)SetOrientation;
    t_CWorld[1] = (void*)PostLoadInit;
    t_CWorld[3] = (void*)GetThingManager;
    t_CTCPhysicsBase[1] = (void*)OnSerialise;
    t_CTCPhysicsBase[3] = (void*)ConstructFromParams;
    t_CTCPhysicsBase[14] = (void*)OnKill;
    t_CTCPhysicsBase[59] = (void*)CanCollideWithLandscape;
    t_CTCPhysicsBase[62] = (void*)IsPhysicsMeshImpassable;
    t_CTCPhysicsBase[65] = (void*)GetFacingAngleXZ;
    t_CTCPhysicsBase[92] = (void*)HasCollidedWithLandscapeAt;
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
    if (g_fails) { printf("00607330 FAIL\n"); return 1; }
    printf("00607330_TEST PASS\n");
    return 0;
}
