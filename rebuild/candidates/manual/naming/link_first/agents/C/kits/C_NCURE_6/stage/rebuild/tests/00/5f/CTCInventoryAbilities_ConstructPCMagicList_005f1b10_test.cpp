// Behaviour test of 0x005F1B10, run on the object of the row: the PC list of magic is built: the lists of the three kinds of spells, the places for items and for spells with their actions, and one entry for every ability the hero has
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "005f1b10"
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
static void* t_CDraggable[153];
static bool Like(const char* name, const char* whole) { int n = (int)strlen(whole); return !strncmp(name, whole, n) && (!name[n] || name[n] == '#'); }

static void** Table(const char* cls, const char* name) { (void)cls; (void)name;  if (Like(name, "PC_SUB_LIST") || Like(name, "PC_MAGIC_CATEGORIES")) return t_CList; if (strstr(name, "SPRITE") || Like(name, "PC_ICON") || strstr(name, "FADED")) return t_CSprite; if (strstr(name, "_SPELLS_TEXT") || Like(name, "PC_SUBTITLE") || !strcmp(name, "PC_SUBTITLE_ATTACK_SPELLS") || !strcmp(name, "PC_SUBTITLE_SURROUND_SPELLS") || !strcmp(name, "PC_SUBTITLE_PHYSICAL_SPELLS") || Like(name, "PC_DESCRIPTION")) return t_CText; if (strstr(name, "PC_SPELL_ASSIGNMENT_ICON")) return t_CDraggable; if (strstr(name, "CONTAINER") || strstr(name, "FRAME") || strstr(name, "CONTAINMENT")) return t_CComponent; if (Like(name, "PC_WORLD_MAP") || Like(name, "UI_WORLD_MAP")) return t_CZoomingComponent; if (Like(name, "PC_SUB_LIST") || Like(name, "UI_SUB_LIST") || Like(name, "PC_MAP_LIST") || Like(name, "PC_TELEPORT_LIST") || Like(name, "UI_LIST_MAP") || Like(name, "UI_LIST_TELEPORT") || Like(name, "PC_QUESTS_MENU") || Like(name, "UI_QUESTS_SELECTION_MENU") || Like(name, "the list") || Like(name, "the frame list") || Like(name, "PC_LOGBOOK_CATEGORIES") || Like(name, "Category_Child_Sell_List")) return t_CList; if (strstr(name, "SPRITE") || strstr(name, "ICON") || strstr(name, "MARKER")) return t_CSprite; if (strstr(name, "VIEWPORT")) return t_CViewport; if (strstr(name, "CONTAINER")) return t_CComponentContainer; if (Like(name, "PC_MODEL")) return t_CMesh; if (strstr(name, "TITLE") || strstr(name, "ubtitle") || strstr(name, "_TEXT") || strstr(name, "FindFirstChildOfType") || strstr(name, "GOLD_AMOUNT") || Like(name, "PC_DESCRIPTION")) return t_CText; if (!strcmp(cls, "CComponent")) return t_CComponent; if (!strcmp(cls, "CWorld")) return t_CWorld; if (!strcmp(cls, "CWorldMap")) return t_CWorldMap; return 0; }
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
static D Def(long k) { char b[30]; sprintf(b, "def%ld", k); Object* o = Named(b); if (!o) { int first = g_count; o = Make(b, 0x240, DEFTABLE, true); Fill(o, b, b, (D*)0); while (first < g_count) Known(&g_objects[first++]); } ++*(long*)(o->at + 4); return (D)o->at; }
static void Release(D def) { if (def) --*(long*)(def + 4); }
static void Numbers(Object* o, long base) { for (int k = 0; k < o->size; k += 4) if (!(o->counted && k < 8)) FIELD(o->at, k, long) = base + k; }
// A component of a thing with neighbours of the two next kinds, so that a wrong kind finds a wrong object. Where it is missing, the first bits of its byte and of its word are set, so that a wrong mask finds one.
static D Has(Object* thing, long kind, const char* name, bool there = true) { for (int k = -1; k < 2; ++k) { if (!k && !there) continue; D* m = (D*)(thing->at + 0x44); bool old = false; for (D* e = (D*)m[0]; e < (D*)m[1]; e += 2) if ((long)e[0] == kind + k) { if (!k) e[1] = (D)Make(name, 0x400)->at; old = true; } if (old) continue; char b[40]; sprintf(b, "kind%ld", kind + k); Component(thing, kind + k, (D)Make(k ? b : name, 0x400)->at); } if (!there) for (int b = 7; b < 32; b += 24) if (kind & b) ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31 & ~b); Object* o = Named(name); return there ? (D)o->at : 0; }
// What the test kept in memory is given back.
static void Set(D s, const char* text) { CHECK(Lives((void*)s) >= 0); *(D*)s = Word(text); }
// std::list<long>: a head word that holds the address of a ring of nodes { next, previous, value }.
static void Append(D list, long value) { D* end = *(D**)list; D* n = (D*)malloc(12); n[0] = (D)end; n[1] = end[1]; n[2] = value; ((D*)end[1])[0] = (D)n; end[1] = (D)n; }
static void NewList(D list, const char* values) { D* end = (D*)malloc(12); end[0] = end[1] = (D)end; *(D**)list = end; for (; values && *values; values = strchr(values, ' ') ? strchr(values, ' ') + 1 : 0) Append(list, atol(values)); }
// A map (head word, count) over nodes { colour, parent, left, right, key, value } in ascending order.
static void NewMap(D at, int n, const long* keys, const float* values) { D* h = (D*)Make("head", 0x18)->at; D* last = h; h[2] = h[3] = (D)h; for (int i = 0; i < n; ++i) { char b[16]; sprintf(b, "node%ld", keys[i]); D* e = (D*)Make(b, 0x18)->at; e[1] = (D)last; last[i ? 3 : 1] = (D)e; if (!i) h[2] = (D)e; h[3] = (D)e; e[4] = keys[i]; *(float*)&e[5] = values[i]; last = e; if (!i) ; } *(D**)at = h; ((D*)at)[1] = n; }
// The stack below the tested function holds 0x5A before each call (0xA5 in the second run), so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, g_others ? 0x5a : 0xa5, sizeof below); }
// std::vector of words: memory for `room` words, `n` of them set.
static void NewWords(D at, int room, int n, ...) { va_list a; va_start(a, n); D* p = room ? (D*)Take(4 * room) : 0; for (int i = 0; i < n; ++i) p[i] = va_arg(a, D); va_end(a); FIELD(at, 0, D) = (D)p; FIELD(at, 4, D) = (D)(p + n); FIELD(at, 8, D) = (D)(p + room); }
static void EndWords(D at, const char* name) { D* v = (D*)at; Put("%s ", name); if (v[0]) { Inside((char*)v[0], (int)(v[1] - v[0]), 1); Put(" of %ld", (long)(v[2] - v[0]) / 4); } else Put("<> of 0"); Put(" "); Give((void*)v[0]); v[0] = v[1] = v[2] = 0; }
// A map by key: "0/8/12" makes nodes of `size` bytes, each the right child of the one before; EndTree writes all of them in order and gives them back.
static D* TreeHead(D at) { D* h = (D*)Take(16); h[0] = 0; h[1] = 0; h[2] = h[3] = (D)h; ((D*)at)[0] = (D)h; ((D*)at)[1] = 0; return h; }
static D* TreeAdd(D at, long key, int size) { D* h = *(D**)at; D* n = (D*)Take(size); memset(n, 0, size); n[4] = key; n[1] = h[1] ? h[3] : (D)h; if (h[1]) ((D*)h[3])[3] = (D)n; else { h[1] = (D)n; h[2] = (D)n; } h[3] = (D)n; ++((D*)at)[1]; return n; }
static void EndNodes(D* n, int words, int depth) { if (!n || depth > 40) return; EndNodes((D*)n[2], words, depth + 1); if (Find(n[4])) { Value(n[4], 0); Put(":"); } else Put("%ld:", (long)n[4]); for (int i = 0; i < words; ++i) { Value(n[5 + i], 1); Put(i + 1 < words ? "," : " "); } EndNodes((D*)n[3], words, depth + 1); Give(n); }
static void EndTree(D at, const char* name, int words) { D* h = *(D**)at; Put("%s(%ld) ", name, ((D*)at)[1]); if (h[1]) { D* a = (D*)h[1]; while (a[2]) a = (D*)a[2]; D* b = (D*)h[1]; while (b[3]) b = (D*)b[3]; CHECK(h[2] == (D)a && h[3] == (D)b && ((D*)h[1])[1] == (D)h); } else CHECK(h[2] == (D)h && h[3] == (D)h); EndNodes((D*)h[1], words, 0); Give(h); }
static void EndRing(D at, const char* name, int words) { D* h = *(D**)at; Put("%s ", name); D* before = h; for (D* n = (D*)h[0]; n != h; ) { CHECK(n[1] == (D)before); before = n; for (int i = 0; i < words; ++i) { Value(n[2 + i], 1); Put(i + 1 < words ? "," : " "); } D* k = n; n = (D*)n[0]; Give(k); } CHECK(h[1] == (D)before || h[1] == (D)h); Give(h); }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" D __fastcall CopyText(D self, D, A1 a) { NewText(self, Text(a.v[0])); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
extern "C" D __fastcall BitTest(D self, D, A1 a) { return ((D*)self)[a.v[0] >> 5] >> (a.v[0] & 31) & 1; }
extern "C" D __fastcall AssignText(D self, D, A1 a) { *(D*)self = *(D*)a.v[0]; return self; }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); CHECK(o && g_others < 1 && !*(long*)(self + 4)); int n = (int)strlen(g_ends); CHECK(n < 2900); sprintf(g_ends + n, "%.60s@%d ", o ? o->name : "?", g_len); }

