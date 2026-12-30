// Behaviour test of 0x005C9A95, which includes the source of the row (it works with an unnamed namespace, whose symbols change with the path): the PC screen of the weapons is built: the augmentations with their numbers, the melee and the ranged weapons in lists of their own, and the actions of every weapon
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
#define ROW "005c9a95"
#include "005c9a95.cpp"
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

// Watched objects. A counted one has its reference count at +4: that is not logged, it has to be the old one at the end.
struct Object { char name[72]; char* at; int size; char* old; bool counted; };
static Object g_objects[400]; static int g_count; static char g_space[900000]; static int g_used;
static Object* Find(D p) { for (int i = g_count; i--; ) if (p >= (D)g_objects[i].at && p < (D)g_objects[i].at + g_objects[i].size) return &g_objects[i]; return 0; }
static Object* Named(const char* name) { for (int i = 0; i < g_count; ++i) if (!strcmp(g_objects[i].name, name)) return &g_objects[i]; return 0; }
static Object* Make(const char* name, int size, void** table = 0, bool counted = false)
{
    Object* o = &g_objects[g_count++]; CHECK(g_count < 400 && g_used + 2 * size < (int)sizeof g_space); strncpy(o->name, name, 71); o->name[71] = 0; o->size = size; o->at = g_space + g_used; o->old = o->at + size; g_used += 2 * size;
    memset(o->at, 0, 2 * size); if (table) *(void***)o->at = table; o->counted = counted; if (counted) *(long*)(o->at + 4) = 5; return o;
}
static void Known(Object* o) { memcpy(o->old, o->at, o->size); }

// Memory: never given out twice, so nothing freed is read; everything has to be given back once.
static char g_heap[400000]; static unsigned g_top; struct Piece { char* at; unsigned size; bool live; }; static Piece g_pieces[3000]; static int g_piece; static bool g_inside;
static void* Take(unsigned size) { CHECK(!(size & 3)); Piece& p = g_pieces[g_piece++]; p.at = g_heap + g_top; p.size = size; p.live = true; g_top += (size + 15) & ~15u; CHECK(g_top < sizeof g_heap && g_piece < 3000); memset(p.at, 0x5a, size); return p.at; }
static Piece* Part(D a) { for (int i = g_piece; i--; ) if (a >= (D)g_pieces[i].at && a < (D)g_pieces[i].at + g_pieces[i].size) return &g_pieces[i]; return 0; }
static void Give(void* a) { if (!a) return; Piece* p = Part((D)a); if (!p || p->at != a || !p->live) { CHECK(!"gives back what is not there"); return; } p->live = false; }
extern "C" void* __cdecl malloc(unsigned size) { static char own[100000]; static unsigned at; if (g_inside) return Take(size); void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void* p) { if (g_inside) Give(p); }
void* __cdecl operator new(unsigned size) { return Take(size); }
void __cdecl operator delete(void* p) { Give(p); }

// Texts: a string object holds the address of a record { text, length } of the test; made and ended once.
static const void* g_live[600]; static int g_lives;
static const char* Keep(const char* a) { static char pool[200000]; static int at; for (int i = 0; i < at; i += (int)strlen(pool + i) + 1) if (!strcmp(pool + i, a)) return pool + i; char* p = pool + at; strcpy(p, a); at += (int)strlen(p) + 1; CHECK(at < 199000); return p; }
static D Word(const char* text) { static D recs[1500][2]; const char* k = Keep(text); int i = 0; for (; recs[i][0]; ++i) if (recs[i][0] == (D)k) return (D)recs[i]; CHECK(i < 1499); recs[i][0] = (D)k; recs[i][1] = strlen(k); return (D)recs[i]; }
static int Lives(const void* p) { for (int i = 0; i < g_lives; ++i) if (g_live[i] == p) return i; return -1; }
static void NewText(D s, const char* text) { CHECK(Lives((void*)s) < 0); *(D*)s = Word(text); g_live[g_lives++] = (void*)s; }
static void EndText(D s) { if (!g_inside && Lives((void*)s) < 0) return; int i = Lives((void*)s); if (i < 0) { CHECK(!"ends a text that is not there"); return; } g_live[i] = g_live[--g_lives]; }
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
static void Value(D v, int depth);
static void Inside(char* at, int size, int depth) { Put("<"); for (int i = 0; i + 4 <= size; i += 4) { D v = *(D*)(at + i); if (i) Put(" "); if (v == 0x5a5a5a5a) Put("?"); else if (depth <= 0) Put("."); else Value(v, depth - 1); } Put(">"); }
static void* g_bare[2];   // the table that the constructor of a base class writes: the function has to write its own after it
static void Value(D v, int depth)
{
    if (v == (D)g_bare) { Put("bare"); return; }
    Object* o = Find(v); if (o) { Put(v == (D)o->at ? "%s" : "%s+%lx", o->name, v - (D)o->at); return; }
    Piece* p = Part(v); if (p) { if (v != (D)p->at) Put("+%lx of ", v - (D)p->at); if (!p->live) Put("gone"); else if (depth > 0) Inside(p->at, (int)p->size, depth); else Put("mem"); return; }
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
// A number that nobody has written is garbage of the stack: far too large or far too small.
static void Real(float f) { float g = f < 0 ? -f : f; if (f != 0 && !(g > 1e-20f && g < 1e15f)) Put("?"); else Put("%g", f); }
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
static void* t_CMenuEntry[154];
static bool Like(const char* name, const char* whole) { int n = (int)strlen(whole); return !strncmp(name, whole, n) && (!name[n] || name[n] == '#'); }

static void** Table(const char* cls, const char* name) { (void)cls; (void)name;  if (Like(name, "PC_SUB_LIST")) return t_CList; if (strstr(name, "ICON")) return t_CSprite; if (strstr(name, "PC_SUBTITLE") || Like(name, "PC_TITLE") || Like(name, "PC_DESCRIPTION")) return t_CText; if (strstr(name, "FRAME") || strstr(name, "RING") || strstr(name, "PC_TITLE_")) return t_CComponent; if (strstr(name, "TEXT_") || Like(name, "INVALID NAME") || strstr(name, "Melee") || strstr(name, "Ranged")) return t_CMenuEntry; if (Like(name, "PC_WORLD_MAP") || Like(name, "UI_WORLD_MAP")) return t_CZoomingComponent; if (Like(name, "PC_SUB_LIST") || Like(name, "UI_SUB_LIST") || Like(name, "PC_MAP_LIST") || Like(name, "PC_TELEPORT_LIST") || Like(name, "UI_LIST_MAP") || Like(name, "UI_LIST_TELEPORT") || Like(name, "PC_QUESTS_MENU") || Like(name, "UI_QUESTS_SELECTION_MENU") || Like(name, "the list") || Like(name, "the frame list") || Like(name, "PC_LOGBOOK_CATEGORIES") || Like(name, "Category_Child_Sell_List")) return t_CList; if (strstr(name, "SPRITE") || strstr(name, "ICON") || strstr(name, "MARKER")) return t_CSprite; if (strstr(name, "VIEWPORT")) return t_CViewport; if (strstr(name, "CONTAINER")) return t_CComponentContainer; if (Like(name, "PC_MODEL")) return t_CMesh; if (strstr(name, "TITLE") || strstr(name, "ubtitle") || strstr(name, "_TEXT") || strstr(name, "FindFirstChildOfType") || strstr(name, "GOLD_AMOUNT") || Like(name, "PC_DESCRIPTION")) return t_CText; if (!strcmp(cls, "CComponent")) return t_CComponent; if (!strcmp(cls, "CWorld")) return t_CWorld; if (!strcmp(cls, "CWorldMap")) return t_CWorldMap; return 0; }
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
    if (s.member) { if (big) hidden = *stack++; Object* o = Find(self); if (self == 0x5a5a5a5a) Put("unset."); if (o && strcmp(o->name, "this")) Put(self == (D)o->at ? "%s." : "%s+%lx.", o->name, self - (D)o->at); else if (o && self != (D)o->at) Put("this+%lx.", self - (D)o->at);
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
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; }; struct A4 { D v[4]; }; struct A5 { D v[5]; }; struct A8 { D v[8]; };

// The components of a thing: the presence bit at +0x20 and the sorted map of (kind, component) at +0x44.
static void Component(Object* thing, long kind, D component) { static D pairs[16][64]; static int at; D* m = (D*)(thing->at + 0x44); if (!m[0]) { m[0] = m[1] = (D)pairs[at++ & 15]; m[2] = m[0] + 256; } ((D*)(thing->at + 0x20))[kind >> 5] |= 1 << (kind & 31); D* e = (D*)m[1]; while (e > (D*)m[0] && (long)e[-2] > kind) { e[0] = e[-2]; e[1] = e[-1]; e -= 2; } e[0] = kind; e[1] = component; m[1] += 8; }
// A definition by number with one reference more, and the end of a vector whose entries of `step` words hold references at word `at`.
static D Def(long k) { char b[30]; sprintf(b, "def%ld", k); Object* o = Named(b); if (!o) { int first = g_count; o = Make(b, 0x240, DEFTABLE, true); Fill(o, b, b, (D*)0); while (first < g_count) Known(&g_objects[first++]); } ++*(long*)(o->at + 4); return (D)o->at; }
static void Release(D def) { if (def) --*(long*)(def + 4); }
static void Numbers(Object* o, long base) { for (int k = 0; k < o->size; k += 4) if (!(o->counted && k < 8)) FIELD(o->at, k, long) = base + k; }
// A component of a thing with neighbours of the two next kinds, so that a wrong kind finds a wrong object.
static D Has(Object* thing, long kind, const char* name, bool there = true) { for (int k = -1; k < 2; ++k) { if (!k && !there) continue; D* m = (D*)(thing->at + 0x44); bool old = false; for (D* e = (D*)m[0]; e < (D*)m[1]; e += 2) if ((long)e[0] == kind + k) { if (!k) e[1] = (D)Make(name, 0x400)->at; old = true; } if (old) continue; char b[40]; sprintf(b, "kind%ld", kind + k); Component(thing, kind + k, (D)Make(k ? b : name, 0x400)->at); } Object* o = Named(name); return there ? (D)o->at : 0; }
// What the test kept in memory is given back.
static void Rest() { int n = 0; for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++n; g_pieces[i].live = false; } Put("kept %d ", n); }
static void Set(D s, const char* text) { CHECK(Lives((void*)s) >= 0); *(D*)s = Word(text); }
// A map (head word, count) over nodes { colour, parent, left, right, key, value } in ascending order.
static void NewMap(D at, int n, const long* keys, const float* values) { D* h = (D*)Make("head", 0x18)->at; D* last = h; h[2] = h[3] = (D)h; for (int i = 0; i < n; ++i) { char b[16]; sprintf(b, "node%ld", keys[i]); D* e = (D*)Make(b, 0x18)->at; e[1] = (D)last; last[i ? 3 : 1] = (D)e; if (!i) h[2] = (D)e; h[3] = (D)e; e[4] = keys[i]; *(float*)&e[5] = values[i]; last = e; if (!i) ; } *(D**)at = h; ((D*)at)[1] = n; }
// The stack below the tested function holds 0x5A before each call, so that a start value that is not written shows.
static void Dirty() { char below[12000]; memset(below, 0x5a, sizeof below); }
// A map by key: "0/8/12" makes nodes of `size` bytes, each the right child of the one before; EndTree writes all of them in order and gives them back.
static D* TreeHead(D at) { D* h = (D*)Take(16); h[0] = 0; h[1] = 0; h[2] = h[3] = (D)h; ((D*)at)[0] = (D)h; ((D*)at)[1] = 0; return h; }
static D* TreeAdd(D at, long key, int size) { D* h = *(D**)at; D* n = (D*)Take(size); memset(n, 0, size); n[4] = key; n[1] = h[1] ? h[3] : (D)h; if (h[1]) ((D*)h[3])[3] = (D)n; else { h[1] = (D)n; h[2] = (D)n; } h[3] = (D)n; ++((D*)at)[1]; return n; }
static void EndNodes(D* n, int words, int depth) { if (!n || depth > 40) return; EndNodes((D*)n[2], words, depth + 1); if (Find(n[4])) { Value(n[4], 0); Put(":"); } else Put("%ld:", (long)n[4]); for (int i = 0; i < words; ++i) { Value(n[5 + i], 1); Put(i + 1 < words ? "," : " "); } EndNodes((D*)n[3], words, depth + 1); Give(n); }
static void EndTree(D at, const char* name, int words) { D* h = *(D**)at; Put("%s(%ld) ", name, ((D*)at)[1]); if (h[1]) { D* a = (D*)h[1]; while (a[2]) a = (D*)a[2]; D* b = (D*)h[1]; while (b[3]) b = (D*)b[3]; CHECK(h[2] == (D)a && h[3] == (D)b && ((D*)h[1])[1] == (D)h); } else CHECK(h[2] == (D)h && h[3] == (D)h); EndNodes((D*)h[1], words, 0); Give(h); }
// A ring { next, previous, value .. }: EndRing writes the values and gives it back.
static D* RingHead(D at) { D* h = (D*)Take(12); h[0] = h[1] = (D)h; *(D**)at = h; return h; }
static D* RingAdd(D at, int size) { D* h = *(D**)at; D* n = (D*)Take(size); memset(n, 0, size); n[0] = (D)h; n[1] = h[1]; ((D*)h[1])[0] = (D)n; h[1] = (D)n; return n; }
static void EndRing(D at, const char* name, int words) { D* h = *(D**)at; Put("%s ", name); D* before = h; for (D* n = (D*)h[0]; n != h; ) { CHECK(n[1] == (D)before); before = n; for (int i = 0; i < words; ++i) { Value(n[2 + i], 1); Put(i + 1 < words ? "," : " "); } D* k = n; n = (D*)n[0]; Give(k); } CHECK(h[1] == (D)before || h[1] == (D)h); Give(h); }
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
extern "C" D __fastcall BitTest(D self, D, A1 a) { return ((D*)self)[a.v[0] >> 5] >> (a.v[0] & 31) & 1; }
extern "C" D __fastcall Item(D self, D) { return *(D*)(self + 4); }
extern "C" D __fastcall AssignText(D self, D, A1 a) { *(D*)self = *(D*)a.v[0]; return self; }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); printf("ends %s\n", o ? o->name : "?"); CHECK(!"a definition is ended"); }

CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
FCALL0(GetDamage, SIG("GetDamage", true, "", 'f', ""))
CALL(8, CreateMenuEntryComponent, SIG("CreateMenuEntryComponent", true, "sffsftft", 'p', "CComponent"))
CALL0(GetXString, SIG("GetXString", false, "", 'S', ""))
CALL(2, GetTextBySymbol, SIG("GetTextBySymbol", true, "s", 'S', ""))
CALL(2, CreateComponent, SIG("CreateComponent", true, "sb", 'p', "CComponent"))
CALL0(IsAugmentation, SIG("IsAugmentation", false, "i", 'b', ""))
CALL0(IsMeleeWeaponClass, SIG("IsMeleeWeaponClass", false, "i", 'b', ""))
CALL0(GetDefinitionManager, SIG("GetDefinitionManager", true, "", 'p', "CGameDefinitionManager"))
CALL(1, GetAllItems, SIG("GetAllItems", true, "V", 'v', ""))
CALL(2, GetGlobalIndexFromClassIndex, SIG("GetGlobalIndexFromClassIndex", true, "si", 'i', ""))
CALL0(Get, SIG("Get", false, "", 'p', "CGameDefinitionManager"))
CALL0(GetInstance, SIG("GetInstance", false, "", 'p', "CManager"))
CALL0(GetDetails, SIG("GetDetails", false, "i", 'S', ""))
CALL0(GetDescription, SIG("GetDescription", false, "i", 'S', ""))
CALL(1, MakeCActionParamString, SIG("MakeCActionParamString", true, "s", 'T', ""))
CALL0(GetEngineGraphic, SIG("GetEngineGraphic", false, "i", 'O', ""))
CALL(5, ConstructWieldEntryPC, SIG("ConstructWieldEntryPC", true, "bppi", 'O', ""))
CALL0(RefreshActiveWeaponData, SIG("RefreshActiveWeaponData", true, "", 'v', ""))
CALL(2, GetPDefFromGlobalIndex_2, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(1, SetEvent, SIG("SetEvent", true, "i", 'v', ""))
CALL(1, SetWeaponsInventory, SIG("SetWeaponsInventory", true, "p", 'v', ""))
CALL(1, SetPlayerThing, SIG("SetPlayerThing", true, "p", 'v', ""))
CALL(1, SetNumberAugmentations, SIG("SetNumberAugmentations", true, "i", 'v', ""))
CALL(1, ObserveEvent, SIG("ObserveEvent", true, "i", 'v', ""))
CALL(1, Update, SIG("Update", true, "f", 'v', ""))
CALL(1, FindChild, SIG("FindChild", true, "t", 'p', "CComponent"))
CALL0(GetColour, SIG("GetColour", true, "", 'i', ""))
CALL(1, SetPosition, SIG("SetPosition", true, "2", 'v', ""))
CALL0(GetRenderZoom, SIG("GetRenderZoom", true, "", 'p', "C2DVector"))
CALL(1, SetRenderColour, SIG("SetRenderColour", true, "p", 'v', ""))
CALL(1, AddChild, SIG("AddChild", true, "g", 'v', ""))
CALL0(GetType, SIG("GetType", true, "", 'i', ""))
CALL(1, AddAction, SIG("AddAction", true, "g", 'v', ""))
CALL(1, AddActionOnSelected, SIG("AddActionOnSelected", true, "g", 'v', ""))
CALL(1, SetName, SIG("SetName", true, "s", 'v', ""))
CALL0(MakeUnavailable, SIG("MakeUnavailable", true, "", 'v', ""))
CALL(1, AddPositionChild, SIG("AddPositionChild", true, "p", 'v', ""))
CALL(1, Update_2, SIG("Update", true, "f", 'v', ""))
CALL(2, Pan, SIG("Pan", true, "v", 'v', ""))
CALL(1, SetMaxZoom, SIG("SetMaxZoom", true, "2", 'v', ""))
CALL(1, SetZoomCenter, SIG("SetZoomCenter", true, "2", 'v', ""))
CALL(1, Update_3, SIG("Update", true, "f", 'v', ""))
CALL(1, AddActionOnSelected_2, SIG("AddActionOnSelected", true, "g", 'v', ""))
CALL0(GetSelectedChild, SIG("GetSelectedChild", true, "", 'i', ""))
CALL(1, AddScrollingChild, SIG("AddScrollingChild", true, "g", 'v', ""))
CALL(1, AddNonScrollingChild, SIG("AddNonScrollingChild", true, "g", 'v', ""))
CALL(1, SetNextScrollingChildAlpha, SIG("SetNextScrollingChildAlpha", true, "f", 'v', ""))
CALL(1, SetNextScrollingChildPosition, SIG("SetNextScrollingChildPosition", true, "2", 'v', ""))
CALL(1, AddScrollingChildAndSetOffsets, SIG("AddScrollingChildAndSetOffsets", true, "g", 'v', ""))
CALL(1, AddScrollingChildDynamicallyAndSetOffsets, SIG("AddScrollingChildDynamicallyAndSetOffsets", true, "g", 'v', ""))
CALL(1, InitialiseOffsets, SIG("InitialiseOffsets", true, "i", 'v', ""))
CALL(1, SetDefaultChild, SIG("SetDefaultChild", true, "i", 'v', ""))
CALL(1, AddFakeChild, SIG("AddFakeChild", true, "p", 'v', ""))
CALL(4, AddTextLine, SIG("AddTextLine", true, "shti", 'v', ""))
CALL0(GetValue, SIG("GetValue", true, "", 'p', "CWideString"))
CALL(3, SetValue, SIG("SetValue", true, "sbb", 'v', ""))
CALL(3, SetValue_2, SIG("SetValue", true, "sbb", 'v', ""))
CALL0(GetAlignment, SIG("GetAlignment", true, "", 'i', ""))
CALL(1, SetAngle, SIG("SetAngle", true, "f", 'v', ""))
CALL(1, SetHeight, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetGraphicIndex, SIG("SetGraphicIndex", true, "i", 'v', ""))
CALL(1, Update_4, SIG("Update", true, "f", 'v', ""))
CALL0(GetMeshIndex, SIG("GetMeshIndex", true, "", 'i', ""))
CALL(1, SetHeight_2, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetWidth, SIG("SetWidth", true, "i", 'v', ""))
CALL0(PostLoadInit, SIG("PostLoadInit", true, "", 'v', ""))
CALL0(GetThingManager, SIG("GetThingManager", true, "", 'p', "CThingManager"))
CALL(2, OnSerialise, SIG("OnSerialise", true, "pb", 'v', ""))
CALL(1, ConstructFromParams, SIG("ConstructFromParams", true, "p", 'v', ""))
CALL0(OnKill, SIG("OnKill", true, "", 'v', ""))
CALL0(OnLevelUnload, SIG("OnLevelUnload", true, "", 'v', ""))
CALL(1, GlobalUpdate, SIG("GlobalUpdate", true, "b", 'v', ""))
CALL(1, SetPosition_2, SIG("SetPosition", true, "3", 'v', ""))
CALL0(CanCollideWithLandscape, SIG("CanCollideWithLandscape", true, "", 'b', ""))
FCALL0(GetFacingAngleXZ, SIG("GetFacingAngleXZ", true, "", 'f', ""))
CALL(1, SetFacingAngleXY, SIG("SetFacingAngleXY", true, "f", 'v', ""))
CALL(1, SetFacingAngleYZ, SIG("SetFacingAngleYZ", true, "f", 'v', ""))
CALL0(IsPushableByHero, SIG("IsPushableByHero", true, "", 'b', ""))
CALL(2, HasCollidedWithLandscapeAt, SIG("HasCollidedWithLandscapeAt", true, "3p", 'b', ""))
CALL(1, AddThingActionParam, SIG("AddThingActionParam", true, "i", 'v', ""))
CALL(1, AddUIActionParam, SIG("AddUIActionParam", true, "p", 'v', ""))
CALL(1, AddActionOnUnselected, SIG("AddActionOnUnselected", true, "g", 'v', ""))
CALL(1, AddActionOnVisible, SIG("AddActionOnVisible", true, "g", 'v', ""))
// std::set<EClothingSuitPart>: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
static void Held(D v);
// What an action holds: its kind and the two rings of parameters. The parameters have kinds and values of their own.
static void EndRing(D* h, bool values) { for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; if (values) { Piece* p = Part(k[2]); if (p && p->live) { p->live = false; if (((long*)k[2])[1] == 4) EndText(k[2] + 8); } } Give(k); } Give(h); }
static void Action(D* a) { Put("[%ld:", (long)a[0]); for (D* n = (D*)*(D*)a[1]; n != (D*)a[1]; n = (D*)n[0]) { D* p = (D*)n[2]; if (Find((D)p)) { Put(" "); Value((D)p, 0); continue; } Put(" %ld", (long)p[1]); if (p[1] == 4) Put("='%s'", Text((D)&p[2])); else { Put("="); Value(p[2], 0); } } if (*(D*)a[2] != a[2]) { Put(" |"); for (D* m = (D*)*(D*)a[2]; m != (D*)a[2]; m = (D*)m[0]) Put(" %ld", (long)m[2]); } Put(" valid %d]", *(char*)&a[3]); }
extern "C" void __fastcall AddTarget(D self, D, A2 a) { D* c = (D*)a.v[1]; Look(); Action((D*)c[0]); Put("*%ld.AddParam(", *(long*)c[1]); Value(a.v[0], 0); Put(",%s) ", c[0] == self ? "itself" : "?"); }
// Texts are joined, compared and copied as they are; "/" stands for the end of a line.
static void Join(D to, const char* a, const char* b) { char t[2000]; _snprintf(t, 1999, "%s%s", a, b); t[1999] = 0; NewText(to, t); }
static const char* Narrow(D wide) { static char t[100]; int k = 0; for (const unsigned short* w = (const unsigned short*)wide; *w && k < 99; ++w) t[k++] = *w == '\n' ? '/' : (char)*w; t[k] = 0; return t; }
extern "C" D __fastcall NoText(D self, D) { NewText(self, ""); return self; }
extern "C" D __fastcall WideText(D self, D, A1 a) { NewText(self, Narrow(a.v[0])); return self; }
extern "C" D __fastcall JoinTexts(D to, D a, A1 b) { Join(to, Text(a), Text(b.v[0])); return to; }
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
extern "C" D __fastcall NumberText(D to, D n) { char t[30]; sprintf(t, "%ld", (long)n); NewText(to, t); return to; }
extern "C" D __fastcall NewAction(D* a, D) { a[0] = 0; for (int i = 1; i < 3; ++i) { D* h = (D*)malloc(12); h[0] = h[1] = (D)h; a[i] = (D)h; } a[3] = 1; return (D)a; }
extern "C" D __fastcall InsertAug(D* tree, D, A5 a) { D* v[40]; int n = Nodes((D*)tree[0], v), i = 0; D* pair = (D*)a.v[3]; Look(); Put("insert(%ld:%ld) ", (long)pair[0], (long)pair[1]); while (i < n && (long)v[i][4] < (long)pair[0]) ++i; for (int k = n; k > i; --k) v[k] = v[k - 1]; v[i] = (D*)Take(24); v[i][0] = 1; v[i][4] = pair[0]; v[i][5] = pair[1]; Chain(tree, v, n + 1); *(D*)a.v[0] = (D)v[i]; return a.v[0]; }
extern "C" D __fastcall ToChars(D self, D, A1 a) { NewText(a.v[0], Text(self)); return a.v[0]; }
namespace { const CCharString AUG_DESCRIPTION_STRING("Augmentation_Descriptions", -1); const CCharString AUGMENTATIONS_MENU_ENTRY_NAME("Augmentations_Menu_Entry_Name", -1); const CCharString AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R("Augmentations_Left_Description_R", -1); const CCharString AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M("Augmentations_Left_Description_M", -1); const CWideString NEWLINE(L"\n"); }
template <class T> bool __fastcall IS_THING_ALIVE(const T& pointer) { Look(); D item = ((const D*)&pointer)[1]; bool lives = item && !(FIELD(item, 0x91, char) & 1); Put("alive("); Value(item, 0); Put(")=%d ", (int)lives); return lives; }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a; if (!strcmp(s.name, "GetEngineGraphic")) { memset((void*)hidden, 0, 14); *(long*)hidden = a[0] == (D)(long)Answer("no picture", 32) ? 0 : 900 + a[0]; return; } if (!strcmp(s.name, "ConstructWieldEntryPC")) { char b[40]; static int n; if (!Named("wield entry")) n = 0; sprintf(b, n++ ? "wield entry %d" : "wield entry", n); D o = (D)Make(b, 0x400, t_CComponent)->at; D* c = (D*)operator new(12); c[0] = 1; c[1] = (D)EndHeldOnce; c[2] = o; ((D*)hidden)[0] = o; ((D*)hidden)[1] = (D)c; Known(Named(b)); return; } printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strncmp(name, "Create", 6) || !strcmp(name, "FindChild") || !strncmp(name, "Construct", 9) || !strncmp(name, "GetMenuEntry", 12) || !strcmp(name, "FindFirstChildOfType")) { NoStates((D*)(o->at + 0x24)); FIELD(o->at, 4, D) = (D)t_Observer; FIELD(o->at, 0xb0, D) = 0x20000; FIELD(o->at, 0xb4, D) = 0x20000 + 24; }
    if (!strcmp(name, "GetRegion")) { long n = atol(words[0] ? words : o->name + 10); char b[40]; const char* form = "Region%ld"; sprintf(b, n == (long)Answer("guild", 5) ? "HeroGuildComplexInside" : form, n); FIELD(o->at, 0x18, D) = Word(b); sprintf(b, "Shown%ld", n); FIELD(o->at, 0x1c, D) = Word(b); sprintf(b, "definition%ld", n); FIELD(o->at, 0x20, D) = Word(b); FIELD(o->at, 0x54, char) = n != (long)Answer("offmap", -1); }
    if (!strcmp(name, "GetPControlledCreature")) { FIELD(o->at, 0x60, D) = (D)Make("physics", 0x20, t_CTCPhysicsBase)->at; }
    if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager;
    if (!strcmp(name, "PeekWorld") && Answer("recall", 0)) { FIELD(o->at, 0x154, float) = 3; FIELD(o->at, 0x158, float) = 4; }
    if (o->counted) { static const float ring[] = { 100, 200, 300, 400 }; memcpy(o->at + 0xe0, ring, 16); FIELD(o->at, 0x1f8, float) = 10; FIELD(o->at, 0x1fc, float) = 20; FIELD(o->at, 0x200, float) = 5; static const long way[] = { 1002 }, picture[] = { 55 }; NewMap((D)o->at + 0x188, 1, way, (const float*)picture); } long k = atol(o->name + 3); if (o->counted) { if (k == 30) { FIELD(o->at, 0x74, D) = Word("Melee"); FIELD(o->at, 0x78, D) = Word("Ranged"); } else if (k == 77) FIELD(o->at, 0x54, float) = 20; else { FIELD(o->at, 0x2c, long) = k == 121 || k == 123 ? 4 : k == 122 ? 8 : k; FIELD(o->at, 0xa0, long) = 77; } } }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; if (strstr("GetWorldMapOffset GetWorldMapNameGraphic GetNameGraphicOffset", name)) { if (!known) { Whom(self); Put("."); } const char* t = Text(self + 0x18); for (; *t; ++t) if (*t >= '0' && *t <= '9') g_shift = 100.0f * (*t - 48); } }
static bool Quiet(const char* name) { return strstr("GetInstance,PeekWorld,PeekWorldMap,GetWorldMap,GetStates,GetChildren,GetMainPlayer,", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetRegionsToDisplay")) Numbers(a[0], "show"); 
    if (!strcmp(name, "CreateMapMarkers")) { D* v = (D*)a[1]; Put("for"); for (D r = v[0]; r < v[1]; r += 0x58) { Put(" "); Whom(r); } Put("; "); } if (!strcmp(name, "GetAllItems")) { static const long all[] = { 11, 1, 13, 1, 12, 1, 21, 3, 22, 1, 23, 2, 24, 1 }; long n = (long)Answer("items", 5); static const long some[][4] = { { 13, 1, 14, 1 }, { 12, 1, 0, 0 } }; D* v = (D*)a[0]; long* p = n ? (long*)Take(8 * n) : 0; if (n) memcpy(p, n > 2 ? all : some[n - 1 ? 0 : 1], 8 * n); v[0] = (D)p; v[1] = v[2] = (D)(p + 2 * n); } }
extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16];
extern "C" D __fastcall Subject(D self, D edx, A1 a) { return (D)((CTCInventoryWeapons*)self)->CTCInventoryWeapons::ConstructScreenPC((NUISystem::CComponent*)a.v[0]); }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetDamage@CTCWeapon@@QBEMXZ=@GetDamage@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@8")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@NumberText@8")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@AddText@12")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@GetXString@8")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@ToChars@12")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@CreateComponent@16")
#pragma comment(linker, "/alternatename:?IsAugmentation@CTCInventoryItem@@SI_NJ@Z=@IsAugmentation@8")
#pragma comment(linker, "/alternatename:?IsMeleeWeaponClass@CTCWeapon@@SI_NW4EWeaponClass@@@Z=@IsMeleeWeaponClass@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@GetAllItems@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Get@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@8")
#pragma comment(linker, "/alternatename:?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=@AddTarget@16")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@NewAction@8")
#pragma comment(linker, "/alternatename:?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z=@GetDetails@8")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:?GetDescription@CTCInventoryItem@@SI?AVCWideString@@J@Z=@GetDescription@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@NoText@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@JoinTexts@12")
#pragma comment(linker, "/alternatename:??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z=@MakeCActionParamString@12")
#pragma comment(linker, "/alternatename:?GetEngineGraphic@CTCInventoryItem@@SI?AVCEngineGraphic@@J@Z=@GetEngineGraphic@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@WideText@12")
#pragma comment(linker, "/alternatename:?ConstructWieldEntryPC@CTCInventoryWeapons@@QAE?AV?$CCountedPointer@VCComponent@NUISystem@@@@_NPAVCViewport@NUISystem@@PAVCComponent@4@J@Z=@ConstructWieldEntryPC@28")
#pragma comment(linker, "/alternatename:?RefreshActiveWeaponData@CTCInventoryWeapons@@QBEXXZ=@RefreshActiveWeaponData@8")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@EndBody@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex_2@16")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EObjectAugmentationType@@J@2@0@Z=@InsertAug@28")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@BitTest@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_PMainGameComponent")
#pragma comment(linker, "/alternatename:?AUG_DESCRIPTION_STRING@?A0x8597311d@@3VCCharString@@B=_Unused")
#pragma comment(linker, "/alternatename:?AUGMENTATIONS_MENU_ENTRY_NAME@?A0x8597311d@@3VCCharString@@B=_Unused")
#pragma comment(linker, "/alternatename:?AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R@?A0x8597311d@@3VCCharString@@B=_Unused")
#pragma comment(linker, "/alternatename:?AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M@?A0x8597311d@@3VCCharString@@B=_Unused")
#pragma comment(linker, "/alternatename:??_GCActionParamULONG@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCActionParam@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?NEWLINE@?A0x8597311d@@3VCWideString@@B=_Unused")
#pragma comment(linker, "/alternatename:??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CActionParamCCountedPointer@VCComponent@NUISystem@@@NUISystem@@UAEPAXI@Z=_Unused")
struct Case { const char* answers; int set; const char* log; };
static const Case g_cases[] = {
    { "GetGlobalIndexFromClassIndex=30;items=7;IsAugmentation=1,1,1,0;IsMeleeWeaponClass=1,0,1,1,1,0;part:CWeaponDef=111,113,112,0,0,0,0,111,112,113", 0, "GetInstance.SetWeaponsInventory(this) GetInstance.SetPlayerThing(hero) Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) "
     "{this+180=0} {this+184=0} {this+188=0} {this+18c=0} {this+190=0} {this+194=0} GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) "
     "def11.Part('CWeaponDef') GetPDefFromGlobalIndex(111) IsMeleeWeaponClass(111) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CWeaponDef') GetPDefFromGlobalIndex(113) IsMeleeWeaponClass(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) "
     "def12.Part('CWeaponDef') GetPDefFromGlobalIndex(112) IsMeleeWeaponClass(112) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) "
     "def21.Part('CWeaponDef') IsAugmentation(21) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CWeaponDef') IsAugmentation(22) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(23) def23.Part('CWeaponDef') IsAugmentation(23) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(24) def24.Part('CWeaponDef') IsAugmentation(24) the parent.FindChild('PC_UI_FRAME') GetInstance.SetNumberAugmentations(6) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) the parent.FindChild('PC_DESCRIPTION_VIEWPORT') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) GetXString() "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAugmentationDef') GetPDefFromGlobalIndex(121) insert(4:3) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAugmentationDef') GetPDefFromGlobalIndex(122) insert(8:1) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(23) def23.Part('CAugmentationDef') GetPDefFromGlobalIndex(123) texts.GetTextBySymbol('TEXT_OBJECT_AUGMENTATION_FLAME_TITLE') "
     "texts.GetTextBySymbol('TEXT_OBJECT_AUGMENTATION_LIGHTNING_TITLE') texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_AUGMENT') "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.SetName('Augmentations_Left_Description_M') PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) "
     "PC_DESCRIPTION.SetValue('TEXT_OBJECT_AUGMENTATION_FLAME_TITLEGetXString5/TEXT_OBJECT_AUGMENTATION_LIGHTNING_TITLEGetXString1/TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_AUGMENT',1,1"
     ") texts.GetTextBySymbol('TEXT_GUI_MENU_AUGMENT') GetXString() "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_AUGMENTGetXString6',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "TEXT_GUI_MENU_AUGMENTGetXString6.SetName('Augmentations_Menu_Entry_Name') GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_AUGMENTATIONS',0) PC_TITLE_AUGMENTATIONS.SetName('Aug Title') PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_AUGMENTATIONS*1) "
     "PC_UI_FRAME.AddPositionChild(PC_TITLE_AUGMENTATIONS) TEXT_GUI_MENU_AUGMENTGetXString6.AddChild(PC_SUB_LIST#2*2) "
     "TEXT_GUI_MENU_AUGMENTGetXString6.AddChild(PC_DESCRIPTION*1) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) GetInstance.CreateComponent('PC_SUBTITLE',0) "
     "PC_SUBTITLE.SetValue('TEXT_GUI_MENU_AUGMENTGetXString6',1,1) TEXT_GUI_MENU_AUGMENTGetXString6.AddChild(PC_SUBTITLE*1) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) "
     "PC_SUB_LIST#2.InitialiseOffsets(6) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAugmentationDef') GetPDefFromGlobalIndex(121) "
     "GetDescription(21) GetInstance.CreateMenuEntryComponent('GetDescription(21)',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#2.SetValue('GetDescription(21)',1,1) GetDescription(21).AddChild(PC_SUBTITLE#2*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#2) GetInstance.CreateComponent('PC_ICON',0) PC_ICON.GetType() GetDescription(21).AddChild(PC_ICON*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON) GetDetails(21) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#2.SetName('Augmentation_Descriptions') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#2) PC_DESCRIPTION#2.SetValue('GetDetails(21)',1,1) GetDescription(21).AddChild(PC_DESCRIPTION#2*2) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#2) [23: 5=0 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) GetDescription(21).AddAction([23: 5=0 valid 1]*1) "
     "GetDescription(21).AddAction([24: GetDescription(21)+18 valid 1]*1) GetDescription(21).AddAction([2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 21 valid 1]*1) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(GetDescription(21)*1) end[2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 21 valid 1] end[24: GetDescription(21)+18 valid 1] "
     "end[23: 5=0 valid 1] PC_DESCRIPTION#2.end(1) PC_ICON.end(1) PC_SUBTITLE#2.end(1) GetDescription(21).end(1) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAugmentationDef') GetPDefFromGlobalIndex(121) GetDescription(21) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(21)',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SUBTITLE',0) "
     "PC_SUBTITLE#3.SetValue('GetDescription(21)',1,1) GetDescription(21)#2.AddChild(PC_SUBTITLE#3*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#3) "
     "GetInstance.CreateComponent('PC_ICON',0) PC_ICON#2.GetType() GetDescription(21)#2.AddChild(PC_ICON#2*1) PC_UI_FRAME.AddPositionChild(PC_ICON#2) GetDetails(21) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#3.SetName('Augmentation_Descriptions') PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#3) "
     "PC_DESCRIPTION#3.SetValue('GetDetails(21)',1,1) GetDescription(21)#2.AddChild(PC_DESCRIPTION#3*2) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#3) [23: 5=0 valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) GetDescription(21)#2.AddAction([23: 5=0 valid 1]*1) GetDescription(21)#2.AddAction([24: GetDescription(21)#2+18 valid 1]*1) "
     "GetDescription(21)#2.AddAction([2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 21 valid 1]*1) PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(GetDescription(21)#2*1) end[2: "
     "TEXT_GUI_MENU_AUGMENTGetXString6+18 | 21 valid 1] end[24: GetDescription(21)#2+18 valid 1] end[23: 5=0 valid 1] PC_DESCRIPTION#3.end(1) PC_ICON#2.end(1) "
     "PC_SUBTITLE#3.end(1) GetDescription(21)#2.end(1) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(21) def21.Part('CAugmentationDef') "
     "GetPDefFromGlobalIndex(121) GetDescription(21) GetInstance.CreateMenuEntryComponent('GetDescription(21)',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#4.SetValue('GetDescription(21)',1,1) GetDescription(21)#3.AddChild(PC_SUBTITLE#4*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#4) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#3.GetType() GetDescription(21)#3.AddChild(PC_ICON#3*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#3) GetDetails(21) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#4.SetName('Augmentation_Descriptions') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#4) PC_DESCRIPTION#4.SetValue('GetDetails(21)',1,1) GetDescription(21)#3.AddChild(PC_DESCRIPTION#4*2) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#4) [23: 5=0 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) GetDescription(21)#3.AddAction([23: 5=0 valid 1]*1) "
     "GetDescription(21)#3.AddAction([24: GetDescription(21)#3+18 valid 1]*1) GetDescription(21)#3.AddAction([2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 21 valid 1]*1) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(GetDescription(21)#3*1) end[2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 21 valid 1] end[24: GetDescription(21)#3+18 valid 1] "
     "end[23: 5=0 valid 1] PC_DESCRIPTION#4.end(1) PC_ICON#3.end(1) PC_SUBTITLE#4.end(1) GetDescription(21)#3.end(1) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(22) def22.Part('CAugmentationDef') GetPDefFromGlobalIndex(122) GetDescription(22) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(22)',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SUBTITLE',0) "
     "PC_SUBTITLE#5.SetValue('GetDescription(22)',1,1) GetDescription(22).AddChild(PC_SUBTITLE#5*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#5) "
     "GetInstance.CreateComponent('PC_ICON',0) PC_ICON#4.GetType() GetDescription(22).AddChild(PC_ICON#4*1) PC_UI_FRAME.AddPositionChild(PC_ICON#4) GetDetails(22) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#5.SetName('Augmentation_Descriptions') PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#5) "
     "PC_DESCRIPTION#5.SetValue('GetDetails(22)',1,1) GetDescription(22).AddChild(PC_DESCRIPTION#5*2) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#5) [23: 5=0 valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) GetDescription(22).AddAction([23: 5=0 valid 1]*1) GetDescription(22).AddAction([24: GetDescription(22)+18 valid 1]*1) "
     "GetDescription(22).AddAction([2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 22 valid 1]*1) PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(GetDescription(22)*1) end[2: "
     "TEXT_GUI_MENU_AUGMENTGetXString6+18 | 22 valid 1] end[24: GetDescription(22)+18 valid 1] end[23: 5=0 valid 1] PC_DESCRIPTION#5.end(1) PC_ICON#4.end(1) "
     "PC_SUBTITLE#5.end(1) GetDescription(22).end(1) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(23) def23.Part('CAugmentationDef') "
     "GetPDefFromGlobalIndex(123) GetDescription(23) GetInstance.CreateMenuEntryComponent('GetDescription(23)',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#6.SetValue('GetDescription(23)',1,1) GetDescription(23).AddChild(PC_SUBTITLE#6*2) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#6) GetInstance.CreateComponent('PC_ICON',0) PC_ICON#5.GetType() GetDescription(23).AddChild(PC_ICON#5*1) "
     "PC_UI_FRAME.AddPositionChild(PC_ICON#5) GetDetails(23) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#6.SetName('Augmentation_Descriptions') "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#6) PC_DESCRIPTION#6.SetValue('GetDetails(23)',1,1) GetDescription(23).AddChild(PC_DESCRIPTION#6*2) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#6) [23: 5=0 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) GetDescription(23).AddAction([23: 5=0 valid 1]*1) "
     "GetDescription(23).AddAction([24: GetDescription(23)+18 valid 1]*1) GetDescription(23).AddAction([2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 23 valid 1]*1) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(GetDescription(23)*1) end[2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 23 valid 1] end[24: GetDescription(23)+18 valid 1] "
     "end[23: 5=0 valid 1] PC_DESCRIPTION#6.end(1) PC_ICON#5.end(1) PC_SUBTITLE#6.end(1) GetDescription(23).end(1) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(23) def23.Part('CAugmentationDef') GetPDefFromGlobalIndex(123) GetDescription(23) "
     "GetInstance.CreateMenuEntryComponent('GetDescription(23)',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') GetInstance.CreateComponent('PC_SUBTITLE',0) "
     "PC_SUBTITLE#7.SetValue('GetDescription(23)',1,1) GetDescription(23)#2.AddChild(PC_SUBTITLE#7*2) PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#7) "
     "GetInstance.CreateComponent('PC_ICON',0) PC_ICON#6.GetType() GetDescription(23)#2.AddChild(PC_ICON#6*1) PC_UI_FRAME.AddPositionChild(PC_ICON#6) GetDetails(23) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#7.SetName('Augmentation_Descriptions') PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#7) "
     "PC_DESCRIPTION#7.SetValue('GetDetails(23)',1,1) GetDescription(23)#2.AddChild(PC_DESCRIPTION#7*2) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#7) [23: 5=0 valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) GetDescription(23)#2.AddAction([23: 5=0 valid 1]*1) GetDescription(23)#2.AddAction([24: GetDescription(23)#2+18 valid 1]*1) "
     "GetDescription(23)#2.AddAction([2: TEXT_GUI_MENU_AUGMENTGetXString6+18 | 23 valid 1]*1) PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(GetDescription(23)#2*1) end[2: "
     "TEXT_GUI_MENU_AUGMENTGetXString6+18 | 23 valid 1] end[24: GetDescription(23)#2+18 valid 1] end[23: 5=0 valid 1] PC_DESCRIPTION#7.end(1) PC_ICON#6.end(1) "
     "PC_SUBTITLE#7.end(1) GetDescription(23)#2.end(1) PC_SUBTITLE.end(1) PC_TITLE_AUGMENTATIONS.end(1) PC_DESCRIPTION.end(1) PC_SUB_LIST#2.end(1) "
     "GetInstance.CreateComponent('PC_TITLE_WEAPONS',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_WEAPONS*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_WEAPONS) {this+174=0} "
     "texts.GetTextBySymbol('Melee') GetXString() GetInstance.CreateMenuEntryComponent('MeleeGetXString2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(MeleeGetXString2*1) GetInstance.CreateComponent('PC_DESCRIPTION',0) "
     "texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC') PC_DESCRIPTION#8.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC',1,1) "
     "MeleeGetXString2.AddChild(PC_DESCRIPTION#8*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#8) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#8) "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#8.SetValue('MeleeGetXString2',1,1) MeleeGetXString2.AddChild(PC_SUBTITLE#8*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#8) texts.GetTextBySymbol('Ranged') GetXString() "
     "GetInstance.CreateMenuEntryComponent('RangedGetXString1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(RangedGetXString1*1) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION#8.end(1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC') PC_DESCRIPTION#9.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC',1,1) "
     "RangedGetXString1.AddChild(PC_DESCRIPTION#9*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#9) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#9) "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#9.SetValue('RangedGetXString1',1,1) RangedGetXString1.AddChild(PC_SUBTITLE#9*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#9) GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#2.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#2) "
     "GetInstance.CreateComponent('PC_RING_PIC_MELEE',0) MeleeGetXString2.AddChild(PC_RING_PIC_MELEE*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MELEE) "
     "GetInstance.CreateComponent('PC_RING_PIC_RANGED',0) RangedGetXString1.AddChild(PC_RING_PIC_RANGED*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_RANGED) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) MeleeGetXString2.AddChild(PC_SUB_LIST#3*1) PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE*1) PC_SUB_LIST#3.InitialiseOffsets(2) "
     "alive(sword)=1 sword part.GetDamage() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CWeaponDef') GetPDefFromGlobalIndex(111) "
     "IsMeleeWeaponClass(111) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) def11.Part('CWeaponDef') GetPDefFromGlobalIndex(112) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CWeaponDef') GetPDefFromGlobalIndex(113) RefreshActiveWeaponData() the "
     "parent.FindChild('PC_UI_FRAME') RefreshActiveWeaponData() the parent.FindChild('PC_UI_FRAME') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) "
     "def11.Part('CWeaponDef') GetPDefFromGlobalIndex(113) IsMeleeWeaponClass(113) ConstructWieldEntryPC(1,PC_DESCRIPTION_VIEWPORT,PC_UI_FRAME,11) "
     "GetInstance.CreateMenuEntryComponent('INVALID NAME',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') alive(sword)=1 PC_SUB_LIST#3.SetDefaultChild(0) "
     "{this+18c=INVALID NAME} {this+194=PC_SUB_LIST#3} GetEngineGraphic(11) GetInstance.CreateComponent('UI_ASSIGNED_WEAPON_ICON',0) GetEngineGraphic(11) "
     "UI_ASSIGNED_WEAPON_ICON.SetGraphicIndex(911) INVALID NAME.AddChild(UI_ASSIGNED_WEAPON_ICON*1) {this+184=UI_ASSIGNED_WEAPON_ICON} UI_ASSIGNED_WEAPON_ICON.end(1) the "
     "parent.FindChild('PC_UI_FRAME') [2000: 3=11 valid 1]*1.AddParam(INVALID NAME+18,itself) MakeCActionParamString('PC_MODEL') [2000: 3=11 1515870810=5a5a5a5a valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnSelected([2000: 3=11 1515870810=5a5a5a5a valid 1]*1) [2015: valid 1]*1.AddParam(INVALID NAME+18,itself) "
     "INVALID NAME.AddActionOnUnselected([2015: valid 1]*1) [2001: 3=11 valid 1]*1.AddParam(PC_DESCRIPTION_VIEWPORT+18,itself) [2001: 3=11 valid 1]*1.AddParam(INVALID "
     "NAME+18,itself) [2001: 3=11 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnSelected([2001: 3=11 valid 1]*1) [2016: valid 1]*1.AddParam(INVALID "
     "NAME+18,itself) INVALID NAME.AddActionOnUnselected([2016: valid 1]*1) [2004: 3=11 valid 1]*1.AddParam(INVALID NAME+18,itself) [2004: 3=11 9=PC_TITLE#2 "
     "9=TEXT_GUI_MENU_AUGMENTGetXString6 8=5a5a5a01 9=wield entry valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnVisible([2004: 3=11 9=PC_TITLE#2 "
     "9=TEXT_GUI_MENU_AUGMENTGetXString6 8=5a5a5a01 9=wield entry valid 1]*1) PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(INVALID NAME*1) INVALID NAME.AddThingActionParam(11) "
     "INVALID NAME.AddUIActionParam(INVALID NAME+18) end[2004: 3=11 9=PC_TITLE#2 9=TEXT_GUI_MENU_AUGMENTGetXString6 8=5a5a5a01 9=wield entry valid 1] end[2016: valid 1] "
     "end[2001: 3=11 valid 1] end[2015: valid 1] end[2000: 3=11 1515870810=5a5a5a5a valid 1] INVALID NAME.end(1) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CWeaponDef') GetPDefFromGlobalIndex(113) IsMeleeWeaponClass(113) "
     "ConstructWieldEntryPC(0,PC_DESCRIPTION_VIEWPORT,PC_UI_FRAME,12) GetInstance.CreateMenuEntryComponent('INVALID "
     "NAME',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') alive(sword)=1 alive(bow)=1 the parent.FindChild('PC_UI_FRAME') [2000: 3=12 valid "
     "1]*1.AddParam(INVALID NAME#2+18,itself) MakeCActionParamString('PC_MODEL') [2000: 3=12 1515870810=5a5a5a5a valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID "
     "NAME#2.AddActionOnSelected([2000: 3=12 1515870810=5a5a5a5a valid 1]*1) [2015: valid 1]*1.AddParam(INVALID NAME#2+18,itself) INVALID NAME#2.AddActionOnUnselected([2015: "
     "valid 1]*1) [2001: 3=12 valid 1]*1.AddParam(PC_DESCRIPTION_VIEWPORT+18,itself) [2001: 3=12 valid 1]*1.AddParam(INVALID NAME#2+18,itself) [2001: 3=12 valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME#2.AddActionOnSelected([2001: 3=12 valid 1]*1) [2016: valid 1]*1.AddParam(INVALID NAME#2+18,itself) INVALID "
     "NAME#2.AddActionOnUnselected([2016: valid 1]*1) [2004: 3=12 valid 1]*1.AddParam(INVALID NAME#2+18,itself) [2004: 3=12 9=PC_TITLE#2 9=TEXT_GUI_MENU_AUGMENTGetXString6 "
     "8=5a5a5a01 9=wield entry 2 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME#2.AddActionOnVisible([2004: 3=12 9=PC_TITLE#2 9=TEXT_GUI_MENU_AUGMENTGetXString6 "
     "8=5a5a5a01 9=wield entry 2 valid 1]*1) PC_SUB_LIST#3.AddScrollingChildAndSetOffsets(INVALID NAME#2*1) INVALID NAME#2.AddThingActionParam(12) INVALID "
     "NAME#2.AddUIActionParam(INVALID NAME#2+18) end[2004: 3=12 9=PC_TITLE#2 9=TEXT_GUI_MENU_AUGMENTGetXString6 8=5a5a5a01 9=wield entry 2 valid 1] end[2016: valid 1] "
     "end[2001: 3=12 valid 1] end[2015: valid 1] end[2000: 3=12 1515870810=5a5a5a5a valid 1] INVALID NAME#2.end(1) PC_SUB_LIST#3.end(1) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#3.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#3) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#4.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#4) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) RangedGetXString1.AddChild(PC_SUB_LIST#4*1) PC_SUB_LIST#4.AddNonScrollingChild(PC_TITLE#3*1) "
     "PC_SUB_LIST#4.InitialiseOffsets(1) alive(bow)=1 def13.Part('CWeaponDef') GetPDefFromGlobalIndex(113) GetDefinitionManager() "
     "GetDefinitionManager.GetPDefFromGlobalIndex(77) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CWeaponDef') "
     "GetPDefFromGlobalIndex(113) IsMeleeWeaponClass(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CWeaponDef') "
     "GetPDefFromGlobalIndex(113) RefreshActiveWeaponData() the parent.FindChild('PC_UI_FRAME') RefreshActiveWeaponData() the parent.FindChild('PC_UI_FRAME') "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CWeaponDef') GetPDefFromGlobalIndex(113) IsMeleeWeaponClass(113) "
     "ConstructWieldEntryPC(0,PC_DESCRIPTION_VIEWPORT,PC_UI_FRAME,13) GetInstance.CreateMenuEntryComponent('INVALID "
     "NAME',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') alive(sword)=1 alive(bow)=1 {this+188=INVALID NAME#3} {this+190=PC_SUB_LIST#4} "
     "PC_SUB_LIST#4.SetDefaultChild(1) GetEngineGraphic(13) GetInstance.CreateComponent('UI_ASSIGNED_WEAPON_ICON',0) GetEngineGraphic(13) "
     "UI_ASSIGNED_WEAPON_ICON#2.SetGraphicIndex(913) INVALID NAME#3.AddChild(UI_ASSIGNED_WEAPON_ICON#2*1) {this+180=UI_ASSIGNED_WEAPON_ICON#2} UI_ASSIGNED_WEAPON_ICON#2.end(1) "
     "the parent.FindChild('PC_UI_FRAME') [2000: 3=13 valid 1]*1.AddParam(INVALID NAME#3+18,itself) MakeCActionParamString('PC_MODEL') [2000: 3=13 1515870810=5a5a5a5a valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME#3.AddActionOnSelected([2000: 3=13 1515870810=5a5a5a5a valid 1]*1) [2015: valid 1]*1.AddParam(INVALID NAME#3+18,itself) "
     "INVALID NAME#3.AddActionOnUnselected([2015: valid 1]*1) [2001: 3=13 valid 1]*1.AddParam(PC_DESCRIPTION_VIEWPORT+18,itself) [2001: 3=13 valid 1]*1.AddParam(INVALID "
     "NAME#3+18,itself) [2001: 3=13 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME#3.AddActionOnSelected([2001: 3=13 valid 1]*1) [2016: valid 1]*1.AddParam(INVALID "
     "NAME#3+18,itself) INVALID NAME#3.AddActionOnUnselected([2016: valid 1]*1) [2004: 3=13 valid 1]*1.AddParam(INVALID NAME#3+18,itself) [2004: 3=13 9=PC_TITLE#4 "
     "9=TEXT_GUI_MENU_AUGMENTGetXString6 8=5a5a5a01 9=wield entry 3 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME#3.AddActionOnVisible([2004: 3=13 9=PC_TITLE#4 "
     "9=TEXT_GUI_MENU_AUGMENTGetXString6 8=5a5a5a01 9=wield entry 3 valid 1]*1) PC_SUB_LIST#4.AddScrollingChildAndSetOffsets(INVALID NAME#3*1) INVALID "
     "NAME#3.AddThingActionParam(13) INVALID NAME#3.AddUIActionParam(INVALID NAME#3+18) end[2004: 3=13 9=PC_TITLE#4 9=TEXT_GUI_MENU_AUGMENTGetXString6 8=5a5a5a01 9=wield entry "
     "3 valid 1] end[2016: valid 1] end[2001: 3=13 valid 1] end[2015: valid 1] end[2000: 3=13 1515870810=5a5a5a5a valid 1] INVALID NAME#3.end(1) PC_SUB_LIST#4.end(1) "
     "{this+17c=PC_SUB_LIST} PC_TITLE#3.end(1) PC_RING_PIC_RANGED.end(1) PC_RING_PIC_MELEE.end(1) PC_TITLE.end(1) PC_SUBTITLE#9.end(1) RangedGetXString1.end(1) "
     "PC_SUBTITLE#8.end(1) PC_DESCRIPTION#9.end(1) MeleeGetXString2.end(1) PC_TITLE_WEAPONS.end(1) = PC_SUB_LIST available map(0) kept 6 " }, // two swords, a bow and seven augmentations of two kinds, one item of no kind; the first of each kind is in the hand
    { "GetGlobalIndexFromClassIndex=30;items=1;IsMeleeWeaponClass=1;usable=0", 3, "GetInstance.SetWeaponsInventory(this) GetInstance.SetPlayerThing(hero) Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) "
     "{this+180=0} {this+184=0} {this+188=0} {this+18c=0} {this+190=0} {this+194=0} GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) "
     "def12.Part('CWeaponDef') GetPDefFromGlobalIndex(112) IsMeleeWeaponClass(112) the parent.FindChild('PC_UI_FRAME') GetInstance.SetNumberAugmentations(0) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) the parent.FindChild('PC_DESCRIPTION_VIEWPORT') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) "
     "GetInstance.CreateComponent('PC_TITLE_WEAPONS',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_WEAPONS*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_WEAPONS) {this+174=0} "
     "texts.GetTextBySymbol('Melee') GetXString() GetInstance.CreateMenuEntryComponent('MeleeGetXString1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(MeleeGetXString1*1) GetInstance.CreateComponent('PC_DESCRIPTION',0) "
     "texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC') PC_DESCRIPTION.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC',1,1) "
     "MeleeGetXString1.AddChild(PC_DESCRIPTION*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE.SetValue('MeleeGetXString1',1,1) MeleeGetXString1.AddChild(PC_SUBTITLE*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) texts.GetTextBySymbol('Ranged') "
     "GetInstance.CreateMenuEntryComponent('Ranged',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') PC_SUB_LIST.AddScrollingChildAndSetOffsets(Ranged*1) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.end(1) texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC') "
     "PC_DESCRIPTION#2.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC',1,1) Ranged.AddChild(PC_DESCRIPTION#2*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#2) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#2) GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#2.SetValue('Ranged',1,1) Ranged.AddChild(PC_SUBTITLE#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#2) GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#2.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#2) "
     "GetInstance.CreateComponent('PC_RING_PIC_MELEE',0) MeleeGetXString1.AddChild(PC_RING_PIC_MELEE*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MELEE) "
     "GetInstance.CreateComponent('PC_RING_PIC_RANGED',0) Ranged.AddChild(PC_RING_PIC_RANGED*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_RANGED) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) MeleeGetXString1.AddChild(PC_SUB_LIST#2*1) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE*1) PC_SUB_LIST#2.InitialiseOffsets(1) "
     "alive(0)=0 GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CWeaponDef') GetPDefFromGlobalIndex(112) IsMeleeWeaponClass(112) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) def12.Part('CWeaponDef') GetPDefFromGlobalIndex(112) RefreshActiveWeaponData() the "
     "parent.FindChild('PC_UI_FRAME') RefreshActiveWeaponData() the parent.FindChild('PC_UI_FRAME') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) "
     "def12.Part('CWeaponDef') GetPDefFromGlobalIndex(112) IsMeleeWeaponClass(112) ConstructWieldEntryPC(1,PC_DESCRIPTION_VIEWPORT,PC_UI_FRAME,12) "
     "GetInstance.CreateMenuEntryComponent('INVALID NAME',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') alive(0)=0 alive(0)=0 the "
     "parent.FindChild('PC_UI_FRAME') [2000: 3=12 valid 1]*1.AddParam(INVALID NAME+18,itself) MakeCActionParamString('PC_MODEL') [2000: 3=12 1515870810=5a5a5a5a valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnSelected([2000: 3=12 1515870810=5a5a5a5a valid 1]*1) [2015: valid 1]*1.AddParam(INVALID NAME+18,itself) "
     "INVALID NAME.AddActionOnUnselected([2015: valid 1]*1) [2001: 3=12 valid 1]*1.AddParam(PC_DESCRIPTION_VIEWPORT+18,itself) [2001: 3=12 valid 1]*1.AddParam(INVALID "
     "NAME+18,itself) [2001: 3=12 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnSelected([2001: 3=12 valid 1]*1) [2016: valid 1]*1.AddParam(INVALID "
     "NAME+18,itself) INVALID NAME.AddActionOnUnselected([2016: valid 1]*1) [2004: 3=12 valid 1]*1.AddParam(INVALID NAME+18,itself) [2004: 3=12 9=PC_TITLE#2 9=0 8=5a5a5a00 "
     "9=wield entry valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnVisible([2004: 3=12 9=PC_TITLE#2 9=0 8=5a5a5a00 9=wield entry valid 1]*1) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(INVALID NAME*1) INVALID NAME.AddThingActionParam(12) INVALID NAME.AddUIActionParam(INVALID NAME+18) end[2004: 3=12 "
     "9=PC_TITLE#2 9=0 8=5a5a5a00 9=wield entry valid 1] end[2016: valid 1] end[2001: 3=12 valid 1] end[2015: valid 1] end[2000: 3=12 1515870810=5a5a5a5a valid 1] INVALID "
     "NAME.end(1) PC_SUB_LIST#2.end(1) GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#3.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#3) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#4.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#4) Ranged.MakeUnavailable() "
     "{this+17c=PC_SUB_LIST} PC_TITLE#4.end(1) PC_TITLE#3.end(1) PC_RING_PIC_RANGED.end(1) PC_RING_PIC_MELEE.end(1) PC_TITLE.end(1) PC_SUBTITLE#2.end(1) Ranged.end(1) "
     "PC_SUBTITLE.end(1) PC_DESCRIPTION#2.end(1) MeleeGetXString1.end(1) PC_TITLE_WEAPONS.end(1) = PC_SUB_LIST available map(0) kept 2 " }, // one sword, none in the hand, weapons are forbidden
    { "GetGlobalIndexFromClassIndex=30;items=0", 0, "GetInstance.SetWeaponsInventory(this) GetInstance.SetPlayerThing(hero) Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) "
     "{this+180=0} {this+184=0} {this+188=0} {this+18c=0} {this+190=0} {this+194=0} GetAllItems([]) the parent.FindChild('PC_UI_FRAME') GetInstance.SetNumberAugmentations(0) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) the parent.FindChild('PC_DESCRIPTION_VIEWPORT') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) "
     "GetInstance.CreateComponent('PC_TITLE_WEAPONS',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_WEAPONS*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_WEAPONS) {this+174=0} "
     "texts.GetTextBySymbol('Melee') GetInstance.CreateMenuEntryComponent('Melee',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(Melee*1) GetInstance.CreateComponent('PC_DESCRIPTION',0) texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC') "
     "PC_DESCRIPTION.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC',1,1) Melee.AddChild(PC_DESCRIPTION*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE.SetValue('Melee',1,1) Melee.AddChild(PC_SUBTITLE*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) texts.GetTextBySymbol('Ranged') "
     "GetInstance.CreateMenuEntryComponent('Ranged',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') PC_SUB_LIST.AddScrollingChildAndSetOffsets(Ranged*1) "
     "GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.end(1) texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC') "
     "PC_DESCRIPTION#2.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC',1,1) Ranged.AddChild(PC_DESCRIPTION#2*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#2) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#2) GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#2.SetValue('Ranged',1,1) Ranged.AddChild(PC_SUBTITLE#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#2) GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#2.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#2) "
     "GetInstance.CreateComponent('PC_RING_PIC_MELEE',0) Melee.AddChild(PC_RING_PIC_MELEE*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MELEE) "
     "GetInstance.CreateComponent('PC_RING_PIC_RANGED',0) Ranged.AddChild(PC_RING_PIC_RANGED*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_RANGED) Melee.MakeUnavailable() "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#3.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#3) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#4.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#4) Ranged.MakeUnavailable() "
     "{this+17c=PC_SUB_LIST} PC_TITLE#4.end(1) PC_TITLE#3.end(1) PC_RING_PIC_RANGED.end(1) PC_RING_PIC_MELEE.end(1) PC_TITLE#2.end(1) PC_TITLE.end(1) PC_SUBTITLE#2.end(1) "
     "Ranged.end(1) PC_SUBTITLE.end(1) PC_DESCRIPTION#2.end(1) Melee.end(1) PC_TITLE_WEAPONS.end(1) = PC_SUB_LIST available map(0) kept 0 " }, // no items
    { "GetGlobalIndexFromClassIndex=30;items=2;IsMeleeWeaponClass=0", 2, "GetInstance.SetWeaponsInventory(this) GetInstance.SetPlayerThing(hero) Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(30) "
     "{this+180=0} {this+184=0} {this+188=0} {this+18c=0} {this+190=0} {this+194=0} GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CWeaponDef') GetPDefFromGlobalIndex(113) IsMeleeWeaponClass(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) "
     "def14.Part('CWeaponDef') GetPDefFromGlobalIndex(114) IsMeleeWeaponClass(114) the parent.FindChild('PC_UI_FRAME') GetInstance.SetNumberAugmentations(0) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) the parent.FindChild('PC_DESCRIPTION_VIEWPORT') PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) "
     "GetInstance.CreateComponent('PC_TITLE_WEAPONS',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_WEAPONS*1) PC_UI_FRAME.AddPositionChild(PC_TITLE_WEAPONS) {this+174=0} "
     "texts.GetTextBySymbol('Melee') GetInstance.CreateMenuEntryComponent('Melee',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(Melee*1) GetInstance.CreateComponent('PC_DESCRIPTION',0) texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC') "
     "PC_DESCRIPTION.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC',1,1) Melee.AddChild(PC_DESCRIPTION*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION) "
     "PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION) GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE.SetValue('Melee',1,1) Melee.AddChild(PC_SUBTITLE*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE) texts.GetTextBySymbol('Ranged') GetXString() "
     "GetInstance.CreateMenuEntryComponent('RangedGetXString2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChildAndSetOffsets(RangedGetXString2*1) GetInstance.CreateComponent('PC_DESCRIPTION',0) PC_DESCRIPTION.end(1) "
     "texts.GetTextBySymbol('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC') PC_DESCRIPTION#2.SetValue('TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC',1,1) "
     "RangedGetXString2.AddChild(PC_DESCRIPTION#2*1) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_DESCRIPTION#2) PC_UI_FRAME.AddPositionChild(PC_DESCRIPTION#2) "
     "GetInstance.CreateComponent('PC_SUBTITLE',0) PC_SUBTITLE#2.SetValue('RangedGetXString2',1,1) RangedGetXString2.AddChild(PC_SUBTITLE#2*1) "
     "PC_UI_FRAME.AddPositionChild(PC_SUBTITLE#2) GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#2.SetValue('TEXT_GUI_MENU_MELEE',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#2) "
     "GetInstance.CreateComponent('PC_RING_PIC_MELEE',0) Melee.AddChild(PC_RING_PIC_MELEE*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_MELEE) "
     "GetInstance.CreateComponent('PC_RING_PIC_RANGED',0) RangedGetXString2.AddChild(PC_RING_PIC_RANGED*1) PC_UI_FRAME.AddPositionChild(PC_RING_PIC_RANGED) "
     "Melee.MakeUnavailable() GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#3.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#3) "
     "GetInstance.CreateComponent('PC_TITLE',0) PC_TITLE#4.SetValue('TEXT_GUI_MENU_RANGED',1,1) PC_UI_FRAME.AddPositionChild(PC_TITLE#4) "
     "GetInstance.CreateComponent('PC_SUB_LIST',0) RangedGetXString2.AddChild(PC_SUB_LIST#2*1) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE#3*1) "
     "PC_SUB_LIST#2.InitialiseOffsets(2) alive(0)=0 GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CWeaponDef') GetPDefFromGlobalIndex(113) "
     "IsMeleeWeaponClass(113) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) def13.Part('CWeaponDef') GetPDefFromGlobalIndex(113) "
     "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) def14.Part('CWeaponDef') GetPDefFromGlobalIndex(114) RefreshActiveWeaponData() the "
     "parent.FindChild('PC_UI_FRAME') RefreshActiveWeaponData() the parent.FindChild('PC_UI_FRAME') GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(13) "
     "def13.Part('CWeaponDef') GetPDefFromGlobalIndex(113) IsMeleeWeaponClass(113) ConstructWieldEntryPC(0,PC_DESCRIPTION_VIEWPORT,PC_UI_FRAME,13) "
     "GetInstance.CreateMenuEntryComponent('INVALID NAME',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') alive(sword)=1 alive(0)=0 the "
     "parent.FindChild('PC_UI_FRAME') [2000: 3=13 valid 1]*1.AddParam(INVALID NAME+18,itself) MakeCActionParamString('PC_MODEL') [2000: 3=13 1515870810=5a5a5a5a valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnSelected([2000: 3=13 1515870810=5a5a5a5a valid 1]*1) [2015: valid 1]*1.AddParam(INVALID NAME+18,itself) "
     "INVALID NAME.AddActionOnUnselected([2015: valid 1]*1) [2001: 3=13 valid 1]*1.AddParam(PC_DESCRIPTION_VIEWPORT+18,itself) [2001: 3=13 valid 1]*1.AddParam(INVALID "
     "NAME+18,itself) [2001: 3=13 valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnSelected([2001: 3=13 valid 1]*1) [2016: valid 1]*1.AddParam(INVALID "
     "NAME+18,itself) INVALID NAME.AddActionOnUnselected([2016: valid 1]*1) [2004: 3=13 valid 1]*1.AddParam(INVALID NAME+18,itself) [2004: 3=13 9=PC_TITLE#4 9=0 8=5a5a5a01 "
     "9=wield entry valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME.AddActionOnVisible([2004: 3=13 9=PC_TITLE#4 9=0 8=5a5a5a01 9=wield entry valid 1]*1) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(INVALID NAME*1) INVALID NAME.AddThingActionParam(13) INVALID NAME.AddUIActionParam(INVALID NAME+18) end[2004: 3=13 "
     "9=PC_TITLE#4 9=0 8=5a5a5a01 9=wield entry valid 1] end[2016: valid 1] end[2001: 3=13 valid 1] end[2015: valid 1] end[2000: 3=13 1515870810=5a5a5a5a valid 1] INVALID "
     "NAME.end(1) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) def14.Part('CWeaponDef') GetPDefFromGlobalIndex(114) IsMeleeWeaponClass(114) "
     "ConstructWieldEntryPC(0,PC_DESCRIPTION_VIEWPORT,PC_UI_FRAME,14) GetInstance.CreateMenuEntryComponent('INVALID "
     "NAME',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') alive(sword)=1 alive(0)=0 the parent.FindChild('PC_UI_FRAME') [2000: 3=14 valid "
     "1]*1.AddParam(INVALID NAME#2+18,itself) MakeCActionParamString('PC_MODEL') [2000: 3=14 1515870810=5a5a5a5a valid 1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID "
     "NAME#2.AddActionOnSelected([2000: 3=14 1515870810=5a5a5a5a valid 1]*1) [2015: valid 1]*1.AddParam(INVALID NAME#2+18,itself) INVALID NAME#2.AddActionOnUnselected([2015: "
     "valid 1]*1) [2001: 3=14 valid 1]*1.AddParam(PC_DESCRIPTION_VIEWPORT+18,itself) [2001: 3=14 valid 1]*1.AddParam(INVALID NAME#2+18,itself) [2001: 3=14 valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME#2.AddActionOnSelected([2001: 3=14 valid 1]*1) [2016: valid 1]*1.AddParam(INVALID NAME#2+18,itself) INVALID "
     "NAME#2.AddActionOnUnselected([2016: valid 1]*1) [2004: 3=14 valid 1]*1.AddParam(INVALID NAME#2+18,itself) [2004: 3=14 9=PC_TITLE#4 9=0 8=5a5a5a01 9=wield entry 2 valid "
     "1]*1.AddParam(PC_UI_FRAME+18,itself) INVALID NAME#2.AddActionOnVisible([2004: 3=14 9=PC_TITLE#4 9=0 8=5a5a5a01 9=wield entry 2 valid 1]*1) "
     "PC_SUB_LIST#2.AddScrollingChildAndSetOffsets(INVALID NAME#2*1) INVALID NAME#2.AddThingActionParam(14) INVALID NAME#2.AddUIActionParam(INVALID NAME#2+18) end[2004: 3=14 "
     "9=PC_TITLE#4 9=0 8=5a5a5a01 9=wield entry 2 valid 1] end[2016: valid 1] end[2001: 3=14 valid 1] end[2015: valid 1] end[2000: 3=14 1515870810=5a5a5a5a valid 1] INVALID "
     "NAME#2.end(1) PC_SUB_LIST#2.end(1) {this+17c=PC_SUB_LIST} PC_TITLE#3.end(1) PC_RING_PIC_RANGED.end(1) PC_RING_PIC_MELEE.end(1) PC_TITLE#2.end(1) PC_TITLE.end(1) "
     "PC_SUBTITLE#2.end(1) RangedGetXString2.end(1) PC_SUBTITLE.end(1) PC_DESCRIPTION#2.end(1) Melee.end(1) PC_TITLE_WEAPONS.end(1) = PC_SUB_LIST available map(0) kept 3 " }, // two bows, none in the hand
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Object* game = Make("game", 0x60); g_PMainGameComponent[0] = (D)game->at; FIELD(game->at, 0x14, D) = (D)Make("texts", 0x10)->at; FIELD(game->at, 0x1c, D) = (D)Make("players", 0x10)->at; Object* hero = Make("hero", 0x240); FIELD(self, 4, D) = (D)hero->at; FIELD(self, 0, D) = 0; Object* parent = Make("the parent", 0x400, t_CComponent); D h = Has(hero, 41, "hero part"); FIELD(h, 0xc, char) = (char)Answer("usable", 1); static const char* names[] = { "sword", "bow" }; for (int k = 0; k < 2; ++k) { Object* o = Make(names[k], 0x240); FIELD(o->at, 0x91, char) = 2; FIELD(o->at, 0x8c, unsigned short) = (unsigned short)(k ? 13 : 11); FIELD(o->at, 0x70, D) = Def(k ? 13 : 11); Has(o, 72, k ? "bow part" : "sword part"); FIELD(self, k ? 0x145 : 0x138, D) = set >> k & 1 ? 0 : (D)o->at; }
    RingHead(self + 0x198); RingAdd(self + 0x198, 12); TreeHead(self + 0x170); TreeAdd(self + 0x170, 3, 24); for (int k = 0x180; k < 0x198; k += 4) FIELD(self, k, D) = 5;
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; Dirty(); { A1 a = { { (D)parent->at } }; D r = Subject(self, 0, a); Put("= "); Value(r, 0); Put(" "); } g_inside = false; Look(); AllStates(); EndRing(self + 0x198, "available", 1); EndTree(self + 0x170, "map", 1); Rest(); for (int k = 0; k < 2; ++k) Release(FIELD(Named(names[k])->at, 0x70, D)); CHECK(g_pointers == 0); g_pointers = 0;
    CHECK(g_lives == 0); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && *(long*)(g_objects[i].at + 4) != 5) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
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
    for (i = 0; i < 154; ++i) t_CMenuEntry[i] = (void*)Trap;
    t_Manager[0] = (void*)SetEvent;
    t_Manager[15] = (void*)SetWeaponsInventory;
    t_Manager[26] = (void*)SetPlayerThing;
    t_Manager[30] = (void*)SetNumberAugmentations;
    t_Observer[3] = (void*)ObserveEvent;
    t_CComponent[1] = (void*)Update;
    t_CComponent[3] = (void*)FindChild;
    t_CComponent[14] = (void*)GetColour;
    t_CComponent[15] = (void*)SetPosition;
    t_CComponent[26] = (void*)GetRenderZoom;
    t_CComponent[30] = (void*)SetRenderColour;
    t_CComponent[59] = (void*)AddChild;
    t_CComponent[65] = (void*)GetType;
    t_CComponent[66] = (void*)AddAction;
    t_CComponent[67] = (void*)AddActionOnSelected;
    t_CComponent[83] = (void*)SetName;
    t_CComponent[92] = (void*)MakeUnavailable;
    t_CComponent[124] = (void*)AddPositionChild;
    t_CZoomingComponent[1] = (void*)Update_2;
    t_CZoomingComponent[3] = (void*)FindChild;
    t_CZoomingComponent[14] = (void*)GetColour;
    t_CZoomingComponent[15] = (void*)SetPosition;
    t_CZoomingComponent[26] = (void*)GetRenderZoom;
    t_CZoomingComponent[30] = (void*)SetRenderColour;
    t_CZoomingComponent[59] = (void*)AddChild;
    t_CZoomingComponent[65] = (void*)GetType;
    t_CZoomingComponent[66] = (void*)AddAction;
    t_CZoomingComponent[67] = (void*)AddActionOnSelected;
    t_CZoomingComponent[83] = (void*)SetName;
    t_CZoomingComponent[92] = (void*)MakeUnavailable;
    t_CZoomingComponent[124] = (void*)AddPositionChild;
    t_CZoomingComponent[142] = (void*)Pan;
    t_CZoomingComponent[144] = (void*)SetMaxZoom;
    t_CZoomingComponent[145] = (void*)SetZoomCenter;
    t_CList[1] = (void*)Update_3;
    t_CList[3] = (void*)FindChild;
    t_CList[14] = (void*)GetColour;
    t_CList[15] = (void*)SetPosition;
    t_CList[26] = (void*)GetRenderZoom;
    t_CList[30] = (void*)SetRenderColour;
    t_CList[59] = (void*)AddChild;
    t_CList[65] = (void*)GetType;
    t_CList[66] = (void*)AddAction;
    t_CList[67] = (void*)AddActionOnSelected_2;
    t_CList[83] = (void*)SetName;
    t_CList[92] = (void*)MakeUnavailable;
    t_CList[124] = (void*)AddPositionChild;
    t_CList[142] = (void*)GetSelectedChild;
    t_CList[144] = (void*)AddScrollingChild;
    t_CList[145] = (void*)AddNonScrollingChild;
    t_CList[150] = (void*)SetNextScrollingChildAlpha;
    t_CList[151] = (void*)SetNextScrollingChildPosition;
    t_CList[152] = (void*)AddScrollingChildAndSetOffsets;
    t_CList[153] = (void*)AddScrollingChildDynamicallyAndSetOffsets;
    t_CList[156] = (void*)InitialiseOffsets;
    t_CList[158] = (void*)SetDefaultChild;
    t_CViewport[1] = (void*)Update_2;
    t_CViewport[3] = (void*)FindChild;
    t_CViewport[14] = (void*)GetColour;
    t_CViewport[15] = (void*)SetPosition;
    t_CViewport[26] = (void*)GetRenderZoom;
    t_CViewport[30] = (void*)SetRenderColour;
    t_CViewport[59] = (void*)AddChild;
    t_CViewport[65] = (void*)GetType;
    t_CViewport[66] = (void*)AddAction;
    t_CViewport[67] = (void*)AddActionOnSelected;
    t_CViewport[83] = (void*)SetName;
    t_CViewport[92] = (void*)MakeUnavailable;
    t_CViewport[124] = (void*)AddPositionChild;
    t_CViewport[142] = (void*)AddFakeChild;
    t_CComponentContainer[1] = (void*)Update_2;
    t_CComponentContainer[3] = (void*)FindChild;
    t_CComponentContainer[14] = (void*)GetColour;
    t_CComponentContainer[15] = (void*)SetPosition;
    t_CComponentContainer[26] = (void*)GetRenderZoom;
    t_CComponentContainer[30] = (void*)SetRenderColour;
    t_CComponentContainer[59] = (void*)AddChild;
    t_CComponentContainer[65] = (void*)GetType;
    t_CComponentContainer[66] = (void*)AddAction;
    t_CComponentContainer[67] = (void*)AddActionOnSelected;
    t_CComponentContainer[83] = (void*)SetName;
    t_CComponentContainer[92] = (void*)MakeUnavailable;
    t_CComponentContainer[124] = (void*)AddPositionChild;
    t_CComponentContainer[142] = (void*)AddTextLine;
    t_CText[1] = (void*)Update_2;
    t_CText[3] = (void*)FindChild;
    t_CText[14] = (void*)GetColour;
    t_CText[15] = (void*)SetPosition;
    t_CText[26] = (void*)GetRenderZoom;
    t_CText[30] = (void*)SetRenderColour;
    t_CText[59] = (void*)AddChild;
    t_CText[65] = (void*)GetType;
    t_CText[66] = (void*)AddAction;
    t_CText[67] = (void*)AddActionOnSelected;
    t_CText[83] = (void*)SetName;
    t_CText[92] = (void*)MakeUnavailable;
    t_CText[124] = (void*)AddPositionChild;
    t_CText[142] = (void*)GetValue;
    t_CText[144] = (void*)SetValue;
    t_CText[145] = (void*)SetValue_2;
    t_CText[150] = (void*)GetAlignment;
    t_CSprite[1] = (void*)Update_2;
    t_CSprite[3] = (void*)FindChild;
    t_CSprite[14] = (void*)GetColour;
    t_CSprite[15] = (void*)SetPosition;
    t_CSprite[26] = (void*)GetRenderZoom;
    t_CSprite[30] = (void*)SetRenderColour;
    t_CSprite[59] = (void*)AddChild;
    t_CSprite[65] = (void*)GetType;
    t_CSprite[66] = (void*)AddAction;
    t_CSprite[67] = (void*)AddActionOnSelected;
    t_CSprite[83] = (void*)SetName;
    t_CSprite[92] = (void*)MakeUnavailable;
    t_CSprite[124] = (void*)AddPositionChild;
    t_CSprite[142] = (void*)SetAngle;
    t_CSprite[144] = (void*)SetHeight;
    t_CSprite[145] = (void*)SetGraphicIndex;
    t_CMesh[1] = (void*)Update_4;
    t_CMesh[3] = (void*)FindChild;
    t_CMesh[14] = (void*)GetColour;
    t_CMesh[15] = (void*)SetPosition;
    t_CMesh[26] = (void*)GetRenderZoom;
    t_CMesh[30] = (void*)SetRenderColour;
    t_CMesh[59] = (void*)AddChild;
    t_CMesh[65] = (void*)GetType;
    t_CMesh[66] = (void*)AddAction;
    t_CMesh[67] = (void*)AddActionOnSelected;
    t_CMesh[83] = (void*)SetName;
    t_CMesh[92] = (void*)MakeUnavailable;
    t_CMesh[124] = (void*)AddPositionChild;
    t_CMesh[142] = (void*)GetMeshIndex;
    t_CMesh[144] = (void*)SetHeight_2;
    t_CMesh[145] = (void*)SetWidth;
    t_CWorld[1] = (void*)PostLoadInit;
    t_CWorld[3] = (void*)GetThingManager;
    t_CTCPhysicsBase[1] = (void*)OnSerialise;
    t_CTCPhysicsBase[3] = (void*)ConstructFromParams;
    t_CTCPhysicsBase[14] = (void*)OnKill;
    t_CTCPhysicsBase[15] = (void*)OnLevelUnload;
    t_CTCPhysicsBase[26] = (void*)GlobalUpdate;
    t_CTCPhysicsBase[30] = (void*)SetPosition_2;
    t_CTCPhysicsBase[59] = (void*)CanCollideWithLandscape;
    t_CTCPhysicsBase[65] = (void*)GetFacingAngleXZ;
    t_CTCPhysicsBase[66] = (void*)SetFacingAngleXY;
    t_CTCPhysicsBase[67] = (void*)SetFacingAngleYZ;
    t_CTCPhysicsBase[83] = (void*)IsPushableByHero;
    t_CTCPhysicsBase[92] = (void*)HasCollidedWithLandscapeAt;
    t_CMenuEntry[1] = (void*)Update;
    t_CMenuEntry[3] = (void*)FindChild;
    t_CMenuEntry[14] = (void*)GetColour;
    t_CMenuEntry[15] = (void*)SetPosition;
    t_CMenuEntry[26] = (void*)GetRenderZoom;
    t_CMenuEntry[30] = (void*)SetRenderColour;
    t_CMenuEntry[59] = (void*)AddChild;
    t_CMenuEntry[65] = (void*)GetType;
    t_CMenuEntry[66] = (void*)AddAction;
    t_CMenuEntry[67] = (void*)AddActionOnSelected;
    t_CMenuEntry[83] = (void*)SetName;
    t_CMenuEntry[92] = (void*)MakeUnavailable;
    t_CMenuEntry[124] = (void*)AddPositionChild;
    t_CMenuEntry[150] = (void*)AddThingActionParam;
    t_CMenuEntry[151] = (void*)AddUIActionParam;
    t_CMenuEntry[152] = (void*)AddActionOnUnselected;
    t_CMenuEntry[153] = (void*)AddActionOnVisible;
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
    t_CMenuEntry[0] = (void*)EndObject;
    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        Run(g_cases[i]);
        if (strcmp(g_log, g_cases[i].log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, g_log, g_cases[i].log); }
    }
    if (g_fails) { printf("005c9a95 FAIL\n"); return 1; }
    printf("005c9a95_TEST PASS\n");
    return 0;
}