CALL0(GetInstance, SIG("GetInstance", false, "", 'p', "CManager"))
CALL0(PeekComponent, SIG("PeekComponent", true, "", 'p', "CMainGameComponent"))
CALL(2, CreateComponent, SIG("CreateComponent", true, "sb", 'p', "CComponent"))
CALL0(GFIntToCharString, SIG("GFIntToCharString", false, "i", 'S', ""))
CALL(1, GetQuickAccessItemGraphicIndex, SIG("GetQuickAccessItemGraphicIndex", true, "i", 'i', ""))
CALL0(PeekDefinitionManager, SIG("PeekDefinitionManager", true, "", 'p', "CGameDefinitionManager"))
CALL(2, GetExperienceAbilityName, SIG("GetExperienceAbilityName", true, "i", 'S', ""))
CALL(2, GetTextBySymbol, SIG("GetTextBySymbol", true, "s", 'S', ""))
CALL(8, CreateMenuEntryComponent, SIG("CreateMenuEntryComponent", true, "sffsftft", 'p', "CComponent"))
CALL(2, GetMenuEntryFromCategory, SIG("GetMenuEntryFromCategory", true, "ip", 'p', "CComponent"))
CALL0(GetXString, SIG("GetXString", false, "", 'S', ""))
CALL0(Get, SIG("Get", false, "", 'p', "CGameDefinitionManager"))
CALL(2, GetGlobalIndexFromClassIndex, SIG("GetGlobalIndexFromClassIndex", true, "si", 'i', ""))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(2, GetPDefFromGlobalIndex_2, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(1, SetEvent, SIG("SetEvent", true, "i", 'v', ""))
CALL(1, ObserveEvent, SIG("ObserveEvent", true, "i", 'v', ""))
CALL(1, Update, SIG("Update", true, "f", 'v', ""))
CALL(1, FindChild, SIG("FindChild", true, "t", 'p', "CComponent"))
CALL0(GetColour, SIG("GetColour", true, "", 'i', ""))
CALL(1, AddChild, SIG("AddChild", true, "g", 'v', ""))
CALL(2, SetDeletion, SIG("SetDeletion", true, "d", 'v', ""))
CALL0(GetType, SIG("GetType", true, "", 'i', ""))
CALL(1, AddAction, SIG("AddAction", true, "g", 'v', ""))
CALL(1, AddActionOnSelected, SIG("AddActionOnSelected", true, "g", 'v', ""))
CALL(1, AddActionOnInactive, SIG("AddActionOnInactive", true, "g", 'v', ""))
CALL(1, AddActionOnDropped, SIG("AddActionOnDropped", true, "g", 'v', ""))
CALL(1, AddActionOnDroppedNowhere, SIG("AddActionOnDroppedNowhere", true, "g", 'v', ""))
CALL0(MakeUnavailable, SIG("MakeUnavailable", true, "", 'v', ""))
CALL(1, AddPositionChild, SIG("AddPositionChild", true, "p", 'v', ""))
CALL(1, Update_2, SIG("Update", true, "f", 'v', ""))
CALL(2, Pan, SIG("Pan", true, "v", 'v', ""))
CALL(1, SetMinZoom, SIG("SetMinZoom", true, "2", 'v', ""))
CALL(1, SetMaxZoom, SIG("SetMaxZoom", true, "2", 'v', ""))
CALL(1, SetZoomCenter, SIG("SetZoomCenter", true, "2", 'v', ""))
CALL(1, Update_3, SIG("Update", true, "f", 'v', ""))
CALL(1, AddActionOnSelected_2, SIG("AddActionOnSelected", true, "g", 'v', ""))
CALL(1, AddActionOnInactive_2, SIG("AddActionOnInactive", true, "g", 'v', ""))
CALL0(GetSelectedChild, SIG("GetSelectedChild", true, "", 'i', ""))
CALL(1, AddScrollingChildDynamically, SIG("AddScrollingChildDynamically", true, "g", 'v', ""))
CALL(1, AddScrollingChild, SIG("AddScrollingChild", true, "g", 'v', ""))
CALL(1, AddNonScrollingChild, SIG("AddNonScrollingChild", true, "g", 'v', ""))
CALL(1, AddScrollingChildAndSetOffsets, SIG("AddScrollingChildAndSetOffsets", true, "g", 'v', ""))
CALL(1, InitialiseOffsets, SIG("InitialiseOffsets", true, "i", 'v', ""))
CALL(1, AddFakeChild, SIG("AddFakeChild", true, "p", 'v', ""))
CALL(4, AddTextLine, SIG("AddTextLine", true, "shti", 'v', ""))
CALL(4, AddTextLine_2, SIG("AddTextLine", true, "shii", 'v', ""))
CALL0(GetValue, SIG("GetValue", true, "", 'p', "CWideString"))
CALL(3, SetValue, SIG("SetValue", true, "isb", 'v', ""))
CALL(3, SetValue_2, SIG("SetValue", true, "sbb", 'v', ""))
CALL(3, SetValue_3, SIG("SetValue", true, "sbb", 'v', ""))
CALL(1, SetAngle, SIG("SetAngle", true, "f", 'v', ""))
CALL(1, SetWidth, SIG("SetWidth", true, "i", 'v', ""))
CALL(1, SetHeight, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetGraphicIndex, SIG("SetGraphicIndex", true, "i", 'v', ""))
CALL(1, Update_4, SIG("Update", true, "f", 'v', ""))
CALL0(GetMeshIndex, SIG("GetMeshIndex", true, "", 'i', ""))
CALL(1, SetMeshIndex, SIG("SetMeshIndex", true, "i", 'v', ""))
CALL(1, SetHeight_2, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetWidth_2, SIG("SetWidth", true, "i", 'v', ""))
CALL0(PostLoadInit, SIG("PostLoadInit", true, "", 'v', ""))
CALL0(GetThingManager, SIG("GetThingManager", true, "", 'p', "CThingManager"))
CALL(2, OnSerialise, SIG("OnSerialise", true, "pb", 'v', ""))
CALL(1, ConstructFromParams, SIG("ConstructFromParams", true, "p", 'v', ""))
CALL0(OnKill, SIG("OnKill", true, "", 'v', ""))
CALL0(CanCollideWithLandscape, SIG("CanCollideWithLandscape", true, "", 'b', ""))
CALL0(IsPhysicsMeshImpassable, SIG("IsPhysicsMeshImpassable", true, "", 'b', ""))
FCALL0(GetFacingAngleXZ, SIG("GetFacingAngleXZ", true, "", 'f', ""))
CALL(1, SetFacingAngleXY, SIG("SetFacingAngleXY", true, "f", 'v', ""))
CALL(1, SetFacingAngleYZ, SIG("SetFacingAngleYZ", true, "f", 'v', ""))
CALL(1, GetFacingVector, SIG("GetFacingVector", true, "", '3', ""))
CALL(1, SetFacingAnglesFromRHSet, SIG("SetFacingAnglesFromRHSet", true, "p", 'v', ""))
CALL(1, SetRHSet, SIG("SetRHSet", true, "p", 'v', ""))
CALL(2, HasCollidedWithLandscapeAt, SIG("HasCollidedWithLandscapeAt", true, "3p", 'b', ""))
CALL(1, SetSnapBackIfDroppedNowhere, SIG("SetSnapBackIfDroppedNowhere", true, "b", 'v', ""))
// std::set<EClothingSuitPart>: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
static void Held(D v);
// What an action holds: its kind and the two rings of parameters. The parameters have kinds and values of their own.
static void EndRing(D* h, bool values) { for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; if (values) { Piece* p = Part(k[2]); if (p && p->live) { p->live = false; if (((long*)k[2])[1] == 4) EndText(k[2] + 8); } } Give(k); } Give(h); }
static void Action(D* a) { Put("[%ld:", (long)a[0]); for (D* n = (D*)*(D*)a[1]; n != (D*)a[1]; n = (D*)n[0]) { D* p = (D*)n[2]; if (!p) { Put(" none"); continue; } if (Find((D)p)) { Put(" "); Value((D)p, 0); continue; } if (p[0] == 0x5a5a5a5a) Put(" no table"); Put(" %ld", (long)p[1]); if (p[1] == 4) Put("='%s'", Text((D)&p[2])); else { Put("="); Value(p[2], 0); } } if (*(D*)a[2] != a[2]) { Put(" |"); for (D* m = (D*)*(D*)a[2]; m != (D*)a[2]; m = (D*)m[0]) Put(" %ld", (long)m[2]); } Put(" valid %d]", *(char*)&a[3]); }
extern "C" void __fastcall AddTarget(D self, D, A2 a) { D* c = (D*)a.v[1]; Look(); Action((D*)c[0]); Put("*%ld.AddParam(", *(long*)c[1]); Value(a.v[0], 0); Put(",%s) ", c[0] == self ? "itself" : "?"); }
// Texts are joined, compared and copied as they are; "/" stands for the end of a line.
static void Join(D to, const char* a, const char* b) { char t[2000]; _snprintf(t, 1999, "%s%s", a, b); t[1999] = 0; NewText(to, t); }
static const char* Narrow(D wide) { static char t[100]; int k = 0; for (const unsigned short* w = (const unsigned short*)wide; *w && k < 99; ++w) t[k++] = *w == '\n' ? '/' : (char)*w; t[k] = 0; return t; }
extern "C" D __fastcall NoText(D self, D) { NewText(self, ""); return self; }
extern "C" D __fastcall WideText(D self, D, A1 a) { NewText(self, Narrow(a.v[0])); return self; }
extern "C" D __fastcall JoinTexts(D to, D a, A1 b) { Join(to, Text(a), Text(b.v[0])); return to; }
extern "C" D __fastcall JoinCharText(D to, D a, A1 b) { Join(to, (const char*)a, Text(b.v[0])); return to; }
extern "C" D __fastcall AddText(D self, D, A1 a) { char t[2000]; _snprintf(t, 1999, "%s%s", Text(self), Text(a.v[0])); t[1999] = 0; Set(self, t); return self; }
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
extern "C" void __fastcall EndBody(D* a, D) { Look(); Put("end"); Action(a); Put(" "); EndRing((D*)a[1], true); EndRing((D*)a[2], false); a[1] = a[2] = 0; }
extern "C" void __fastcall EndHeldOnce(D* v, D) { Look(); Put("%s let go ", Find((D)v)->name); }
extern "C" D __fastcall MakeHolder(D* p, D, A1 a) { p[0] = a.v[0]; p[1] = 0; if (a.v[0]) { D* c = (D*)Take(12); c[0] = 1; c[1] = (D)EndHeldOnce; c[2] = a.v[0]; p[1] = (D)c; } return (D)p; }
extern "C" D __fastcall NumberText(D to, D n) { Look(); Put("number(%ld) ", (long)n); char t[30]; sprintf(t, "%ld", (long)n); NewText(to, t); return to; }
extern "C" D __fastcall NewAction(D* a, D) { a[0] = 0; for (int i = 1; i < 3; ++i) { D* h = (D*)malloc(12); h[0] = h[1] = (D)h; a[i] = (D)h; } a[3] = 1; return (D)a; }
extern "C" void __fastcall EndWholeAction(D* a, D) { EndBody(a, 0); operator delete(a); }
extern "C" D __fastcall CountAction(D* p, D, A1 a) { p[0] = a.v[0]; p[1] = 0; if (a.v[0]) { D* c = (D*)Take(12); c[0] = 1; c[1] = (D)EndWholeAction; c[2] = a.v[0]; p[1] = (D)c; } return (D)p; }
extern "C" void __fastcall AddPlain(D self, D, A1 a) { Look(); Action((D*)self); Put(".AddParam("); Value(a.v[0], 0); Put(") "); }
extern "C" D __fastcall NewDeletion(D* d, D) { d[0] = 0; NewList((D)&d[1], ""); return (D)d; }
extern "C" D __fastcall CopyDeletion(D* d, D, A1 a) { d[0] = *(D*)a.v[0]; NewList((D)&d[1], ""); D* h = (D*)FIELD(a.v[0], 4, D); for (D* n = (D*)h[0]; n != h; n = (D*)n[0]) Append((D)&d[1], n[2]); return (D)d; }
extern "C" D __fastcall InsertShown(D* tree, D, A3 a) { D* v[40]; int n = Nodes((D*)tree[0], v), i = 0; D* pair = (D*)a.v[2]; Look(); Put("insert("); Value(pair[0], 0); Put(",%ld) ", (long)pair[1]); while (i < n && v[i][4] < pair[0]) ++i; for (int k = n; k > i; --k) v[k] = v[k - 1]; v[i] = (D*)Take(24); v[i][0] = 1; v[i][4] = pair[0]; v[i][5] = pair[1]; Chain(tree, v, n + 1); *(D*)a.v[0] = (D)v[i]; return a.v[0]; }
extern "C" void __fastcall ClearShown(D* tree, D) { D* v[40]; int n = Nodes((D*)tree[0], v); Look(); Put("clear %d ", n); while (n) Give(v[--n]); Chain(tree, v, 0); }
enum EHeroAbility { HERO_ABILITY_NULL }; namespace std { template <class I, class T> I __fastcall find(I first, I last, const T& value); }
template <> EHeroAbility* __fastcall std::find(EHeroAbility* first, EHeroAbility* last, const EHeroAbility& value) { while (first != last && *first != value) ++first; return first; }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strncmp(name, "Create", 6) || !strcmp(name, "FindChild") || !strncmp(name, "Construct", 9) || !strncmp(name, "GetMenuEntry", 12) || !strcmp(name, "FindFirstChildOfType")) { NoStates((D*)(o->at + 0x24)); FIELD(o->at, 4, D) = (D)t_Observer; FIELD(o->at, 0xb0, D) = 0x20000; FIELD(o->at, 0xb4, D) = 0x20000 + 24; }
    if (!strcmp(name, "GetRegion")) { long n = atol(words[0] ? words : o->name + 10); char b[40]; const char* form = "Region%ld"; sprintf(b, n == (long)Answer("guild", 5) ? "HeroGuildComplexInside" : form, n); FIELD(o->at, 0x18, D) = Word(b); sprintf(b, "Shown%ld", n); FIELD(o->at, 0x1c, D) = Word(b); sprintf(b, "definition%ld", n); FIELD(o->at, 0x20, D) = Word(b); FIELD(o->at, 0x54, char) = n != (long)Answer("offmap", -1); }
    if (!strcmp(name, "GetPControlledCreature")) { FIELD(o->at, 0x60, D) = (D)Make("physics", 0x20, t_CTCPhysicsBase)->at; }
    if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager;
    if (!strcmp(name, "PeekWorld") && Answer("recall", 0)) { FIELD(o->at, 0x154, float) = 3; FIELD(o->at, 0x158, float) = 4; }
    if (o->counted) { static const float ring[] = { 100, 200, 300, 400 }; memcpy(o->at + 0xe0, ring, 16); FIELD(o->at, 0x1f8, float) = 10; FIELD(o->at, 0x1fc, float) = 20; FIELD(o->at, 0x200, float) = 5; static const long way[] = { 1002 }, picture[] = { 55 }; NewMap((D)o->at + 0x188, 1, way, (const float*)picture); } if (!strcmp(name, "GetValue")) FIELD(o->at, 0, D) = Word("Spells"); if (!strcmp(name, "PeekComponent")) FIELD(o->at, 0x14, D) = (D)Make("texts", 0x10)->at; if (o->counted) { FIELD(o->at, 0x28, long) = 4000 + atol(o->name + 3); FIELD(o->at, 0x148, long) = (long)Answer("palette", 4); FIELD(o->at, 0x3c, long) = 33; FIELD(o->at, 0x3c, D) = !strcmp(o->name, "def30") ? Word(" ") : 33; long k = atol(o->name + 3); if (k >= 200) { FIELD(o->at, 0x44, long) = 5000 + k; static long texts[] = { 801, 802, 803 }; FIELD(o->at, 0x60, D) = (D)texts; } } }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; if (strstr("GetWorldMapOffset GetWorldMapNameGraphic GetNameGraphicOffset", name)) { if (!known) { Whom(self); Put("."); } const char* t = Text(self + 0x18); for (; *t; ++t) if (*t >= '0' && *t <= '9') g_shift = 100.0f * (*t - 48); } }
static bool Quiet(const char* name) { return strstr("GetInstance,PeekWorld,PeekWorldMap,GetWorldMap,GetStates,GetChildren,GetMainPlayer,", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetRegionsToDisplay")) Numbers(a[0], "show"); 
    if (!strcmp(name, "CreateMapMarkers")) { D* v = (D*)a[1]; Put("for"); for (D r = v[0]; r < v[1]; r += 0x58) { Put(" "); Whom(r); } Put("; "); }  }
extern "C" D __fastcall Subject(D self, D edx, A1 a);
#pragma comment(linker, "/alternatename:@Subject@12=?ConstructPCMagicList@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@PAV23@@Z")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ=@PeekComponent@8")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@QAEXXZ=@ClearShown@8")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@CreateComponent@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@MakeHolder@12")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@BitTest@12")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@GFIntToCharString@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@JoinCharText@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@NewAction@8")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z=@CountAction@12")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=@AddTarget@16")
#pragma comment(linker, "/alternatename:?GetQuickAccessItemGraphicIndex@CTCInventory@@QBEJJ@Z=@GetQuickAccessItemGraphicIndex@12")
#pragma comment(linker, "/alternatename:?PeekDefinitionManager@CMainGameComponent@@QBEABVCGameDefinitionManager@@XZ=@PeekDefinitionManager@8")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@@Z=@AddPlain@12")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXXZ=@ClearShown@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@NoText@8")
#pragma comment(linker, "/alternatename:?GetExperienceAbilityName@CTCInventoryExperience@@QAE?AVCWideString@@J@Z=@GetExperienceAbilityName@16")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@AddText@12")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@NumberText@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@WideText@12")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@JoinTexts@12")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?GetMenuEntryFromCategory@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@W4EUISpellCategory@1@PAV23@@Z=@GetMenuEntryFromCategory@16")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@GetXString@8")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@XZ=@NewDeletion@8")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@ABV01@@Z=@CopyDeletion@12")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Get@8")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex_2@16")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@2@@Z=@InsertShown@20")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@EndBody@8")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@2@@Z=@InsertShown@20")
#pragma comment(linker, "/alternatename:??_GCActionParam@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCActionParamULONG@NUISystem@@UAEPAXI@Z=_Unused")
struct Case { const char* answers; int set; const char* log; const char* ends[2]; };
static const Case g_cases[] = {
    { "GetGlobalIndexFromClassIndex=30;part:CAbilityDef=0,1;GetType=0", 0, "the parent.FindChild('PC_UI_FRAME') PeekComponent() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) {this+180=+10 of mem} "
     "{this+18c=+10 of mem} clear 1 {this+198=0} GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST.InitialiseOffsets(1) "
     "GetInstance.CreateComponent('PC_TITLE_SURROUND',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_SURROUND*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_SURROUND) insert(1,0) "
     "{this+198=1} PC_TITLE_SURROUND let go GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST#2.InitialiseOffsets(2) GetInstance.CreateComponent('PC_TITLE_ATTACK',0) "
     "PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_ATTACK*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_ATTACK) insert(0,0) {this+198=2} PC_TITLE_ATTACK let go "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST#3.InitialiseOffsets(1) GetInstance.CreateComponent('PC_TITLE_PHYSICAL',0) "
     "PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE_PHYSICAL*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_PHYSICAL) insert(2,0) {this+198=3} PC_TITLE_PHYSICAL let go "
     "GetInstance.CreateComponent('PC_MAGIC_CATEGORIES',0) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_RIGHT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_RIGHT*1) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_RIGHT.AddPositionChild(PC_SPELL_CONTAINMENT_CONTAINER) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_LEFT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_LEFT*1) PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_LEFT.AddPositionChild(PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER) GFIntToCharString(1) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddAction([285: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([252: 5=0 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(61) def61.Part('CAbilityDef') end[252: 5=0 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([253: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [327: 3=61 3=0 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: 3=61 3=0 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: 3=61 3=0 valid 1] end[245: 5=25 valid 1] "
     "end[253: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[285: 5=0 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(2) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2).AddAction([285: 5=1 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_INSIDE_CONTAINER',0) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2).AddChild(PC_EXPRESSION_ITEM_INSIDE_CONTAINER*1) "
     "PC_EXPRESSION_ITEM_INSIDE_CONTAINER let go end[285: 5=1 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(3) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddAction([285: 5=2 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(2) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([252: 5=2 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(62) def62.Part('CAbilityDef') GetPDefFromGlobalIndex(1) end[252: 5=2 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [329: 3=4001 3=2 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDropped([329: 3=4001 3=2 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2*1) end[329: 3=4001 3=2 valid 1] end[245: 5=25 valid 1] "
     "end[246: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2 let go end[285: 5=2 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] "
     "GFIntToCharString(1) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(1)') [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddAction([244: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) [248: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([248: 5=0 valid 1]*1) end[248: 5=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 3=0 valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: 5=25 valid 1] end[246: 3=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[244: 5=0 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(2) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(2)') [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(2).AddAction([244: 5=1 valid 1]*1) GetInstance.CreateComponent('PC_SPELL_INSIDE_CONTAINER',0) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(2).AddChild(PC_SPELL_INSIDE_CONTAINER*1) PC_SPELL_INSIDE_CONTAINER let go end[244: 5=1 valid 1] end[245: 5=30 valid 1] end[245: "
     "5=25 valid 1] GFIntToCharString(3) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(3)') [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(3).AddAction([244: 5=2 valid 1]*1) "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) [248: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([248: 5=2 valid 1]*1) end[248: 5=2 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER#2+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 3=2 valid "
     "1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDropped([328: 3=3 3=2 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(3).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER#2*1) end[328: 3=3 3=2 valid 1] end[245: 5=25 valid 1] end[246: 3=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER#2 let go end[244: 5=2 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(4) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(4)') [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(4).AddAction([244: 5=3 valid 1]*1) GetInstance.CreateComponent('PC_SPELL_INSIDE_CONTAINER',0) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(4).AddChild(PC_SPELL_INSIDE_CONTAINER#2*1) PC_SPELL_INSIDE_CONTAINER#2 let go end[244: 5=3 valid 1] end[245: 5=30 valid 1] "
     "end[245: 5=25 valid 1] the parent.FindChild('PC_DESCRIPTION_VIEWPORT') PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_ATTACK_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_ATTACK_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_PHYSICAL_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_PHYSICAL_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_SURROUND_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_SURROUND_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_TITLE_MAGIC_CATEGORIES') "
     "PC_UI_FRAME.AddPositionChild(PC_TITLE_MAGIC_CATEGORIES) PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_ATTACK') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_ATTACK_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_ATTACK_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_ATTACK_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_ATTACK_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_SURROUND') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_SURROUND_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_SURROUND_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_SURROUND_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_SURROUND_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_PHYSICAL') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_PHYSICAL_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_PHYSICAL_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_PHYSICAL_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_PHYSICAL_SPELLS) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) clear 1 {this+1a4=0} clear 1 {this+1b0=0} experience.GetExperienceAbilityName(3) number(1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_LEVEL') number(1) GetInstance.CreateMenuEntryComponent('experience.GetExperienceAbility(3) "
     "1',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON.AddActionOnDropped([246: 3=3 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) PC_SPELL_ICON_FADED.SetGraphicIndex(5203) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_SPELL_ASSIGNMENT_ICON*1) experience.GetExperienceAbility(3) 1.AddChild(PC_SPELL_ICON_FADED*1) insert(3,0) {this+1b0=1} "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE.SetValue('experience.GetExperienceAbility(3) - TEXT_GUI_MENU_LEVEL 1',1,1) experience.GetExperienceAbility(3) "
     "1.AddChild(PC_SUBTITLE*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) GetInstance.CreateComponent('PC_ICON',0) PC_ICON.GetType() PC_ICON.SetGraphicIndex(5203) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_ICON*1) PC_UI_FRAME.AddPositionChild(PC_ICON) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_RING_PIC_MAGIC_ATTACK#2*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#2) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.SetValue(801,'',1) experience.GetExperienceAbility(3) 1.AddChild(PC_DESCRIPTION*1) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(3) 1*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION let go PC_RING_PIC_MAGIC_ATTACK#2.end(1) PC_ICON let go PC_SUBTITLE let go end[246: 3=0 valid 1] "
     "end[246: 3=3 valid 1] PC_SPELL_ICON_FADED let go PC_SPELL_ASSIGNMENT_ICON let go experience.GetExperienceAbility(3) 1 let go experience.GetExperienceAbilityName(4) "
     "number(2) texts.GetTextBySymbol('TEXT_GUI_MENU_LEVEL') number(2) GetInstance.CreateMenuEntryComponent('experience.GetExperienceAbility(4) "
     "2',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#2.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#2.AddActionOnDropped([246: 3=4 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#2.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#2.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5204) PC_SPELL_ICON_FADED#2.SetGraphicIndex(5204) "
     "experience.GetExperienceAbility(4) 2.AddChild(PC_SPELL_ASSIGNMENT_ICON#2*1) experience.GetExperienceAbility(4) 2.AddChild(PC_SPELL_ICON_FADED#2*1) insert(4,0) "
     "{this+1b0=2} GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) experience.GetExperienceAbility(4) 2.AddChild(PC_UNASSIGNED_SPELL_ICON*1) insert(4,0) {this+1a4=1} "
     "PC_UNASSIGNED_SPELL_ICON let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#2.SetValue('experience.GetExperienceAbility(4) - TEXT_GUI_MENU_LEVEL 2',1,1) "
     "experience.GetExperienceAbility(4) 2.AddChild(PC_SUBTITLE#2*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#2) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#2.GetType() "
     "PC_ICON#2.SetGraphicIndex(5204) experience.GetExperienceAbility(4) 2.AddChild(PC_ICON#2*1) PC_UI_FRAME.AddPositionChild(PC_ICON#2) "
     "GetInstance.CreateComponent('PC_RING_PIC_MAGIC_PHYSICAL',0) experience.GetExperienceAbility(4) 2.AddChild(PC_RING_PIC_MAGIC_PHYSICAL#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL#2) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#2.SetValue(802,'',1) "
     "experience.GetExperienceAbility(4) 2.AddChild(PC_DESCRIPTION#2*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#2) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#2) "
     "PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(4) 2*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#2+18,itself) "
     "PC_SUB_LIST#3.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#2+18,itself) PC_SUB_LIST#3.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#2 let go PC_RING_PIC_MAGIC_PHYSICAL#2.end(1) PC_ICON#2 let go PC_SUBTITLE#2 let go end[246: 3=0 "
     "valid 1] end[246: 3=4 valid 1] PC_SPELL_ICON_FADED#2 let go PC_SPELL_ASSIGNMENT_ICON#2 let go experience.GetExperienceAbility(4) 2 let go "
     "experience.GetExperienceAbilityName(5) number(3) texts.GetTextBySymbol('TEXT_GUI_MENU_LEVEL') number(3) "
     "GetInstance.CreateMenuEntryComponent('experience.GetExperienceAbility(5) 3',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) PC_SPELL_ASSIGNMENT_ICON#3.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) PC_SPELL_ASSIGNMENT_ICON#3.AddActionOnDropped([246: 3=5 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#3.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#3.SetSnapBackIfDroppedNowhere(0) "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5205) PC_SPELL_ICON_FADED#3.SetGraphicIndex(5205) experience.GetExperienceAbility(5) "
     "3.AddChild(PC_SPELL_ASSIGNMENT_ICON#3*1) experience.GetExperienceAbility(5) 3.AddChild(PC_SPELL_ICON_FADED#3*1) insert(5,0) {this+1b0=3} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) experience.GetExperienceAbility(5) 3.AddChild(PC_UNASSIGNED_SPELL_ICON#2*1) insert(5,0) {this+1a4=2} "
     "PC_UNASSIGNED_SPELL_ICON#2 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#3.SetValue('experience.GetExperienceAbility(5) - TEXT_GUI_MENU_LEVEL 3',1,1) "
     "experience.GetExperienceAbility(5) 3.AddChild(PC_SUBTITLE#3*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#3) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#3.GetType() "
     "PC_ICON#3.SetGraphicIndex(5205) experience.GetExperienceAbility(5) 3.AddChild(PC_ICON#3*1) PC_UI_FRAME.AddPositionChild(PC_ICON#3) "
     "GetInstance.CreateComponent('PC_RING_PIC_MAGIC_SURROUND',0) experience.GetExperienceAbility(5) 3.AddChild(PC_RING_PIC_MAGIC_SURROUND#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND#2) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#3.SetValue(803,'',1) "
     "experience.GetExperienceAbility(5) 3.AddChild(PC_DESCRIPTION#3*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#3) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#3) "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(5) 3*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#3+18,itself) "
     "PC_SUB_LIST.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#3+18,itself) PC_SUB_LIST.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#3 let go PC_RING_PIC_MAGIC_SURROUND#2.end(1) PC_ICON#3 let go PC_SUBTITLE#3 let go end[246: 3=0 valid "
     "1] end[246: 3=5 valid 1] PC_SPELL_ICON_FADED#3 let go PC_SPELL_ASSIGNMENT_ICON#3 let go experience.GetExperienceAbility(5) 3 let go "
     "experience.GetExperienceAbilityName(18) number(1) texts.GetTextBySymbol('TEXT_GUI_MENU_LEVEL') number(1) "
     "GetInstance.CreateMenuEntryComponent('experience.GetExperienceAbility(18) 1',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) PC_SPELL_ASSIGNMENT_ICON#4.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) PC_SPELL_ASSIGNMENT_ICON#4.AddActionOnDropped([246: 3=18 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#4.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#4.SetSnapBackIfDroppedNowhere(0) "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5218) PC_SPELL_ICON_FADED#4.SetGraphicIndex(5218) experience.GetExperienceAbility(18) "
     "1.AddChild(PC_SPELL_ASSIGNMENT_ICON#4*1) experience.GetExperienceAbility(18) 1.AddChild(PC_SPELL_ICON_FADED#4*1) insert(18,0) {this+1b0=4} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) experience.GetExperienceAbility(18) 1.AddChild(PC_UNASSIGNED_SPELL_ICON#3*1) insert(18,0) {this+1a4=3} "
     "PC_UNASSIGNED_SPELL_ICON#3 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#4.SetValue('experience.GetExperienceAbility(18) - TEXT_GUI_MENU_LEVEL 1',1,1) "
     "experience.GetExperienceAbility(18) 1.AddChild(PC_SUBTITLE#4*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#4) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#4.GetType() "
     "PC_ICON#4.SetGraphicIndex(5218) experience.GetExperienceAbility(18) 1.AddChild(PC_ICON#4*1) PC_UI_FRAME.AddPositionChild(PC_ICON#4) "
     "GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) experience.GetExperienceAbility(18) 1.AddChild(PC_RING_PIC_MAGIC_ATTACK#3*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#3) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#4.SetValue(801,'',1) "
     "experience.GetExperienceAbility(18) 1.AddChild(PC_DESCRIPTION#4*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#4) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#4) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(18) 1*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#4+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#4+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#4 let go PC_RING_PIC_MAGIC_ATTACK#3.end(1) PC_ICON#4 let go PC_SUBTITLE#4 let go end[246: 3=0 "
     "valid 1] end[246: 3=18 valid 1] PC_SPELL_ICON_FADED#4 let go PC_SPELL_ASSIGNMENT_ICON#4 let go experience.GetExperienceAbility(18) 1 let go "
     "GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).AddChild(PC_SUB_LIST#2*1) "
     "GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).FindChild('UI_MENU_ENTRY_ATTACK_SPELLS_TEXT') number(2) GetXString() UI_MENU_ENTRY_ATTACK_SPELLS_TEXT.GetValue() "
     "UI_MENU_ENTRY_ATTACK_SPELLS_TEXT.SetValue('SpellsGetXString2',1,1) GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).FindChild('PC_SUBTITLE_ATTACK_SPELLS') number(2) "
     "GetXString() PC_SUBTITLE_ATTACK_SPELLS.GetValue() PC_SUBTITLE_ATTACK_SPELLS.SetValue('SpellsGetXString2',1,1) PC_SUB_LIST#2 let go "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).AddChild(PC_SUB_LIST*1) "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).FindChild('UI_MENU_ENTRY_SURROUND_SPELLS_TEXT') number(1) GetXString() UI_MENU_ENTRY_SURROUND_SPELLS_TEXT.GetValue() "
     "UI_MENU_ENTRY_SURROUND_SPELLS_TEXT.SetValue('SpellsGetXString1',1,1) GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).FindChild('PC_SUBTITLE_SURROUND_SPELLS') number(1) "
     "GetXString() PC_SUBTITLE_SURROUND_SPELLS.GetValue() PC_SUBTITLE_SURROUND_SPELLS.SetValue('SpellsGetXString1',1,1) PC_SUB_LIST let go "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).AddChild(PC_SUB_LIST#3*1) "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).FindChild('UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT') number(1) GetXString() UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT.GetValue() "
     "UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT.SetValue('SpellsGetXString1',1,1) GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).FindChild('PC_SUBTITLE_PHYSICAL_SPELLS') number(1) "
     "GetXString() PC_SUBTITLE_PHYSICAL_SPELLS.GetValue() PC_SUBTITLE_PHYSICAL_SPELLS.SetValue('SpellsGetXString1',1,1) PC_SUB_LIST#3 let go PC_POSITION_DUMMY_BOTTOM_LEFT let "
     "go PC_POSITION_DUMMY_BOTTOM_RIGHT let go = PC_MAGIC_CATEGORIES received <3 0 3 0 0 0> of 12 assigned <3 0 3 0> of 12 saved <3 0 3 0> of 12 lists(3) 0:PC_SUB_LIST#2 "
     "1:PC_SUB_LIST 2:PC_SUB_LIST#3 unassigned(3) 4:PC_UNASSIGNED_SPELL_ICON 5:PC_UNASSIGNED_SPELL_ICON#2 18:PC_UNASSIGNED_SPELL_ICON#3 entries(4) "
     "3:experience.GetExperienceAbility(3) 1 4:experience.GetExperienceAbility(4) 2 5:experience.GetExperienceAbility(5) 3 18:experience.GetExperienceAbility(18) 1 quick <61 0 "
     "62> of 4 ", { "def61@3527 def1@6422 def62@6422 def30@25032 ", "def30@140 def30@140 def61@2874 def62@5729 def1@5781 def1@5781 def203@14673 def204@17235 def205@19823 def218@22411 " } }, // four abilities of all kinds, two items, two spells assigned
    { "GetGlobalIndexFromClassIndex=30;palette=2;part:CAbilityDef=1", 51, "the parent.FindChild('PC_UI_FRAME') PeekComponent() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) {this+18c=+8 of mem} clear 1 "
     "{this+198=0} GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST.InitialiseOffsets(4) GetInstance.CreateComponent('PC_TITLE_SURROUND',0) "
     "PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_SURROUND*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_SURROUND) insert(1,0) {this+198=1} PC_TITLE_SURROUND let go "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST#2.InitialiseOffsets(6) GetInstance.CreateComponent('PC_TITLE_ATTACK',0) "
     "PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_ATTACK*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_ATTACK) insert(0,0) {this+198=2} PC_TITLE_ATTACK let go "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST#3.InitialiseOffsets(5) GetInstance.CreateComponent('PC_TITLE_PHYSICAL',0) "
     "PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE_PHYSICAL*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_PHYSICAL) insert(2,0) {this+198=3} PC_TITLE_PHYSICAL let go "
     "GetInstance.CreateComponent('PC_MAGIC_CATEGORIES',0) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_RIGHT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_RIGHT*1) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_RIGHT.AddPositionChild(PC_SPELL_CONTAINMENT_CONTAINER) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_LEFT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_LEFT*1) PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_LEFT.AddPositionChild(PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER) GFIntToCharString(1) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddAction([285: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_INSIDE_CONTAINER',0) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_INSIDE_CONTAINER*1) "
     "PC_EXPRESSION_ITEM_INSIDE_CONTAINER let go end[285: 5=0 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(1) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(1)') [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddAction([244: 5=0 valid 1]*1) GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) [248: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([248: 5=0 valid 1]*1) end[248: 5=0 "
     "valid 1] PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 3=0 valid "
     "1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: 5=25 valid 1] end[246: 3=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[244: 5=0 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(2) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(2)') [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(2).AddAction([244: 5=1 valid 1]*1) GetInstance.CreateComponent('PC_SPELL_INSIDE_CONTAINER',0) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(2).AddChild(PC_SPELL_INSIDE_CONTAINER*1) PC_SPELL_INSIDE_CONTAINER let go end[244: 5=1 valid 1] end[245: 5=30 valid 1] end[245: "
     "5=25 valid 1] the parent.FindChild('PC_DESCRIPTION_VIEWPORT') PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_ATTACK_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_ATTACK_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_PHYSICAL_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_PHYSICAL_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_SURROUND_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_SURROUND_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_TITLE_MAGIC_CATEGORIES') "
     "PC_UI_FRAME.AddPositionChild(PC_TITLE_MAGIC_CATEGORIES) PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_ATTACK') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_ATTACK_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_ATTACK_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_ATTACK_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_ATTACK_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_SURROUND') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_SURROUND_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_SURROUND_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_SURROUND_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_SURROUND_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_PHYSICAL') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_PHYSICAL_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_PHYSICAL_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_PHYSICAL_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_PHYSICAL_SPELLS) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) clear 1 {this+1a4=0} clear 1 {this+1b0=0} "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON.AddActionOnDropped([246: 3=1 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5201) PC_SPELL_ICON_FADED.SetGraphicIndex(5201) "
     "PC_MENU_ENTRY_TEMPLATE.AddChild(PC_SPELL_ASSIGNMENT_ICON*1) PC_MENU_ENTRY_TEMPLATE.AddChild(PC_SPELL_ICON_FADED*1) insert(1,0) {this+1b0=1} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE.AddChild(PC_UNASSIGNED_SPELL_ICON*1) insert(1,0) {this+1a4=1} PC_UNASSIGNED_SPELL_ICON "
     "let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE.AddChild(PC_SUBTITLE*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) "
     "GetInstance.CreateComponent('PC_ICON',0) PC_ICON.GetType() PC_MENU_ENTRY_TEMPLATE.AddChild(PC_ICON*1) PC_UI_FRAME.AddPositionChild(PC_ICON) "
     "GetInstance.CreateComponent('PC_RING_PIC_MAGIC_SURROUND',0) PC_MENU_ENTRY_TEMPLATE.AddChild(PC_RING_PIC_MAGIC_SURROUND#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND#2) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.SetValue(802,'',1) "
     "PC_MENU_ENTRY_TEMPLATE.AddChild(PC_DESCRIPTION*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST.AddActionOnSelected([245: "
     "5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST.AddActionOnInactive([249: 5=25 valid 1]*1) end[249: 5=25 valid 1] end[245: "
     "5=25 valid 1] PC_DESCRIPTION let go PC_RING_PIC_MAGIC_SURROUND#2.end(1) PC_ICON let go PC_SUBTITLE let go end[246: 3=0 valid 1] end[246: 3=1 valid 1] PC_SPELL_ICON_FADED "
     "let go PC_SPELL_ASSIGNMENT_ICON let go PC_MENU_ENTRY_TEMPLATE let go GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) PC_SPELL_ASSIGNMENT_ICON#2.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) PC_SPELL_ASSIGNMENT_ICON#2.AddActionOnDropped([246: 3=2 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#2.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#2.SetSnapBackIfDroppedNowhere(0) "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5202) PC_SPELL_ICON_FADED#2.SetGraphicIndex(5202) PC_MENU_ENTRY_TEMPLATE#2.AddChild(PC_SPELL_ASSIGNMENT_ICON#2*1) "
     "PC_MENU_ENTRY_TEMPLATE#2.AddChild(PC_SPELL_ICON_FADED#2*1) insert(2,0) {this+1b0=2} GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) "
     "PC_MENU_ENTRY_TEMPLATE#2.AddChild(PC_UNASSIGNED_SPELL_ICON#2*1) insert(2,0) {this+1a4=2} PC_UNASSIGNED_SPELL_ICON#2 let go GetInstance.CreateComponent('PC_SUBTITLE',0) "
     "PC_SUBTITLE#2.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#2.AddChild(PC_SUBTITLE#2*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#2) GetInstance.CreateComponent('PC_ICON',0) "
     "PC_ICON#2.GetType() PC_MENU_ENTRY_TEMPLATE#2.AddChild(PC_ICON#2*1) PC_UI_FRAME.AddPositionChild(PC_ICON#2) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_SURROUND',0) "
     "PC_MENU_ENTRY_TEMPLATE#2.AddChild(PC_RING_PIC_MAGIC_SURROUND#3*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND#3) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#2.SetValue(803,'',1) PC_MENU_ENTRY_TEMPLATE#2.AddChild(PC_DESCRIPTION#2*1) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#2) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#2) "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#2*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#2+18,itself) "
     "PC_SUB_LIST.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#2+18,itself) PC_SUB_LIST.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#2 let go PC_RING_PIC_MAGIC_SURROUND#3.end(1) PC_ICON#2 let go PC_SUBTITLE#2 let go end[246: 3=0 valid "
     "1] end[246: 3=2 valid 1] PC_SPELL_ICON_FADED#2 let go PC_SPELL_ASSIGNMENT_ICON#2 let go PC_MENU_ENTRY_TEMPLATE#2 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#3.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#3.AddActionOnDropped([246: 3=6 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#3.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#3.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5206) PC_SPELL_ICON_FADED#3.SetGraphicIndex(5206) "
     "PC_MENU_ENTRY_TEMPLATE#3.AddChild(PC_SPELL_ASSIGNMENT_ICON#3*1) PC_MENU_ENTRY_TEMPLATE#3.AddChild(PC_SPELL_ICON_FADED#3*1) insert(6,0) {this+1b0=3} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#3.AddChild(PC_UNASSIGNED_SPELL_ICON#3*1) insert(6,0) {this+1a4=3} "
     "PC_UNASSIGNED_SPELL_ICON#3 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#3.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#3.AddChild(PC_SUBTITLE#3*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#3) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#3.GetType() PC_MENU_ENTRY_TEMPLATE#3.AddChild(PC_ICON#3*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#3) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_SURROUND',0) PC_MENU_ENTRY_TEMPLATE#3.AddChild(PC_RING_PIC_MAGIC_SURROUND#4*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND#4) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#3.SetValue(801,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#3.AddChild(PC_DESCRIPTION#3*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#3) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#3) "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#3*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#3+18,itself) "
     "PC_SUB_LIST.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#3+18,itself) PC_SUB_LIST.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#3 let go PC_RING_PIC_MAGIC_SURROUND#4.end(1) PC_ICON#3 let go PC_SUBTITLE#3 let go end[246: 3=0 valid "
     "1] end[246: 3=6 valid 1] PC_SPELL_ICON_FADED#3 let go PC_SPELL_ASSIGNMENT_ICON#3 let go PC_MENU_ENTRY_TEMPLATE#3 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#4.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#4.AddActionOnDropped([246: 3=7 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#4.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#4.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5207) PC_SPELL_ICON_FADED#4.SetGraphicIndex(5207) "
     "PC_MENU_ENTRY_TEMPLATE#4.AddChild(PC_SPELL_ASSIGNMENT_ICON#4*1) PC_MENU_ENTRY_TEMPLATE#4.AddChild(PC_SPELL_ICON_FADED#4*1) insert(7,0) {this+1b0=4} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#4.AddChild(PC_UNASSIGNED_SPELL_ICON#4*1) insert(7,0) {this+1a4=4} "
     "PC_UNASSIGNED_SPELL_ICON#4 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#4.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#4.AddChild(PC_SUBTITLE#4*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#4) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#4.GetType() PC_MENU_ENTRY_TEMPLATE#4.AddChild(PC_ICON#4*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#4) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) PC_MENU_ENTRY_TEMPLATE#4.AddChild(PC_RING_PIC_MAGIC_ATTACK#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#2) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#4.SetValue(802,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#4.AddChild(PC_DESCRIPTION#4*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#4) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#4) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#4*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#4+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#4+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#4 let go PC_RING_PIC_MAGIC_ATTACK#2.end(1) PC_ICON#4 let go PC_SUBTITLE#4 let go end[246: 3=0 "
     "valid 1] end[246: 3=7 valid 1] PC_SPELL_ICON_FADED#4 let go PC_SPELL_ASSIGNMENT_ICON#4 let go PC_MENU_ENTRY_TEMPLATE#4 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#5.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#5.AddActionOnDropped([246: 3=8 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#5.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#5.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5208) PC_SPELL_ICON_FADED#5.SetGraphicIndex(5208) "
     "PC_MENU_ENTRY_TEMPLATE#5.AddChild(PC_SPELL_ASSIGNMENT_ICON#5*1) PC_MENU_ENTRY_TEMPLATE#5.AddChild(PC_SPELL_ICON_FADED#5*1) insert(8,0) {this+1b0=5} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#5.AddChild(PC_UNASSIGNED_SPELL_ICON#5*1) insert(8,0) {this+1a4=5} "
     "PC_UNASSIGNED_SPELL_ICON#5 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#5.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#5.AddChild(PC_SUBTITLE#5*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#5) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#5.GetType() PC_MENU_ENTRY_TEMPLATE#5.AddChild(PC_ICON#5*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#5) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_PHYSICAL',0) PC_MENU_ENTRY_TEMPLATE#5.AddChild(PC_RING_PIC_MAGIC_PHYSICAL#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL#2) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#5.SetValue(803,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#5.AddChild(PC_DESCRIPTION#5*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#5) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#5) "
     "PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#5*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#5+18,itself) "
     "PC_SUB_LIST#3.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#5+18,itself) PC_SUB_LIST#3.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#5 let go PC_RING_PIC_MAGIC_PHYSICAL#2.end(1) PC_ICON#5 let go PC_SUBTITLE#5 let go end[246: 3=0 "
     "valid 1] end[246: 3=8 valid 1] PC_SPELL_ICON_FADED#5 let go PC_SPELL_ASSIGNMENT_ICON#5 let go PC_MENU_ENTRY_TEMPLATE#5 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#6.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#6.AddActionOnDropped([246: 3=9 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#6.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#6.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5209) PC_SPELL_ICON_FADED#6.SetGraphicIndex(5209) "
     "PC_MENU_ENTRY_TEMPLATE#6.AddChild(PC_SPELL_ASSIGNMENT_ICON#6*1) PC_MENU_ENTRY_TEMPLATE#6.AddChild(PC_SPELL_ICON_FADED#6*1) insert(9,0) {this+1b0=6} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#6.AddChild(PC_UNASSIGNED_SPELL_ICON#6*1) insert(9,0) {this+1a4=6} "
     "PC_UNASSIGNED_SPELL_ICON#6 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#6.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#6.AddChild(PC_SUBTITLE#6*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#6) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#6.GetType() PC_MENU_ENTRY_TEMPLATE#6.AddChild(PC_ICON#6*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#6) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) PC_MENU_ENTRY_TEMPLATE#6.AddChild(PC_RING_PIC_MAGIC_ATTACK#3*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#3) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#6.SetValue(801,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#6.AddChild(PC_DESCRIPTION#6*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#6) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#6) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#6*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#6+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#6+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#6 let go PC_RING_PIC_MAGIC_ATTACK#3.end(1) PC_ICON#6 let go PC_SUBTITLE#6 let go end[246: 3=0 "
     "valid 1] end[246: 3=9 valid 1] PC_SPELL_ICON_FADED#6 let go PC_SPELL_ASSIGNMENT_ICON#6 let go PC_MENU_ENTRY_TEMPLATE#6 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#7.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#7.AddActionOnDropped([246: 3=10 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#7.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#7.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5210) PC_SPELL_ICON_FADED#7.SetGraphicIndex(5210) "
     "PC_MENU_ENTRY_TEMPLATE#7.AddChild(PC_SPELL_ASSIGNMENT_ICON#7*1) PC_MENU_ENTRY_TEMPLATE#7.AddChild(PC_SPELL_ICON_FADED#7*1) insert(10,0) {this+1b0=7} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#7.AddChild(PC_UNASSIGNED_SPELL_ICON#7*1) insert(10,0) {this+1a4=7} "
     "PC_UNASSIGNED_SPELL_ICON#7 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#7.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#7.AddChild(PC_SUBTITLE#7*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#7) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#7.GetType() PC_MENU_ENTRY_TEMPLATE#7.AddChild(PC_ICON#7*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#7) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_SURROUND',0) PC_MENU_ENTRY_TEMPLATE#7.AddChild(PC_RING_PIC_MAGIC_SURROUND#5*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND#5) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#7.SetValue(802,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#7.AddChild(PC_DESCRIPTION#7*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#7) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#7) "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#7*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#7+18,itself) "
     "PC_SUB_LIST.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#7+18,itself) PC_SUB_LIST.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#7 let go PC_RING_PIC_MAGIC_SURROUND#5.end(1) PC_ICON#7 let go PC_SUBTITLE#7 let go end[246: 3=0 valid "
     "1] end[246: 3=10 valid 1] PC_SPELL_ICON_FADED#7 let go PC_SPELL_ASSIGNMENT_ICON#7 let go PC_MENU_ENTRY_TEMPLATE#7 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#8.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#8.AddActionOnDropped([246: 3=11 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#8.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#8.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5211) PC_SPELL_ICON_FADED#8.SetGraphicIndex(5211) "
     "PC_MENU_ENTRY_TEMPLATE#8.AddChild(PC_SPELL_ASSIGNMENT_ICON#8*1) PC_MENU_ENTRY_TEMPLATE#8.AddChild(PC_SPELL_ICON_FADED#8*1) insert(11,0) {this+1b0=8} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#8.AddChild(PC_UNASSIGNED_SPELL_ICON#8*1) insert(11,0) {this+1a4=8} "
     "PC_UNASSIGNED_SPELL_ICON#8 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#8.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#8.AddChild(PC_SUBTITLE#8*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#8) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#8.GetType() PC_MENU_ENTRY_TEMPLATE#8.AddChild(PC_ICON#8*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#8) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) PC_MENU_ENTRY_TEMPLATE#8.AddChild(PC_RING_PIC_MAGIC_ATTACK#4*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#4) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#8.SetValue(803,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#8.AddChild(PC_DESCRIPTION#8*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#8) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#8) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#8*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#8+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#8+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#8 let go PC_RING_PIC_MAGIC_ATTACK#4.end(1) PC_ICON#8 let go PC_SUBTITLE#8 let go end[246: 3=0 "
     "valid 1] end[246: 3=11 valid 1] PC_SPELL_ICON_FADED#8 let go PC_SPELL_ASSIGNMENT_ICON#8 let go PC_MENU_ENTRY_TEMPLATE#8 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#9.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#9.AddActionOnDropped([246: 3=12 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#9.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#9.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5212) PC_SPELL_ICON_FADED#9.SetGraphicIndex(5212) "
     "PC_MENU_ENTRY_TEMPLATE#9.AddChild(PC_SPELL_ASSIGNMENT_ICON#9*1) PC_MENU_ENTRY_TEMPLATE#9.AddChild(PC_SPELL_ICON_FADED#9*1) insert(12,0) {this+1b0=9} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#9.AddChild(PC_UNASSIGNED_SPELL_ICON#9*1) insert(12,0) {this+1a4=9} "
     "PC_UNASSIGNED_SPELL_ICON#9 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#9.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#9.AddChild(PC_SUBTITLE#9*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#9) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#9.GetType() PC_MENU_ENTRY_TEMPLATE#9.AddChild(PC_ICON#9*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#9) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) PC_MENU_ENTRY_TEMPLATE#9.AddChild(PC_RING_PIC_MAGIC_ATTACK#5*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#5) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#9.SetValue(801,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#9.AddChild(PC_DESCRIPTION#9*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#9) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#9) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#9*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#9+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#9+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#9 let go PC_RING_PIC_MAGIC_ATTACK#5.end(1) PC_ICON#9 let go PC_SUBTITLE#9 let go end[246: 3=0 "
     "valid 1] end[246: 3=12 valid 1] PC_SPELL_ICON_FADED#9 let go PC_SPELL_ASSIGNMENT_ICON#9 let go PC_MENU_ENTRY_TEMPLATE#9 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#10.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#10.AddActionOnDropped([246: 3=13 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#10.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#10.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5213) PC_SPELL_ICON_FADED#10.SetGraphicIndex(5213) "
     "PC_MENU_ENTRY_TEMPLATE#10.AddChild(PC_SPELL_ASSIGNMENT_ICON#10*1) PC_MENU_ENTRY_TEMPLATE#10.AddChild(PC_SPELL_ICON_FADED#10*1) insert(13,0) {this+1b0=10} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#10.AddChild(PC_UNASSIGNED_SPELL_ICON#10*1) insert(13,0) {this+1a4=10} "
     "PC_UNASSIGNED_SPELL_ICON#10 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#10.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#10.AddChild(PC_SUBTITLE#10*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#10) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#10.GetType() PC_MENU_ENTRY_TEMPLATE#10.AddChild(PC_ICON#10*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#10) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_PHYSICAL',0) PC_MENU_ENTRY_TEMPLATE#10.AddChild(PC_RING_PIC_MAGIC_PHYSICAL#3*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL#3) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#10.SetValue(802,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#10.AddChild(PC_DESCRIPTION#10*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#10) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#10) "
     "PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#10*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#10+18,itself) "
     "PC_SUB_LIST#3.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#10+18,itself) PC_SUB_LIST#3.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#10 let go PC_RING_PIC_MAGIC_PHYSICAL#3.end(1) PC_ICON#10 let go PC_SUBTITLE#10 let go end[246: "
     "3=0 valid 1] end[246: 3=13 valid 1] PC_SPELL_ICON_FADED#10 let go PC_SPELL_ASSIGNMENT_ICON#10 let go PC_MENU_ENTRY_TEMPLATE#10 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#11.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#11.AddActionOnDropped([246: 3=14 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#11.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#11.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5214) PC_SPELL_ICON_FADED#11.SetGraphicIndex(5214) "
     "PC_MENU_ENTRY_TEMPLATE#11.AddChild(PC_SPELL_ASSIGNMENT_ICON#11*1) PC_MENU_ENTRY_TEMPLATE#11.AddChild(PC_SPELL_ICON_FADED#11*1) insert(14,0) {this+1b0=11} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#11.AddChild(PC_UNASSIGNED_SPELL_ICON#11*1) insert(14,0) {this+1a4=11} "
     "PC_UNASSIGNED_SPELL_ICON#11 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#11.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#11.AddChild(PC_SUBTITLE#11*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#11) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#11.GetType() PC_MENU_ENTRY_TEMPLATE#11.AddChild(PC_ICON#11*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#11) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_PHYSICAL',0) PC_MENU_ENTRY_TEMPLATE#11.AddChild(PC_RING_PIC_MAGIC_PHYSICAL#4*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL#4) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#11.SetValue(803,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#11.AddChild(PC_DESCRIPTION#11*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#11) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#11) "
     "PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#11*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#11+18,itself) "
     "PC_SUB_LIST#3.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#11+18,itself) PC_SUB_LIST#3.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#11 let go PC_RING_PIC_MAGIC_PHYSICAL#4.end(1) PC_ICON#11 let go PC_SUBTITLE#11 let go end[246: "
     "3=0 valid 1] end[246: 3=14 valid 1] PC_SPELL_ICON_FADED#11 let go PC_SPELL_ASSIGNMENT_ICON#11 let go PC_MENU_ENTRY_TEMPLATE#11 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#12.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#12.AddActionOnDropped([246: 3=15 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#12.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#12.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5215) PC_SPELL_ICON_FADED#12.SetGraphicIndex(5215) "
     "PC_MENU_ENTRY_TEMPLATE#12.AddChild(PC_SPELL_ASSIGNMENT_ICON#12*1) PC_MENU_ENTRY_TEMPLATE#12.AddChild(PC_SPELL_ICON_FADED#12*1) insert(15,0) {this+1b0=12} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#12.AddChild(PC_UNASSIGNED_SPELL_ICON#12*1) insert(15,0) {this+1a4=12} "
     "PC_UNASSIGNED_SPELL_ICON#12 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#12.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#12.AddChild(PC_SUBTITLE#12*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#12) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#12.GetType() PC_MENU_ENTRY_TEMPLATE#12.AddChild(PC_ICON#12*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#12) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_PHYSICAL',0) PC_MENU_ENTRY_TEMPLATE#12.AddChild(PC_RING_PIC_MAGIC_PHYSICAL#5*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL#5) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#12.SetValue(801,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#12.AddChild(PC_DESCRIPTION#12*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#12) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#12) "
     "PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#12*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#12+18,itself) "
     "PC_SUB_LIST#3.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#12+18,itself) PC_SUB_LIST#3.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#12 let go PC_RING_PIC_MAGIC_PHYSICAL#5.end(1) PC_ICON#12 let go PC_SUBTITLE#12 let go end[246: "
     "3=0 valid 1] end[246: 3=15 valid 1] PC_SPELL_ICON_FADED#12 let go PC_SPELL_ASSIGNMENT_ICON#12 let go PC_MENU_ENTRY_TEMPLATE#12 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#13.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#13.AddActionOnDropped([246: 3=16 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#13.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#13.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5216) PC_SPELL_ICON_FADED#13.SetGraphicIndex(5216) "
     "PC_MENU_ENTRY_TEMPLATE#13.AddChild(PC_SPELL_ASSIGNMENT_ICON#13*1) PC_MENU_ENTRY_TEMPLATE#13.AddChild(PC_SPELL_ICON_FADED#13*1) insert(16,0) {this+1b0=13} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#13.AddChild(PC_UNASSIGNED_SPELL_ICON#13*1) insert(16,0) {this+1a4=13} "
     "PC_UNASSIGNED_SPELL_ICON#13 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#13.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#13.AddChild(PC_SUBTITLE#13*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#13) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#13.GetType() PC_MENU_ENTRY_TEMPLATE#13.AddChild(PC_ICON#13*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#13) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) PC_MENU_ENTRY_TEMPLATE#13.AddChild(PC_RING_PIC_MAGIC_ATTACK#6*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#6) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#13.SetValue(802,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#13.AddChild(PC_DESCRIPTION#13*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#13) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#13) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#13*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#13+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#13+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#13 let go PC_RING_PIC_MAGIC_ATTACK#6.end(1) PC_ICON#13 let go PC_SUBTITLE#13 let go end[246: 3=0 "
     "valid 1] end[246: 3=16 valid 1] PC_SPELL_ICON_FADED#13 let go PC_SPELL_ASSIGNMENT_ICON#13 let go PC_MENU_ENTRY_TEMPLATE#13 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#14.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#14.AddActionOnDropped([246: 3=17 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#14.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#14.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5217) PC_SPELL_ICON_FADED#14.SetGraphicIndex(5217) "
     "PC_MENU_ENTRY_TEMPLATE#14.AddChild(PC_SPELL_ASSIGNMENT_ICON#14*1) PC_MENU_ENTRY_TEMPLATE#14.AddChild(PC_SPELL_ICON_FADED#14*1) insert(17,0) {this+1b0=14} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#14.AddChild(PC_UNASSIGNED_SPELL_ICON#14*1) insert(17,0) {this+1a4=14} "
     "PC_UNASSIGNED_SPELL_ICON#14 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#14.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#14.AddChild(PC_SUBTITLE#14*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#14) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#14.GetType() PC_MENU_ENTRY_TEMPLATE#14.AddChild(PC_ICON#14*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#14) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_PHYSICAL',0) PC_MENU_ENTRY_TEMPLATE#14.AddChild(PC_RING_PIC_MAGIC_PHYSICAL#6*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL#6) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#14.SetValue(803,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#14.AddChild(PC_DESCRIPTION#14*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#14) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#14) "
     "PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#14*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#14+18,itself) "
     "PC_SUB_LIST#3.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#14+18,itself) PC_SUB_LIST#3.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#14 let go PC_RING_PIC_MAGIC_PHYSICAL#6.end(1) PC_ICON#14 let go PC_SUBTITLE#14 let go end[246: "
     "3=0 valid 1] end[246: 3=17 valid 1] PC_SPELL_ICON_FADED#14 let go PC_SPELL_ASSIGNMENT_ICON#14 let go PC_MENU_ENTRY_TEMPLATE#14 let go "
     "GetInstance.CreateMenuEntryComponent('',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON#15.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON#15.AddActionOnDropped([246: 3=19 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON#15.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON#15.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5219) PC_SPELL_ICON_FADED#15.SetGraphicIndex(5219) "
     "PC_MENU_ENTRY_TEMPLATE#15.AddChild(PC_SPELL_ASSIGNMENT_ICON#15*1) PC_MENU_ENTRY_TEMPLATE#15.AddChild(PC_SPELL_ICON_FADED#15*1) insert(19,0) {this+1b0=15} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) PC_MENU_ENTRY_TEMPLATE#15.AddChild(PC_UNASSIGNED_SPELL_ICON#15*1) insert(19,0) {this+1a4=15} "
     "PC_UNASSIGNED_SPELL_ICON#15 let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#15.SetValue('',1,1) PC_MENU_ENTRY_TEMPLATE#15.AddChild(PC_SUBTITLE#15*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#15) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#15.GetType() PC_MENU_ENTRY_TEMPLATE#15.AddChild(PC_ICON#15*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#15) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) PC_MENU_ENTRY_TEMPLATE#15.AddChild(PC_RING_PIC_MAGIC_ATTACK#7*1) "
     "PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#7) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#15.SetValue(802,'',1) "
     "PC_MENU_ENTRY_TEMPLATE#15.AddChild(PC_DESCRIPTION#15*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#15) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#15) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(PC_MENU_ENTRY_TEMPLATE#15*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#15+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON#15+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 "
     "valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION#15 let go PC_RING_PIC_MAGIC_ATTACK#7.end(1) PC_ICON#15 let go PC_SUBTITLE#15 let go end[246: 3=0 "
     "valid 1] end[246: 3=19 valid 1] PC_SPELL_ICON_FADED#15 let go PC_SPELL_ASSIGNMENT_ICON#15 let go PC_MENU_ENTRY_TEMPLATE#15 let go "
     "GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).AddChild(PC_SUB_LIST#2*1) "
     "GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).FindChild('UI_MENU_ENTRY_ATTACK_SPELLS_TEXT') number(6) GetXString() UI_MENU_ENTRY_ATTACK_SPELLS_TEXT.GetValue() "
     "UI_MENU_ENTRY_ATTACK_SPELLS_TEXT.SetValue('SpellsGetXString6',1,1) GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).FindChild('PC_SUBTITLE_ATTACK_SPELLS') number(6) "
     "GetXString() PC_SUBTITLE_ATTACK_SPELLS.GetValue() PC_SUBTITLE_ATTACK_SPELLS.SetValue('SpellsGetXString6',1,1) PC_SUB_LIST#2 let go "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).AddChild(PC_SUB_LIST*1) "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).FindChild('UI_MENU_ENTRY_SURROUND_SPELLS_TEXT') number(4) GetXString() UI_MENU_ENTRY_SURROUND_SPELLS_TEXT.GetValue() "
     "UI_MENU_ENTRY_SURROUND_SPELLS_TEXT.SetValue('SpellsGetXString4',1,1) GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).FindChild('PC_SUBTITLE_SURROUND_SPELLS') number(4) "
     "GetXString() PC_SUBTITLE_SURROUND_SPELLS.GetValue() PC_SUBTITLE_SURROUND_SPELLS.SetValue('SpellsGetXString4',1,1) PC_SUB_LIST let go "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).AddChild(PC_SUB_LIST#3*1) "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).FindChild('UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT') number(5) GetXString() UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT.GetValue() "
     "UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT.SetValue('SpellsGetXString5',1,1) GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).FindChild('PC_SUBTITLE_PHYSICAL_SPELLS') number(5) "
     "GetXString() PC_SUBTITLE_PHYSICAL_SPELLS.GetValue() PC_SUBTITLE_PHYSICAL_SPELLS.SetValue('SpellsGetXString5',1,1) PC_SUB_LIST#3 let go PC_POSITION_DUMMY_BOTTOM_LEFT let "
     "go PC_POSITION_DUMMY_BOTTOM_RIGHT let go = PC_MAGIC_CATEGORIES received <3 0 3 0 0 0> of 12 assigned <3 0> of 12 saved <3 0> of 12 lists(3) 0:PC_SUB_LIST#2 1:PC_SUB_LIST "
     "2:PC_SUB_LIST#3 unassigned(15) 1:PC_UNASSIGNED_SPELL_ICON 2:PC_UNASSIGNED_SPELL_ICON#2 6:PC_UNASSIGNED_SPELL_ICON#3 7:PC_UNASSIGNED_SPELL_ICON#4 "
     "8:PC_UNASSIGNED_SPELL_ICON#5 9:PC_UNASSIGNED_SPELL_ICON#6 10:PC_UNASSIGNED_SPELL_ICON#7 11:PC_UNASSIGNED_SPELL_ICON#8 12:PC_UNASSIGNED_SPELL_ICON#9 "
     "13:PC_UNASSIGNED_SPELL_ICON#10 14:PC_UNASSIGNED_SPELL_ICON#11 15:PC_UNASSIGNED_SPELL_ICON#12 16:PC_UNASSIGNED_SPELL_ICON#13 17:PC_UNASSIGNED_SPELL_ICON#14 "
     "19:PC_UNASSIGNED_SPELL_ICON#15 entries(15) 1:PC_MENU_ENTRY_TEMPLATE 2:PC_MENU_ENTRY_TEMPLATE#2 6:PC_MENU_ENTRY_TEMPLATE#3 7:PC_MENU_ENTRY_TEMPLATE#4 "
     "8:PC_MENU_ENTRY_TEMPLATE#5 9:PC_MENU_ENTRY_TEMPLATE#6 10:PC_MENU_ENTRY_TEMPLATE#7 11:PC_MENU_ENTRY_TEMPLATE#8 12:PC_MENU_ENTRY_TEMPLATE#9 13:PC_MENU_ENTRY_TEMPLATE#10 "
     "14:PC_MENU_ENTRY_TEMPLATE#11 15:PC_MENU_ENTRY_TEMPLATE#12 16:PC_MENU_ENTRY_TEMPLATE#13 17:PC_MENU_ENTRY_TEMPLATE#14 19:PC_MENU_ENTRY_TEMPLATE#15 quick <0> of 4 ", { "def30@42342 ", "def30@140 def30@140 def201@8099 def202@10317 def206@12561 def207@14799 def208@17047 def209@19291 def210@21542 def211@23784 def212@26030 def213@28306 def214@30597 "
     "def215@32888 def216@35173 def217@37462 def219@39747 " } }, // all others, more received than there are places, no experience part
    { "GetGlobalIndexFromClassIndex=30;PC_UI_FRAME=0;PC_DESCRIPTION_VIEWPORT=0;PC_SPELL_CONTAINMENT_2=0;PC_EXPRESSION_ITEM_CONTAINMENT_3=0", 16, "the parent.FindChild('PC_UI_FRAME') PeekComponent() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) {this+180=+10 of mem} "
     "{this+18c=+10 of mem} clear 1 {this+198=0} GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST.InitialiseOffsets(1) "
     "GetInstance.CreateComponent('PC_TITLE_PHYSICAL',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_PHYSICAL*1) insert(2,0) {this+198=1} PC_TITLE_PHYSICAL let go "
     "GetInstance.CreateComponent('PC_MAGIC_CATEGORIES',0) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_RIGHT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_RIGHT*1) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_RIGHT.AddPositionChild(PC_SPELL_CONTAINMENT_CONTAINER) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_LEFT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_LEFT*1) PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_LEFT.AddPositionChild(PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER) GFIntToCharString(1) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddAction([285: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([252: 5=0 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(61) def61.Part('CAbilityDef') GetPDefFromGlobalIndex(161) end[252: 5=0 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [329: 3=4161 3=0 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([329: 3=4161 3=0 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[329: 3=4161 3=0 valid 1] end[245: 5=25 valid 1] "
     "end[246: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[285: 5=0 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(2) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2).AddAction([285: 5=1 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_INSIDE_CONTAINER',0) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2).AddChild(PC_EXPRESSION_ITEM_INSIDE_CONTAINER*1) "
     "PC_EXPRESSION_ITEM_INSIDE_CONTAINER let go end[285: 5=1 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(3) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddAction([285: 5=2 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(2) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([252: 5=2 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(62) def62.Part('CAbilityDef') GetPDefFromGlobalIndex(162) end[252: 5=2 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [329: 3=4162 3=2 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDropped([329: 3=4162 3=2 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2*1) end[329: 3=4162 3=2 valid 1] end[245: 5=25 valid 1] "
     "end[246: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2 let go end[285: 5=2 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] "
     "GFIntToCharString(1) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(1)') [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddAction([244: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) [248: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([248: 5=0 valid 1]*1) end[248: 5=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 3=0 valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: 5=25 valid 1] end[246: 3=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[244: 5=0 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(2) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(2)') [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(2).AddAction([244: 5=1 valid 1]*1) end[244: 5=1 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(3) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(3)') [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(3).AddAction([244: 5=2 valid 1]*1) end[244: 5=2 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(4) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(4)') [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(4).AddAction([244: 5=3 valid 1]*1) end[244: 5=3 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] the "
     "parent.FindChild('PC_DESCRIPTION_VIEWPORT') clear 1 {this+1a4=0} clear 1 {this+1b0=0} experience.GetExperienceAbilityName(4) number(2) "
     "texts.GetTextBySymbol('TEXT_GUI_MENU_LEVEL') number(2) GetInstance.CreateMenuEntryComponent('experience.GetExperienceAbility(4) "
     "2',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON',0) "
     "PC_SPELL_ASSIGNMENT_ICON.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') GetInstance.CreateComponent('PC_SPELL_ICON_FADED',0) "
     "PC_SPELL_ASSIGNMENT_ICON.AddActionOnDropped([246: 3=4 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) "
     "PC_SPELL_ASSIGNMENT_ICON.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5204) PC_SPELL_ICON_FADED.SetGraphicIndex(5204) "
     "experience.GetExperienceAbility(4) 2.AddChild(PC_SPELL_ASSIGNMENT_ICON*1) experience.GetExperienceAbility(4) 2.AddChild(PC_SPELL_ICON_FADED*1) insert(4,0) {this+1b0=1} "
     "GetInstance.CreateComponent('PC_UNASSIGNED_SPELL_ICON',0) experience.GetExperienceAbility(4) 2.AddChild(PC_UNASSIGNED_SPELL_ICON*1) insert(4,0) {this+1a4=1} "
     "PC_UNASSIGNED_SPELL_ICON let go GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE.SetValue('experience.GetExperienceAbility(4) - TEXT_GUI_MENU_LEVEL 2',1,1) "
     "experience.GetExperienceAbility(4) 2.AddChild(PC_SUBTITLE*2) GetInstance.CreateComponent('PC_ICON',0) PC_ICON.GetType() experience.GetExperienceAbility(4) "
     "2.AddChild(PC_ICON*1) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_PHYSICAL',0) experience.GetExperienceAbility(4) 2.AddChild(PC_RING_PIC_MAGIC_PHYSICAL*1) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.SetValue(802,'',1) experience.GetExperienceAbility(4) 2.AddChild(PC_DESCRIPTION*1) "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(4) 2*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) "
     "PC_SUB_LIST.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION let go PC_RING_PIC_MAGIC_PHYSICAL.end(1) PC_ICON let go PC_SUBTITLE let go end[246: 3=0 valid 1] "
     "end[246: 3=4 valid 1] PC_SPELL_ICON_FADED let go PC_SPELL_ASSIGNMENT_ICON let go experience.GetExperienceAbility(4) 2 let go "
     "GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).AddChild(PC_SUB_LIST*1) "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).FindChild('UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT') number(1) GetXString() UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT.GetValue() "
     "UI_MENU_ENTRY_PHYSICAL_SPELLS_TEXT.SetValue('SpellsGetXString1',1,1) GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).FindChild('PC_SUBTITLE_PHYSICAL_SPELLS') number(1) "
     "GetXString() PC_SUBTITLE_PHYSICAL_SPELLS.GetValue() PC_SUBTITLE_PHYSICAL_SPELLS.SetValue('SpellsGetXString1',1,1) PC_SUB_LIST let go PC_POSITION_DUMMY_BOTTOM_LEFT let go "
     "PC_POSITION_DUMMY_BOTTOM_RIGHT let go = PC_MAGIC_CATEGORIES received <3> of 12 assigned <3 0 0 0> of 12 saved <3 0 0 0> of 12 lists(1) 2:PC_SUB_LIST unassigned(1) "
     "4:PC_UNASSIGNED_SPELL_ICON entries(1) 4:experience.GetExperienceAbility(4) 2 quick <61 0 62> of 4 ", { "def161@2951 def61@2951 def162@5848 def62@5848 def30@12911 ", "def30@140 def30@140 def61@2264 def161@2318 def161@2318 def62@5153 def162@5207 def162@5207 def204@11106 " } }, // one ability; no frame, no window, a place missing
    { "GetGlobalIndexFromClassIndex=30;UI_SELECTION_ARROW_RIGHT=0,1,1;PC_SPELL_ASSIGNMENT_ICON_SPRITE=0", 32, "the parent.FindChild('PC_UI_FRAME') PeekComponent() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) {this+180=+10 of mem} "
     "{this+18c=+10 of mem} clear 1 {this+198=0} GetInstance.CreateComponent('PC_MAGIC_CATEGORIES',0) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_RIGHT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_RIGHT*1) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_RIGHT.AddPositionChild(PC_SPELL_CONTAINMENT_CONTAINER) GetInstance.CreateComponent('PC_POSITION_DUMMY_BOTTOM_LEFT',0) "
     "PC_MAGIC_CATEGORIES.AddNonScrollingChild(PC_POSITION_DUMMY_BOTTOM_LEFT*1) PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER') "
     "PC_POSITION_DUMMY_BOTTOM_LEFT.AddPositionChild(PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER) GFIntToCharString(1) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddAction([285: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([252: 5=0 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(61) def61.Part('CAbilityDef') GetPDefFromGlobalIndex(161) end[252: 5=0 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [329: 3=4161 3=0 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([329: 3=4161 3=0 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[329: 3=4161 3=0 valid 1] end[245: 5=25 valid 1] "
     "end[246: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[285: 5=0 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(2) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2).AddAction([285: 5=1 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_INSIDE_CONTAINER',0) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(2).AddChild(PC_EXPRESSION_ITEM_INSIDE_CONTAINER*1) "
     "PC_EXPRESSION_ITEM_INSIDE_CONTAINER let go end[285: 5=1 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(3) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)') [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [285: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddAction([285: 5=2 valid 1]*1) "
     "GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(2) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([252: 5=2 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(62) def62.Part('CAbilityDef') GetPDefFromGlobalIndex(162) end[252: 5=2 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [329: 3=4162 3=2 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDropped([329: 3=4162 3=2 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2*1) end[329: 3=4162 3=2 valid 1] end[245: 5=25 valid 1] "
     "end[246: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2 let go end[285: 5=2 valid 1] end[245: 5=30 valid 1] end[245: 5=25 valid 1] "
     "GFIntToCharString(1) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(1)') [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddAction([244: 5=0 valid 1]*1) end[244: 5=0 valid 1] "
     "end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(2) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(2)') [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(2)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(2).AddAction([244: 5=1 valid 1]*1) end[244: 5=1 valid 1] "
     "end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(3) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(3)') [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(3)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(3).AddAction([244: 5=2 valid 1]*1) end[244: 5=2 valid 1] "
     "end[245: 5=30 valid 1] end[245: 5=25 valid 1] GFIntToCharString(4) PC_MAGIC_CATEGORIES.FindChild('PC_SPELL_CONTAINMENT_GFIntToCharString(4)') [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(4)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(4).AddAction([244: 5=3 valid 1]*1) end[244: 5=3 valid 1] "
     "end[245: 5=30 valid 1] end[245: 5=25 valid 1] the parent.FindChild('PC_DESCRIPTION_VIEWPORT') PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_ATTACK_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_ATTACK_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_PHYSICAL_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_PHYSICAL_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_SURROUND_SPELLS') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION_SURROUND_SPELLS) PC_MAGIC_CATEGORIES.FindChild('PC_TITLE_MAGIC_CATEGORIES') "
     "PC_UI_FRAME.AddPositionChild(PC_TITLE_MAGIC_CATEGORIES) PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_ATTACK') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_ATTACK_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_ATTACK_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_ATTACK_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_ATTACK_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_SURROUND') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_SURROUND) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_SURROUND_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_SURROUND_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_SURROUND_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_SURROUND_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_RING_PIC_MAGIC_PHYSICAL') PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_PHYSICAL) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_SUBTITLE_PHYSICAL_SPELLS') PC_UI_FRAME.AddPositionChild(PC_SUBTITLE_PHYSICAL_SPELLS) "
     "PC_MAGIC_CATEGORIES.FindChild('PC_DESCRIPTION_PHYSICAL_SPELLS') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_PHYSICAL_SPELLS) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) clear 1 {this+1a4=0} clear 1 {this+1b0=0} GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES) "
     "GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).MakeUnavailable() GetMenuEntryFromCategory(0,PC_MAGIC_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(1,PC_MAGIC_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES) GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).MakeUnavailable() "
     "GetMenuEntryFromCategory(2,PC_MAGIC_CATEGORIES).FindChild('UI_SELECTION_ARROW_RIGHT') UI_SELECTION_ARROW_RIGHT.SetDeletion(1) PC_POSITION_DUMMY_BOTTOM_LEFT let go "
     "PC_POSITION_DUMMY_BOTTOM_RIGHT let go = PC_MAGIC_CATEGORIES received <> of 12 assigned <0 0 0 0> of 12 saved <0 0 0 0> of 12 lists(0) unassigned(0) entries(0) quick <61 "
     "0 62> of 4 ", { "def161@2718 def61@2718 def162@5615 def62@5615 def30@10650 ", "def30@140 def30@140 def61@2031 def161@2085 def161@2085 def62@4920 def162@4974 def162@4974 " } }, // no ability at all
};
// The same cases when one call of new finds no memory: { case, number of the call, characters that stay at the start and at the end of the log, what stands between them }.
struct Lack { int at, call, head, tail; const char* log; };
static const Lack g_lacks[] = {
    { 0, 2, 1929, 21809, "none valid 1]*1) [245: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) "
     "[285: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddAction([285: 5=0 valid "
     "1]*1) GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([252: 5=0 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(61) def61.Part('CAbilityDef') end[252: 5=0 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([253: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [327: 3=61 3=0 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: 3=61 3=0 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: 3=61 3=0 valid 1] end[245: 5=25 valid 1] "
     "end[253: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[285: 5=0 valid 1] end[245: 5=30 valid 1] end[245: none" },
    { 0, 4, 2081, 21832, "none valid 1]*1) [285: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddAction([285: 5=0 valid 1]*1) GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([252: 5=0 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(61) def61.Part('CAbilityDef') end[252: 5=0 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([253: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [327: 3=61 3=0 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: 3=61 3=0 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: 3=61 3=0 valid 1] end[245: 5=25 valid 1] "
     "end[253: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[285: 5=0 valid 1] end[245: none" },
    { 0, 6, 2255, 21855, "none valid 1]*1) GetInstance.CreateComponent('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE') inventory.GetQuickAccessItemGraphicIndex(0) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(7) [252: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([252: 5=0 valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() "
     "PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(61) def61.Part('CAbilityDef') end[252: 5=0 valid 1] "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([253: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [327: 3=61 3=0 valid "
     "1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: 3=61 3=0 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: 3=61 3=0 valid 1] end[245: 5=25 valid 1] "
     "end[253: 3=0 valid 1] PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[285: none" },
    { 0, 8, 2741, 22563, "none valid 1]*1) PeekComponent() PeekComponent.PeekDefinitionManager() PeekComponent.PeekDefinitionManager.GetPDefFromGlobalIndex(61) def61.Part('CAbilityDef') end[252: "
     "none" },
    { 0, 11, 3006, 21936, "none valid 1]*1) [245: valid 1]*1.AddParam(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) "
     "[327: 3=61 3=0 valid 1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: "
     "3=61 3=0 valid 1]*1) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: 3=61 3=0 valid 1] "
     "end[245: 5=25 valid 1] end[253: none" },
    { 0, 13, 3157, 21958, "none valid 1]*1) [327: 3=61 3=0 valid 1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) "
     "PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: 3=61 3=0 valid 1]*1) "
     "PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: 3=61 3=0 valid 1] end[245: none" },
    { 0, 15, 3180, 21985, "none 3=0 valid 1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: none 3=0 "
     "valid 1]*1) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: none" },
    { 0, 16, 3185, 21981, "none valid 1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([327: 3=61 none "
     "valid 1]*1) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(1).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[327: 3=61 none" },
    { 0, 37, 6065, 19090, "none 3=2 valid 1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDropped([329: none "
     "3=2 valid 1]*1) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2*1) end[329: none" },
    { 0, 38, 6072, 19086, "none valid 1].AddParam(PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3)+18) PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2.AddActionOnDropped([329: 3=4001 none "
     "valid 1]*1) PC_EXPRESSION_ITEM_CONTAINMENT_GFIntToCharString(3).AddChild(PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER#2*1) end[329: 3=4001 none" },
    { 0, 40, 6794, 17291, "none valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=30 valid 1]*1) [244: "
     "valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddAction([244: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) [248: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([248: 5=0 valid 1]*1) end[248: 5=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 3=0 valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: 5=25 valid 1] end[246: 3=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[244: 5=0 valid 1] end[245: 5=30 valid 1] end[245: none" },
    { 0, 42, 6936, 17314, "none valid 1]*1) [244: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddAction([244: 5=0 valid 1]*1) "
     "GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) [248: valid 1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([248: 5=0 valid 1]*1) end[248: 5=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) "
     "PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 3=0 valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: 5=25 valid 1] end[246: 3=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[244: 5=0 valid 1] end[245: none" },
    { 0, 44, 7090, 17337, "none valid 1]*1) GetInstance.CreateComponent('PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER',0) "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.FindChild('PC_SPELL_ASSIGNMENT_ICON_SPRITE') PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) [248: valid "
     "1]*1.AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18,itself) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([248: 5=0 valid 1]*1) end[248: 5=0 "
     "valid 1] PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) [245: valid "
     "1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 3=0 valid "
     "1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: 5=25 valid 1] end[246: 3=0 valid 1] "
     "PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER let go end[244: none" },
    { 0, 46, 7475, 17972, "none valid 1]*1) end[248: none" },
    { 0, 49, 7587, 17408, "none valid 1]*1) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER+18,itself) PC_MAGIC_CATEGORIES.AddActionOnSelected([245: 5=25 valid 1]*1) [328: 3=3 "
     "3=0 valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: 5=25 valid 1] end[246: none" },
    { 0, 51, 7728, 17430, "none valid 1]*1) [328: 3=3 3=0 valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 3=0 "
     "valid 1]*1) PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 3=0 valid 1] end[245: none" },
    { 0, 53, 7751, 17457, "none 3=0 valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: none 3=0 valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: none" },
    { 0, 54, 7755, 17453, "none valid 1].AddParam(PC_SPELL_CONTAINMENT_GFIntToCharString(1)+18) PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER.AddActionOnDropped([328: 3=3 none valid 1]*1) "
     "PC_SPELL_CONTAINMENT_GFIntToCharString(1).AddChild(PC_SPELL_ASSIGNMENT_ICON_INSIDE_CONTAINER*1) end[328: 3=3 none" },
    { 0, 84, 13572, 10147, "none valid 1]*1) PC_SPELL_ASSIGNMENT_ICON.AddActionOnDroppedNowhere([246: 3=0 valid 1]*1) PC_SPELL_ASSIGNMENT_ICON.SetSnapBackIfDroppedNowhere(0) "
     "PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) PC_SPELL_ICON_FADED.SetGraphicIndex(5203) experience.GetExperienceAbility(3) 1.AddChild(PC_SPELL_ASSIGNMENT_ICON*1) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_SPELL_ICON_FADED*1) insert(3,0) {this+1b0=1} GetInstance.CreateComponent('PC_SUBTITLE',0) "
     "PC_SUBTITLE.SetValue('experience.GetExperienceAbility(3) - TEXT_GUI_MENU_LEVEL 1',1,1) experience.GetExperienceAbility(3) 1.AddChild(PC_SUBTITLE*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) GetInstance.CreateComponent('PC_ICON',0) PC_ICON.GetType() PC_ICON.SetGraphicIndex(5203) experience.GetExperienceAbility(3) "
     "1.AddChild(PC_ICON*1) PC_UI_FRAME.AddPositionChild(PC_ICON) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) experience.GetExperienceAbility(3) "
     "1.AddChild(PC_RING_PIC_MAGIC_ATTACK#2*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#2) GetInstance.CreateComponent('PC_DESCRIPTION',0) "
     "PC_DESCRIPTION.SetValue(801,'',1) experience.GetExperienceAbility(3) 1.AddChild(PC_DESCRIPTION*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(3) 1*2) [245: valid "
     "1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) "
     "PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 valid 1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION let go PC_RING_PIC_MAGIC_ATTACK#2.end(1) PC_ICON "
     "let go PC_SUBTITLE let go end[246: 3=0 valid 1] end[246: none" },
    { 0, 86, 13645, 10169, "none valid 1]*1) PC_SPELL_ASSIGNMENT_ICON.SetSnapBackIfDroppedNowhere(0) PC_SPELL_ASSIGNMENT_ICON_SPRITE.SetGraphicIndex(5203) PC_SPELL_ICON_FADED.SetGraphicIndex(5203) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_SPELL_ASSIGNMENT_ICON*1) experience.GetExperienceAbility(3) 1.AddChild(PC_SPELL_ICON_FADED*1) insert(3,0) {this+1b0=1} "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE.SetValue('experience.GetExperienceAbility(3) - TEXT_GUI_MENU_LEVEL 1',1,1) experience.GetExperienceAbility(3) "
     "1.AddChild(PC_SUBTITLE*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) GetInstance.CreateComponent('PC_ICON',0) PC_ICON.GetType() PC_ICON.SetGraphicIndex(5203) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_ICON*1) PC_UI_FRAME.AddPositionChild(PC_ICON) GetInstance.CreateComponent('PC_RING_PIC_MAGIC_ATTACK',0) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_RING_PIC_MAGIC_ATTACK#2*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#2) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.SetValue(801,'',1) experience.GetExperienceAbility(3) 1.AddChild(PC_DESCRIPTION*1) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(3) 1*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION let go PC_RING_PIC_MAGIC_ATTACK#2.end(1) PC_ICON let go PC_SUBTITLE let go end[246: none" },
    { 0, 87, 14530, 10216, ") PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MAGIC_ATTACK#2) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.SetValue(801,'',1) "
     "experience.GetExperienceAbility(3) 1.AddChild(PC_DESCRIPTION*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(experience.GetExperienceAbility(3) 1*2) [245: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) "
     "PC_SUB_LIST#2.AddActionOnSelected([245: 5=25 valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 valid "
     "1]*1) end[249: 5=25 valid 1] end[245: 5=25 valid 1] PC_DESCRIPTION let go" },
    { 0, 89, 15022, 10281, "none valid 1]*1) [249: valid 1]*1.AddParam(PC_SPELL_ASSIGNMENT_ICON+18,itself) PC_SUB_LIST#2.AddActionOnInactive([249: 5=25 valid 1]*1) end[249: 5=25 valid 1] end[245: "
     "none" },
    { 0, 91, 15141, 10304, "none valid 1]*1) end[249: none" },
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); g_new = 0; g_ends[0] = 0; int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Object* hero = Make("hero", 0x240); FIELD(self, 4, D) = (D)hero->at; Object* parent = Make("the parent", 0x400, t_CComponent); D exp = Has(hero, 22, "experience", !(set & 1)); (void)exp; D inv = Has(hero, 17, "inventory"); static D quick[3]; NewWords((D)quick, 4, set & 2 ? 1 : 3, set & 2 ? 0 : 61, 0, 62); FIELD(inv, 0x148, D) = quick[0]; FIELD(inv, 0x14c, D) = quick[1]; FIELD(inv, 0x150, D) = quick[2];
    Object* abilities = Make("abilities", 160); FIELD(self, 0x160, D) = (D)abilities->at; FIELD(self, 0x164, D) = FIELD(self, 0x168, D) = (D)abilities->at + 160; const char* have = set >> 4 == 0 ? "3 4 5 18" : set >> 4 == 1 ? "4" : set >> 4 == 2 ? "" : "1 2 6 7 8 9 10 11 12 13 14 15 16 17 19"; for (int k = 0; k < 20; ++k) { char b[8]; sprintf(b, " %d ", k); char all[80]; sprintf(all, " %s ", have); bool got = strstr(all, b) != 0; FIELD(abilities->at, 8 * k, long) = got ? k % 3 : -1; FIELD(abilities->at, 8 * k + 4, D) = got || k == 3 ? Def(k + 200) : 0; }
    D* v = (D*)(self + 0x154); NewWords(self + 0x154, 12, 0); for (const char* c = set >> 4 == 1 ? "3" : set >> 4 == 2 ? "" : "3 0 3 0 0 0"; *c; ++c) if (*c != ' ') { *(D*)v[1] = *c - '0'; v[1] += 4; } NewWords(self + 0x17c, 12, 2, 8, 9); NewWords(self + 0x188, 12, 1, 7); Give(Take(64)); for (int m = 0x194; m <= 0x1ac; m += 12) { TreeHead(self + m); TreeAdd(self + m, 2, 24); }
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A1 a = { { (D)parent->at } }; D r = Subject(self, 0, a); Put("= "); Value(r, 0); Put(" "); } g_inside = false; Look(); AllStates(); EndWords(self + 0x154, "received"); EndWords(self + 0x17c, "assigned"); EndWords(self + 0x188, "saved"); static const char* maps[] = { "lists", "unassigned", "entries" }; for (int m = 0; m < 3; ++m) EndTree(self + 0x194 + 12 * m, maps[m], 1); EndWords((D)quick, "quick"); for (int k = 0; k < 20; ++k) Release(FIELD(abilities->at, 8 * k + 4, D)); CHECK(g_pointers == 0); g_pointers = 0;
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
    for (i = 0; i < 153; ++i) t_CDraggable[i] = (void*)Trap;
    t_Manager[0] = (void*)SetEvent;
    t_Observer[3] = (void*)ObserveEvent;
    t_CComponent[1] = (void*)Update;
    t_CComponent[3] = (void*)FindChild;
    t_CComponent[14] = (void*)GetColour;
    t_CComponent[59] = (void*)AddChild;
    t_CComponent[62] = (void*)SetDeletion;
    t_CComponent[65] = (void*)GetType;
    t_CComponent[66] = (void*)AddAction;
    t_CComponent[67] = (void*)AddActionOnSelected;
    t_CComponent[70] = (void*)AddActionOnInactive;
    t_CComponent[74] = (void*)AddActionOnDropped;
    t_CComponent[75] = (void*)AddActionOnDroppedNowhere;
    t_CComponent[92] = (void*)MakeUnavailable;
    t_CComponent[124] = (void*)AddPositionChild;
    t_CZoomingComponent[1] = (void*)Update_2;
    t_CZoomingComponent[3] = (void*)FindChild;
    t_CZoomingComponent[14] = (void*)GetColour;
    t_CZoomingComponent[59] = (void*)AddChild;
    t_CZoomingComponent[62] = (void*)SetDeletion;
    t_CZoomingComponent[65] = (void*)GetType;
    t_CZoomingComponent[66] = (void*)AddAction;
    t_CZoomingComponent[67] = (void*)AddActionOnSelected;
    t_CZoomingComponent[70] = (void*)AddActionOnInactive;
    t_CZoomingComponent[74] = (void*)AddActionOnDropped;
    t_CZoomingComponent[75] = (void*)AddActionOnDroppedNowhere;
    t_CZoomingComponent[92] = (void*)MakeUnavailable;
    t_CZoomingComponent[124] = (void*)AddPositionChild;
    t_CZoomingComponent[142] = (void*)Pan;
    t_CZoomingComponent[143] = (void*)SetMinZoom;
    t_CZoomingComponent[144] = (void*)SetMaxZoom;
    t_CZoomingComponent[145] = (void*)SetZoomCenter;
    t_CList[1] = (void*)Update_3;
    t_CList[3] = (void*)FindChild;
    t_CList[14] = (void*)GetColour;
    t_CList[59] = (void*)AddChild;
    t_CList[62] = (void*)SetDeletion;
    t_CList[65] = (void*)GetType;
    t_CList[66] = (void*)AddAction;
    t_CList[67] = (void*)AddActionOnSelected_2;
    t_CList[70] = (void*)AddActionOnInactive_2;
    t_CList[74] = (void*)AddActionOnDropped;
    t_CList[75] = (void*)AddActionOnDroppedNowhere;
    t_CList[92] = (void*)MakeUnavailable;
    t_CList[124] = (void*)AddPositionChild;
    t_CList[142] = (void*)GetSelectedChild;
    t_CList[143] = (void*)AddScrollingChildDynamically;
    t_CList[144] = (void*)AddScrollingChild;
    t_CList[145] = (void*)AddNonScrollingChild;
    t_CList[152] = (void*)AddScrollingChildAndSetOffsets;
    t_CList[156] = (void*)InitialiseOffsets;
    t_CViewport[1] = (void*)Update_2;
    t_CViewport[3] = (void*)FindChild;
    t_CViewport[14] = (void*)GetColour;
    t_CViewport[59] = (void*)AddChild;
    t_CViewport[62] = (void*)SetDeletion;
    t_CViewport[65] = (void*)GetType;
    t_CViewport[66] = (void*)AddAction;
    t_CViewport[67] = (void*)AddActionOnSelected;
    t_CViewport[70] = (void*)AddActionOnInactive;
    t_CViewport[74] = (void*)AddActionOnDropped;
    t_CViewport[75] = (void*)AddActionOnDroppedNowhere;
    t_CViewport[92] = (void*)MakeUnavailable;
    t_CViewport[124] = (void*)AddPositionChild;
    t_CViewport[142] = (void*)AddFakeChild;
    t_CComponentContainer[1] = (void*)Update_2;
    t_CComponentContainer[3] = (void*)FindChild;
    t_CComponentContainer[14] = (void*)GetColour;
    t_CComponentContainer[59] = (void*)AddChild;
    t_CComponentContainer[62] = (void*)SetDeletion;
    t_CComponentContainer[65] = (void*)GetType;
    t_CComponentContainer[66] = (void*)AddAction;
    t_CComponentContainer[67] = (void*)AddActionOnSelected;
    t_CComponentContainer[70] = (void*)AddActionOnInactive;
    t_CComponentContainer[74] = (void*)AddActionOnDropped;
    t_CComponentContainer[75] = (void*)AddActionOnDroppedNowhere;
    t_CComponentContainer[92] = (void*)MakeUnavailable;
    t_CComponentContainer[124] = (void*)AddPositionChild;
    t_CComponentContainer[142] = (void*)AddTextLine;
    t_CComponentContainer[143] = (void*)AddTextLine_2;
    t_CText[1] = (void*)Update_2;
    t_CText[3] = (void*)FindChild;
    t_CText[14] = (void*)GetColour;
    t_CText[59] = (void*)AddChild;
    t_CText[62] = (void*)SetDeletion;
    t_CText[65] = (void*)GetType;
    t_CText[66] = (void*)AddAction;
    t_CText[67] = (void*)AddActionOnSelected;
    t_CText[70] = (void*)AddActionOnInactive;
    t_CText[74] = (void*)AddActionOnDropped;
    t_CText[75] = (void*)AddActionOnDroppedNowhere;
    t_CText[92] = (void*)MakeUnavailable;
    t_CText[124] = (void*)AddPositionChild;
    t_CText[142] = (void*)GetValue;
    t_CText[143] = (void*)SetValue;
    t_CText[144] = (void*)SetValue_2;
    t_CText[145] = (void*)SetValue_3;
    t_CSprite[1] = (void*)Update_2;
    t_CSprite[3] = (void*)FindChild;
    t_CSprite[14] = (void*)GetColour;
    t_CSprite[59] = (void*)AddChild;
    t_CSprite[62] = (void*)SetDeletion;
    t_CSprite[65] = (void*)GetType;
    t_CSprite[66] = (void*)AddAction;
    t_CSprite[67] = (void*)AddActionOnSelected;
    t_CSprite[70] = (void*)AddActionOnInactive;
    t_CSprite[74] = (void*)AddActionOnDropped;
    t_CSprite[75] = (void*)AddActionOnDroppedNowhere;
    t_CSprite[92] = (void*)MakeUnavailable;
    t_CSprite[124] = (void*)AddPositionChild;
    t_CSprite[142] = (void*)SetAngle;
    t_CSprite[143] = (void*)SetWidth;
    t_CSprite[144] = (void*)SetHeight;
    t_CSprite[145] = (void*)SetGraphicIndex;
    t_CMesh[1] = (void*)Update_4;
    t_CMesh[3] = (void*)FindChild;
    t_CMesh[14] = (void*)GetColour;
    t_CMesh[59] = (void*)AddChild;
    t_CMesh[62] = (void*)SetDeletion;
    t_CMesh[65] = (void*)GetType;
    t_CMesh[66] = (void*)AddAction;
    t_CMesh[67] = (void*)AddActionOnSelected;
    t_CMesh[70] = (void*)AddActionOnInactive;
    t_CMesh[74] = (void*)AddActionOnDropped;
    t_CMesh[75] = (void*)AddActionOnDroppedNowhere;
    t_CMesh[92] = (void*)MakeUnavailable;
    t_CMesh[124] = (void*)AddPositionChild;
    t_CMesh[142] = (void*)GetMeshIndex;
    t_CMesh[143] = (void*)SetMeshIndex;
    t_CMesh[144] = (void*)SetHeight_2;
    t_CMesh[145] = (void*)SetWidth_2;
    t_CWorld[1] = (void*)PostLoadInit;
    t_CWorld[3] = (void*)GetThingManager;
    t_CTCPhysicsBase[1] = (void*)OnSerialise;
    t_CTCPhysicsBase[3] = (void*)ConstructFromParams;
    t_CTCPhysicsBase[14] = (void*)OnKill;
    t_CTCPhysicsBase[59] = (void*)CanCollideWithLandscape;
    t_CTCPhysicsBase[62] = (void*)IsPhysicsMeshImpassable;
    t_CTCPhysicsBase[65] = (void*)GetFacingAngleXZ;
    t_CTCPhysicsBase[66] = (void*)SetFacingAngleXY;
    t_CTCPhysicsBase[67] = (void*)SetFacingAngleYZ;
    t_CTCPhysicsBase[70] = (void*)GetFacingVector;
    t_CTCPhysicsBase[74] = (void*)SetFacingAnglesFromRHSet;
    t_CTCPhysicsBase[75] = (void*)SetRHSet;
    t_CTCPhysicsBase[92] = (void*)HasCollidedWithLandscapeAt;
    t_CDraggable[1] = (void*)Update;
    t_CDraggable[3] = (void*)FindChild;
    t_CDraggable[14] = (void*)GetColour;
    t_CDraggable[59] = (void*)AddChild;
    t_CDraggable[62] = (void*)SetDeletion;
    t_CDraggable[65] = (void*)GetType;
    t_CDraggable[66] = (void*)AddAction;
    t_CDraggable[67] = (void*)AddActionOnSelected;
    t_CDraggable[70] = (void*)AddActionOnInactive;
    t_CDraggable[74] = (void*)AddActionOnDropped;
    t_CDraggable[75] = (void*)AddActionOnDroppedNowhere;
    t_CDraggable[92] = (void*)MakeUnavailable;
    t_CDraggable[124] = (void*)AddPositionChild;
    t_CDraggable[152] = (void*)SetSnapBackIfDroppedNowhere;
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
    t_CDraggable[0] = (void*)EndObject;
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
    if (g_fails) { printf("005f1b10 FAIL\n"); return 1; }
    printf("005f1b10_TEST PASS\n");
    return 0;
}
