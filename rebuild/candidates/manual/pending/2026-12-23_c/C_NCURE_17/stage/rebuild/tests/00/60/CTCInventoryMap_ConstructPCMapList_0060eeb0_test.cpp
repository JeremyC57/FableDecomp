// Behaviour test of 0x0060EEB0, run on the object of the row: the list of the map is built for the PC, for looking at or for teleporting
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Every text and every
// piece of memory has to be given back once, and the reference counts of the definitions have to be the old ones at the end.
// Every case runs twice: with other holders of the definitions, and without, so that the last release ends them ("ends def5" in the log).
#define ROW "0060eeb0"
#define OWN_NAMES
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

// Texts: a string object holds the address of a record { text, length } of the test; made and ended once.
static const void* g_live[600]; static int g_lives;
static const char* Keep(const char* a) { static char pool[200000]; static int at; for (int i = 0; i < at; i += (int)strlen(pool + i) + 1) if (!strcmp(pool + i, a)) return pool + i; char* p = pool + at; strcpy(p, a); at += (int)strlen(p) + 1; CHECK(at < 199000); return p; }
static D g_recs[1500][2];
static bool TextsAreWhole() { for (int i = 0; g_recs[i][0]; ++i) if (g_recs[i][1] != strlen((const char*)g_recs[i][0])) return false; return true; }   // the function only reads them
static D Word(const char* text) { const char* k = Keep(text); int i = 0; for (; g_recs[i][0]; ++i) if (g_recs[i][0] == (D)k) return (D)g_recs[i]; CHECK(i < 1499); g_recs[i][0] = (D)k; g_recs[i][1] = strlen(k); return (D)g_recs[i]; }
static int Lives(const void* p) { for (int i = 0; i < g_lives; ++i) if (g_live[i] == p) return i; return -1; }
static void NewText(D s, const char* text) { CHECK(Lives((void*)s) < 0); *(D*)s = Word(text); g_live[g_lives++] = (void*)s; }
static void EndText(D s) { int i = Lives((void*)s); if (i < 0) { CHECK(!"ends a text that is not there"); return; } g_live[i] = g_live[--g_lives]; }
static const char* Text(D s) { const char** t = *(const char***)s; return t ? *t : ""; }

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
static void* t_Manager[45];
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
static void* t_HeroScreen[4];
static bool Like(const char* name, const char* whole) { int n = (int)strlen(whole); return !strncmp(name, whole, n) && (!name[n] || name[n] == '#'); }

static void** Table(const char* cls, const char* name) { (void)cls; (void)name;  if (Like(name, "PC_WORLD_MAP") || Like(name, "UI_WORLD_MAP")) return t_CZoomingComponent; if (Like(name, "PC_SUB_LIST") || Like(name, "UI_SUB_LIST") || Like(name, "PC_MAP_LIST") || Like(name, "PC_TELEPORT_LIST") || Like(name, "UI_LIST_MAP") || Like(name, "UI_LIST_TELEPORT") || Like(name, "PC_QUESTS_MENU") || Like(name, "UI_QUESTS_SELECTION_MENU") || Like(name, "the list") || Like(name, "the frame list") || Like(name, "PC_LOGBOOK_CATEGORIES") || Like(name, "Category_Child_Sell_List")) return t_CList; if (strstr(name, "SPRITE") || strstr(name, "ICON") || strstr(name, "MARKER")) return t_CSprite; if (strstr(name, "VIEWPORT")) return t_CViewport; if (strstr(name, "CONTAINER")) return t_CComponentContainer; if (Like(name, "PC_MODEL")) return t_CMesh; if (strstr(name, "TITLE") || strstr(name, "ubtitle") || strstr(name, "_TEXT") || strstr(name, "FindFirstChildOfType") || strstr(name, "GOLD_AMOUNT") || Like(name, "PC_DESCRIPTION")) return t_CText; if (!strcmp(cls, "CComponent")) return t_CComponent; if (!strcmp(cls, "CWorld")) return t_CWorld; if (!strcmp(cls, "CWorldMap")) return t_CWorldMap; return 0; }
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
        case 'g': case 'G': { D* v = (D*)a[i]; Held(v[0]); if (v[1]) Put("*%ld", *(long*)v[1]); break; }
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
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; }; struct A4 { D v[4]; }; struct A5 { D v[5]; }; struct A8 { D v[8]; };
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

CALL(1, GetRegionsToDisplay, SIG("GetRegionsToDisplay", true, "p", 'v', ""))
CALL0(PeekWorld, SIG("PeekWorld", true, "", 'p', "CWorld"))
CALL(1, GetRegion, SIG("GetRegion", true, "i", 'p', "CRegion"))
CALL0(GetWorldMap, SIG("GetWorldMap", true, "", 'p', "CWorldMap"))
CALL(1, GetRegionNumberMapIsIn, SIG("GetRegionNumberMapIsIn", true, "i", 'i', ""))
CALL0(GetRegionCount, SIG("GetRegionCount", true, "", 'i', ""))
CALL(1, GetRegionTeleporter, SIG("GetRegionTeleporter", true, "R", 'p', "CThing"))
CALL0(GetLoadedRegion, SIG("GetLoadedRegion", true, "", 'i', ""))
CALL(1, GetTeleporterRegionName, SIG("GetTeleporterRegionName", true, "", 'S', ""))
CALL0(PeekWorldMap, SIG("PeekWorldMap", true, "", 'p', "CWorldMap"))
CALL0(Get, SIG("Get", false, "", 'p', "CGameDefinitionManager"))
CALL(2, GetGlobalIndexFromClassIndex, SIG("GetGlobalIndexFromClassIndex", true, "si", 'i', ""))
CALL0(GetInstance, SIG("GetInstance", false, "", 'p', "CManager"))
CALL(2, CreateComponent, SIG("CreateComponent", true, "sb", 'p', "CComponent"))
CALL(1, GetUIScale, SIG("GetUIScale", true, "", '2', ""))
CALL(2, GetTextBySymbol, SIG("GetTextBySymbol", true, "s", 'S', ""))
CALL(8, CreateMenuEntryComponent, SIG("CreateMenuEntryComponent", true, "sffsftft", 'p', "CComponent"))
CALL(3, ConstructRegionDescription, SIG("ConstructRegionDescription", true, "pRb", 'v', ""))
CALL(1, GetMiniMapGraphic, SIG("GetMiniMapGraphic", true, "R", 'i', ""))
CALL(2, CreateMiniMapMarkers, SIG("CreateMiniMapMarkers", true, "pR", 'v', ""))
CALL(1, GetWorldMapOffset, SIG("GetWorldMapOffset", true, "", '2', ""))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL0(GetMainPlayer, SIG("GetMainPlayer", true, "", 'p', "CPlayer"))
CALL0(GetPControlledCreature, SIG("GetPControlledCreature", true, "", 'p', "CThingPlayerCreature"))
CALL(1, GetRegion_2, SIG("GetRegion", true, "i", 'p', "CRegion"))
CALL0(IsCore, SIG("IsCore", true, "", 'b', ""))
CALL0(IsOptional, SIG("IsOptional", true, "", 'b', ""))
CALL0(IsVignette, SIG("IsVignette", true, "", 'b', ""))
CALL(1, GetRegionName, SIG("GetRegionName", true, "", 'S', ""))
CALL0(GetWorldMapNameGraphic, SIG("GetWorldMapNameGraphic", true, "", 'i', ""))
CALL(1, GetNameGraphicOffset, SIG("GetNameGraphicOffset", true, "", '2', ""))
CALL(1, SetEvent, SIG("SetEvent", true, "i", 'v', ""))
CALL(1, AddObserver, SIG("AddObserver", true, "p", 'v', ""))
CALL(1, ObserveEvent, SIG("ObserveEvent", true, "i", 'v', ""))
CALL(1, Update, SIG("Update", true, "f", 'v', ""))
CALL(5, Draw, SIG("Draw", true, "ppipp", 'v', ""))
CALL(1, FindChild, SIG("FindChild", true, "t", 'p', "CComponent"))
CALL(1, SetColour, SIG("SetColour", true, "p", 'v', ""))
CALL(1, GetPosition, SIG("GetPosition", true, "", '2', ""))
CALL(1, AddChild, SIG("AddChild", true, "g", 'v', ""))
CALL0(GetDeletion, SIG("GetDeletion", true, "", 'p', "CDeletion"))
CALL0(GetType, SIG("GetType", true, "", 'i', ""))
CALL(1, AddAction, SIG("AddAction", true, "g", 'v', ""))
CALL(1, AddActionOnBack, SIG("AddActionOnBack", true, "g", 'v', ""))
CALL0(GetStates, SIG("GetStates", true, "", 'p', "CUIState>>>"))
CALL(1, AddPositionChild, SIG("AddPositionChild", true, "p", 'v', ""))
CALL(1, Update_2, SIG("Update", true, "f", 'v', ""))
CALL(2, Pan, SIG("Pan", true, "v", 'v', ""))
CALL(1, SetMinZoom, SIG("SetMinZoom", true, "2", 'v', ""))
CALL(1, SetMaxZoom, SIG("SetMaxZoom", true, "2", 'v', ""))
CALL(1, SetZoomCenter, SIG("SetZoomCenter", true, "2", 'v', ""))
CALL(1, Update_3, SIG("Update", true, "f", 'v', ""))
CALL0(GetSelectedChild, SIG("GetSelectedChild", true, "", 'i', ""))
CALL(1, AddScrollingChildDynamically, SIG("AddScrollingChildDynamically", true, "g", 'v', ""))
CALL(1, AddScrollingChild, SIG("AddScrollingChild", true, "g", 'v', ""))
CALL(1, AddNonScrollingChild, SIG("AddNonScrollingChild", true, "g", 'v', ""))
CALL(1, AddScrollingChildAndSetOffsets, SIG("AddScrollingChildAndSetOffsets", true, "g", 'v', ""))
CALL(1, InitialiseOffsets, SIG("InitialiseOffsets", true, "i", 'v', ""))
CALL(1, SetDefaultChild, SIG("SetDefaultChild", true, "i", 'v', ""))
CALL(5, Draw_2, SIG("Draw", true, "ppipp", 'v', ""))
CALL(1, AddFakeChild, SIG("AddFakeChild", true, "p", 'v', ""))
CALL(4, AddTextLine, SIG("AddTextLine", true, "shti", 'v', ""))
CALL(4, AddTextLine_2, SIG("AddTextLine", true, "shii", 'v', ""))
CALL0(GetValue, SIG("GetValue", true, "", 'p', "CWideString"))
CALL(3, SetValue, SIG("SetValue", true, "isb", 'v', ""))
CALL(3, SetValue_2, SIG("SetValue", true, "sbb", 'v', ""))
CALL(3, SetValue_3, SIG("SetValue", true, "sbb", 'v', ""))
CALL(5, Draw_3, SIG("Draw", true, "ppipp", 'v', ""))
CALL(1, SetAngle, SIG("SetAngle", true, "f", 'v', ""))
CALL(1, SetWidth, SIG("SetWidth", true, "i", 'v', ""))
CALL(1, SetHeight, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetGraphicIndex, SIG("SetGraphicIndex", true, "i", 'v', ""))
CALL(1, Update_4, SIG("Update", true, "f", 'v', ""))
CALL(5, Draw_4, SIG("Draw", true, "ppipp", 'v', ""))
CALL0(GetMeshIndex, SIG("GetMeshIndex", true, "", 'i', ""))
CALL(1, SetMeshIndex, SIG("SetMeshIndex", true, "i", 'v', ""))
CALL(1, SetHeight_2, SIG("SetHeight", true, "i", 'v', ""))
CALL(1, SetWidth_2, SIG("SetWidth", true, "i", 'v', ""))
CALL0(PostLoadInit, SIG("PostLoadInit", true, "", 'v', ""))
CALL(2, LoadWorldFromFile, SIG("LoadWorldFromFile", true, "pi", 'v', ""))
CALL0(GetThingManager, SIG("GetThingManager", true, "", 'p', "CThingManager"))
CALL0(PeekWorldMap_2, SIG("PeekWorldMap", true, "", 'p', "CWorldMap"))
CALL(1, GetMapNumberAt, SIG("GetMapNumberAt", true, "3", 'i', ""))
FCALL0(GetFacingAngleXY, SIG("GetFacingAngleXY", true, "", 'f', ""))
CALL(1, GetScreenName, SIG("GetScreenName", true, "", 'S', ""))
CALL0(GetPlayerMode, SIG("GetPlayerMode", true, "", 'i', ""))
CALL0(GetScreenType, SIG("GetScreenType", true, "", 'i', ""))
CALL0(IsInventoryScreen, SIG("IsInventoryScreen", true, "", 'b', ""))

// Every kind of parameter has one class of its own.
static void IsParam(D* p) { static D tables[16]; int known = 0;  CHECK(known && p[1] < 16); D& t = tables[p[1] & 15]; if (!t) t = p[0]; CHECK(t == p[0]); }
// std::set<EClothingSuitPart>: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
extern "C" D __fastcall SetInsert(D self, D, A2 a) { D* v[40]; D* set = (D*)self; int n = Nodes((D*)set[0], v), i = 0; long key = *(long*)a.v[1]; while (i < n && (long)v[i][4] < key) ++i; CHECK(i == n || (long)v[i][4] != key); for (int k = n; k > i; --k) v[k] = v[k - 1]; v[i] = (D*)malloc(20); v[i][0] = 1; v[i][4] = key; Chain(set, v, n + 1); ((D*)a.v[0])[0] = (D)v[i]; *(char*)(a.v[0] + 4) = 1; return a.v[0]; }
extern "C" D __fastcall SetErase(D self, D, A1 a) { D* v[40]; D* set = (D*)self; int n = Nodes((D*)set[0], v), i = 0; long key = *(long*)a.v[0]; Look(); Put("erase(%ld) ", key); while (i < n && (long)v[i][4] != key) ++i; if (i == n) return 0; Give(v[i]); for (; i + 1 < n; ++i) v[i] = v[i + 1]; Chain(set, v, n - 1); return 1; }
static void Held(D v);
// What an action holds: its kind and the two rings of parameters. The parameters have kinds and values of their own.
static void EndRing(D* h, bool values) { for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; if (values) { Piece* p = Part(k[2]); if (p && p->live) { p->live = false; if (((long*)k[2])[1] == 4) EndText(k[2] + 8); } } Give(k); } Give(h); }
static void Action(D* a) { RingIsWhole((D*)a[1]); RingIsWhole((D*)a[2]); Put("[%ld:", (long)a[0]); for (D* n = (D*)*(D*)a[1]; n != (D*)a[1]; n = (D*)n[0]) { D* p = (D*)n[2]; if (Find((D)p)) { Put(" "); Value((D)p, 0); continue; } Put(" %ld", (long)p[1]); IsParam(p); if (p[1] == 4) Put("='%s'", Text((D)&p[2])); else { Put("="); Value(p[2], 0); } } if (*(D*)a[2] != a[2]) { Put(" |"); for (D* m = (D*)*(D*)a[2]; m != (D*)a[2]; m = (D*)m[0]) Put(" %ld", (long)m[2]); } Put(" valid %d]", *(char*)&a[3]); }
extern "C" void __fastcall EndAction(D* a, D) { Look(); Put("end"); Action(a); Put(" "); EndRing((D*)a[1], true); EndRing((D*)a[2], false); Give(a); }
static void EndActions(D* v) { D* at = (D*)v[0]; for (; at < (D*)v[1]; at += 2) { Put("kept*%ld", *(long*)at[1]); Action((D*)at[0]); Put(" "); if (--*(long*)at[1] == 0) { EndAction((D*)at[0], 0); Give((void*)at[1]); } } Give((void*)v[0]); v[0] = v[1] = v[2] = 0; }
extern "C" void __fastcall AddTarget(D self, D, A2 a) { D* c = (D*)a.v[1]; Look(); Action((D*)c[0]); Put("*%ld.AddParam(", *(long*)c[1]); Value(a.v[0], 0); Put(",%s) ", c[0] == self ? "itself" : "?"); }
static void Set(D self, const char* text) { *(D*)self = Word(text); }
// Texts are joined, compared and copied as they are; "/" stands for the end of a line.
static void Join(D to, const char* a, const char* b) { char t[2000]; _snprintf(t, 1999, "%s%s", a, b); t[1999] = 0; NewText(to, t); }
static const char* Narrow(D wide) { static char t[100]; int k = 0; for (const unsigned short* w = (const unsigned short*)wide; *w && k < 99; ++w) t[k++] = *w == '\n' ? '/' : (char)*w; t[k] = 0; return t; }
extern "C" D __fastcall NoText(D self, D) { NewText(self, ""); return self; }
extern "C" D __fastcall WideText(D self, D, A1 a) { NewText(self, Narrow(a.v[0])); return self; }
extern "C" D __fastcall JoinWideText(D to, D a, A1 b) { Join(to, Narrow(a), Text(b.v[0])); return to; }
extern "C" D __fastcall JoinTexts(D to, D a, A1 b) { Join(to, Text(a), Text(b.v[0])); return to; }
extern "C" D __fastcall JoinTextWide(D to, D a, A1 b) { Join(to, Text(a), Narrow(b.v[0])); return to; }
extern "C" D __fastcall JoinCharText(D to, D a, A1 b) { Join(to, (const char*)a, Text(b.v[0])); return to; }
extern "C" D __fastcall AddText(D self, D, A1 a) { char t[2000]; _snprintf(t, 1999, "%s%s", Text(self), Text(a.v[0])); t[1999] = 0; Set(self, t); return self; }
extern "C" D __fastcall UpperText(D self, D, A1 to) { char t[200]; _snprintf(t, 199, "UPPER(%s)", Text(self)); NewText(to.v[0], t); return to.v[0]; }
extern "C" D __fastcall TextsDiffer(D self, D, A1 a) { return strcmp(Text(self), Text(a.v[0])) != 0; }
extern "C" D __fastcall TextLength(D self, D) { return strlen(Text(self)); }
extern "C" void __cdecl PrintNumber(D self, const unsigned short* form, long n) { char t[30]; sprintf(t, Narrow((D)form), n); Set(self, t); }
// Regions, states of components and things as plain memory; numbers of regions are read from their names.
extern "C" D __fastcall CopyRegion(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x58); return self; }
extern "C" D __fastcall NoRegion(D self, D) { memset((void*)self, 0, 0x58); return self; }
extern "C" void __fastcall EndRegion(D, D) { }
extern "C" D __fastcall NoStateDef(D self, D) { memset((void*)self, 0, 0x7c); return self; }
extern "C" D __fastcall CopyStateDef(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x7c); return self; }
extern "C" D __fastcall NoState(D self, D) { memset((void*)self, 0, 0x24); return self; }
extern "C" D __fastcall CopyState(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x24); return self; }
extern "C" D __fastcall StateOf(D self, D, A1 a) { memset((void*)self, 0, 0x24); float* p = (float*)(a.v[0] + 0x48); FIELD(self, 8, float) = p[0]; FIELD(self, 12, float) = p[1]; FIELD(self, 0x14, D) = *(D*)(a.v[0] + 0x68); for (int k = 0; k < 0x7c; k += 4) if (k < 0x48 || k > 0x4c) if (k != 0x68) if (D v = *(D*)(a.v[0] + k)) { Put("def+%x=", k); Value(v, 0); Put(" "); } return self; }
extern "C" void __fastcall EndResource(D, D) { }
extern "C" D __fastcall NumberOf(D self, D, A1 a) { Look(); const char* t = Text(a.v[0]); long n = 0; for (const char* c = t; *c; ++c) if (*c >= '0' && *c <= '9') { n = atol(c); break; } if (strstr(t, "GetRegionN") && Answer("one region", 0)) n = 1; if (strstr(t, "Guild")) n = (long)Answer("guild", 5); if (Answer("lost", -1) == n) n = 0; Put("number of '%s'=%ld ", t, n); return n; }
extern "C" D __fastcall Shown(D self, D) { return self + 0x1c; }
static void* t_Pointer[2]; static int g_pointers;
extern "C" void __fastcall EndPointer(D, D) { --g_pointers; }
extern "C" D __fastcall DropPointer(D self, D, A1 a) { --g_pointers; if (a.v[0] & 1) operator delete((void*)self); return self; }
extern "C" D __fastcall MakePointer(D* self, D) { t_Pointer[0] = (void*)DropPointer; self[0] = (D)t_Pointer; self[1] = 0; ++g_pointers; return (D)self; }
extern "C" void __fastcall SetPointer(D* self, D, A1 a) { self[1] = a.v[0]; }
extern "C" D __fastcall MoveBytes(const char* first, const char* last, A1 to) { memmove((void*)to.v[0], first, last - first); return to.v[0] + (last - first); }

static void EndAll(D* h, D* n) { if (!n) return; EndAll(h, (D*)n[2]); EndAll(h, (D*)n[3]); Give(n); }
// Everything that a component holds in its states at the end, by key.
static void States(D* h, D* n) { if (!n) return; States(h, (D*)n[2]); Put("%ld:%g %g/", n[4], *(float*)&n[7], *(float*)&n[8]); for (int k = 0; k < 9; ++k) if (k != 2 && k != 3 && (k == 8 ? n[5 + k] & 0xff : n[5 + k])) { Put(" +%x=", 4 * k); Value(k == 8 ? n[5 + k] & 0xff : n[5 + k], 0); } Put("; "); States(h, (D*)n[3]); Give(n); }
static void AllStates() { Look(); for (int i = 0; i < g_count; ++i) { D* m = (D*)(g_objects[i].at + 0x24); D* h = g_objects[i].size == 0x400 ? (D*)m[0] : 0; Object* o = h ? Find((D)h) : 0; if (!o || strcmp(o->name, "states") || !h[1]) continue; Put("states of %s ", g_objects[i].name); States(h, (D*)h[1]); h[1] = 0; h[2] = h[3] = (D)h; m[1] = 0; Known(o); } Known(Named("this")); }
static void NoStates(D* m) { Object* h = Make("states", 0x40); D* p = (D*)h->at; p[2] = p[3] = (D)p; m[0] = (D)p; m[1] = 0; Known(h); }
static D NewHead(int size) { D* h = (D*)Take(size); memset(h, 0, size); h[2] = h[3] = (D)h; return (D)h; }
// The copies that the function ends itself: the four texts and the head of the map belong to the copy.
extern "C" D __fastcall CopyWhole(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x58); static const int at[] = { 0x18, 0x1c, 0x20, 0x28 }; for (int i = 0; i < 4; ++i) NewText(self + at[i], Text(a.v[0] + at[i])); FIELD(self, 0x38, D) = NewHead(0x20); return self; }
static void Numbers(D set, const char* name) { static long key[9]; static const char* names[] = { "%s", "%s.1", "%s.2", "%s.3", "%s.4", 0 }; for (int i = 0; names[i]; ++i) { char b[60]; sprintf(b, names[i], name); if (i) if (long k = (long)Answer(b, 0)) { D* v[40]; int n = Nodes(*(D**)set, v); v[n] = (D*)malloc(20); v[n][0] = 1; v[n][4] = k; Chain((D*)set, v, n + 1); } } }
static void Whom(D region) { Put("%s", Text(region + 0x18)); }
static void Things(D* list, int n, D* things) { D* h = (D*)list; h[0] = h[1] = (D)h; static D nodes[12][4]; static int at; for (int i = 0; i < n; ++i) { D* k = nodes[at++ % 12]; k[2] = (D)t_Pointer; k[3] = things[i]; k[0] = (D)h; k[1] = h[1]; ((D*)h[1])[0] = (D)k; h[1] = (D)k; } }
extern "C" D __fastcall EndObject(D self, D, A1 a) { Look(); Object* o = Find(self); Put("%s.end(%ld) ", o ? o->name : "?", a.v[0]); return self; }
extern "C" void __fastcall EndHeld(D self, D) { EndObject(self, 0, A1()); }
static void Held(D v) { if (!v) { Put("0"); return; } Object* o = Find(v); if (o) Put("%s", o->name); else Action((D*)v); }
extern "C" void __fastcall EndBody(D* a, D) { Look(); Put("end"); Action(a); Put(" "); EndRing((D*)a[1], true); EndRing((D*)a[2], false); a[1] = a[2] = 0; }
extern "C" void __fastcall EndHeldOnce(D* v, D) { Look(); Put("%s let go ", Find((D)v)->name); }
extern "C" D __fastcall MakeHolder(D* p, D, A1 a) { p[0] = a.v[0]; p[1] = 0; if (a.v[0]) { D* c = (D*)operator new(12); c[0] = 1; c[1] = (D)EndHeldOnce; c[2] = a.v[0]; p[1] = (D)c; } return (D)p; }
extern "C" void __fastcall ResetHolder(D* p, D, A1 a) { D* c = (D*)p[1]; if (c && --c[0] == 0) { EndHeldOnce((D*)c[2], 0); operator delete(c); } MakeHolder(p, 0, a); }

static void Special(const Sig& s, D self, D hidden, D* a) { (void)self; (void)hidden; (void)a;  printf("no answer for %s\n", s.name); exit(4); }
static void Fill(Object* o, const char* name, const char* words, D* a) { (void)o; (void)name; (void)words; (void)a; if (!strncmp(name, "Create", 6) || !strcmp(name, "FindChild") || !strncmp(name, "Construct", 9) || !strncmp(name, "GetMenuEntry", 12) || !strcmp(name, "FindFirstChildOfType")) { NoStates((D*)(o->at + 0x24)); FIELD(o->at, 4, D) = (D)t_Observer; FIELD(o->at, 0xb0, D) = 0x20000; FIELD(o->at, 0xb4, D) = 0x20000 + 24; }
    if (!strcmp(name, "GetRegion")) { long n = atol(words[0] ? words : o->name + 10); char b[40]; const char* form = "Region%ld"; sprintf(b, n == (long)Answer("guild", 5) ? "HeroGuildComplexInside" : form, n); FIELD(o->at, 0x18, D) = Word(b); sprintf(b, "Shown%ld", n); FIELD(o->at, 0x1c, D) = Word(b); sprintf(b, "definition%ld", n); FIELD(o->at, 0x20, D) = Word(b); FIELD(o->at, 0x54, char) = n != (long)Answer("offmap", -1); }
    if (!strcmp(name, "GetPControlledCreature")) { FIELD(o->at, 0x60, D) = (D)Make("physics", 0x20, t_CTCPhysicsBase)->at; }
    if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager;
    if (!strcmp(name, "PeekWorld") && Answer("recall", 0)) { FIELD(o->at, 0x154, float) = 3; FIELD(o->at, 0x158, float) = 4; }
    if (o->counted) { static const float ring[] = { 100, 200, 300, 400 }; memcpy(o->at + 0xe0, ring, 16); FIELD(o->at, 0x1f8, float) = 10; FIELD(o->at, 0x1fc, float) = 20; FIELD(o->at, 0x200, float) = 5; static const long way[] = { 1002 }, picture[] = { 55 }; NewMap((D)o->at + 0x188, 1, way, (const float*)picture); } }
static void Whose(const char* name, D self, bool known) { (void)name; (void)self; (void)known; if (strstr("GetWorldMapOffset GetWorldMapNameGraphic GetNameGraphicOffset", name)) { if (!known) { Whom(self); Put("."); } const char* t = Text(self + 0x18); for (; *t; ++t) if (*t >= '0' && *t <= '9') g_shift = 100.0f * (*t - 48); } }
static bool Quiet(const char* name) { return strstr("GetInstance,PeekWorld,PeekWorldMap,GetWorldMap,GetStates,GetChildren,GetMainPlayer", name) != 0; }
static void Side(const char* name, D self, D* a) { (void)name; (void)self; (void)a; if (!strcmp(name, "GetRegionsToDisplay")) Numbers(a[0], "show"); 
    if (!strcmp(name, "CreateMapMarkers")) { D* v = (D*)a[1]; Put("for"); for (D r = v[0]; r < v[1]; r += 0x58) { Put(" "); Whom(r); } Put("; "); } }
extern "C" D g_quests[16]; D g_quests[16];
extern "C" bool g_IsUsingRelativeCoords; bool g_IsUsingRelativeCoords = true;
extern "C" float g_DefaultBackBufferWidth; float g_DefaultBackBufferWidth = 640;
extern "C" float g_BackBufferWidth; float g_BackBufferWidth = 1280;
extern "C" float g_DefaultBackBufferHeight; float g_DefaultBackBufferHeight = 480;
extern "C" float g_BackBufferHeight; float g_BackBufferHeight = 960;
extern "C" float g_DELTA_NOTIONAL_ZERO; float g_DELTA_NOTIONAL_ZERO = 0.0001f;
extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16];
extern "C" D __fastcall Subject(D self, D edx, A2 a);
#pragma comment(linker, "/alternatename:@Subject@16=?ConstructPCMapList@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@_NPA_N@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?GetRegionsToDisplay@CTCInventoryMap@@QAEXAAV?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@@Z=@GetRegionsToDisplay@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@8")
#pragma comment(linker, "/alternatename:?GetRegion@CWorldMap@@QBEABVCRegion@@J@Z=@GetRegion@12")
#pragma comment(linker, "/alternatename:?GetWorldMap@CTCBase@@IAEAAVCWorldMap@@XZ=@GetWorldMap@8")
#pragma comment(linker, "/alternatename:?GetRegionNumberMapIsIn@CWorldMap@@QBEJJ@Z=@GetRegionNumberMapIsIn@12")
#pragma comment(linker, "/alternatename:??0CRegion@@QAE@ABV0@@Z=@CopyRegion@12")
#pragma comment(linker, "/alternatename:?GetRegionCount@CWorldMap@@QBEJXZ=@GetRegionCount@8")
#pragma comment(linker, "/alternatename:?GetRegionTeleporter@CTCInventoryMap@@ABEPAVCThing@@ABVCRegion@@@Z=@GetRegionTeleporter@12")
#pragma comment(linker, "/alternatename:?GetLoadedRegion@CWorldMap@@QBEJXZ=@GetLoadedRegion@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@8")
#pragma comment(linker, "/alternatename:?GetTeleporterRegionName@CTCQuestCard@@QBE?AVCCharString@@XZ=@GetTeleporterRegionName@12")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@Differs@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetRegionNumberFromName@CWorldMap@@QBEJABVCCharString@@@Z=@NumberOf@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:?PeekWorldMap@CTCBase@@IBEABVCWorldMap@@XZ=@PeekWorldMap@8")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NABV0@@Z=@TextsDiffer@12")
#pragma comment(linker, "/alternatename:??1CRegion@@QAE@XZ=@EndRegion@8")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Get@8")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@8")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@CreateComponent@16")
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VCComponent@NUISystem@@@@SIXPAX@Z=@EndHeldOnce@8")
#pragma comment(linker, "/alternatename:?GetUIScale@CManager@NUISystem@@QBE?AVC2DVector@@XZ=@GetUIScale@12")
#pragma comment(linker, "/alternatename:??0CRegion@@QAE@XZ=@NoRegion@8")
#pragma comment(linker, "/alternatename:??4CRegion@@QAEAAV0@ABV0@@Z=@CopyRegion@12")
#pragma comment(linker, "/alternatename:?GetDisplayName@CRegion@@QBEABVCCharString@@XZ=@Shown@8")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@PBGABV0@@Z=@JoinWideText@12")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@AddText@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@CreateMenuEntryComponent@40")
#pragma comment(linker, "/alternatename:?ConstructRegionDescription@CTCInventoryMap@@IAEXPAVCComponent@NUISystem@@AAVCRegion@@_N@Z=@ConstructRegionDescription@20")
#pragma comment(linker, "/alternatename:?GetMiniMapGraphic@CTCInventoryBase@NInventory@@QBEKAAVCRegion@@@Z=@GetMiniMapGraphic@12")
#pragma comment(linker, "/alternatename:?CreateMiniMapMarkers@CTCInventoryMap@@QAEXPAVCComponent@NUISystem@@AAVCRegion@@@Z=@CreateMiniMapMarkers@16")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@XZ=@NoState@8")
#pragma comment(linker, "/alternatename:?GetWorldMapOffset@CRegion@@QBE?BVC2DVector@@XZ=@GetWorldMapOffset@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPointer@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetPControlledCreature@8")
#pragma comment(linker, "/alternatename:?GetRegion@CWorldMap@@QAEAAVCRegion@@J@Z=@GetRegion_2@12")
#pragma comment(linker, "/alternatename:?IsCore@CTCQuestCard@@QBE_NXZ=@IsCore@8")
#pragma comment(linker, "/alternatename:?IsOptional@CTCQuestCard@@QBE_NXZ=@IsOptional@8")
#pragma comment(linker, "/alternatename:?IsVignette@CTCQuestCard@@QBE_NXZ=@IsVignette@8")
#pragma comment(linker, "/alternatename:?GetRegionName@CTCQuestCard@@QBE?AVCCharString@@XZ=@GetRegionName@12")
#pragma comment(linker, "/alternatename:?GetWorldMapNameGraphic@CRegion@@QBEKXZ=@GetWorldMapNameGraphic@8")
#pragma comment(linker, "/alternatename:?GetNameGraphicOffset@CRegion@@QBE?BVC2DVector@@XZ=@GetNameGraphicOffset@12")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=@EndBody@8")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_g_quests")
#pragma comment(linker, "/alternatename:?IsUsingRelativeCoords@CUIScreenUnitConverter@NUISystem@@0_NA=_g_IsUsingRelativeCoords")
#pragma comment(linker, "/alternatename:?DefaultBackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_g_DefaultBackBufferWidth")
#pragma comment(linker, "/alternatename:?BackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_g_BackBufferWidth")
#pragma comment(linker, "/alternatename:?DefaultBackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_g_DefaultBackBufferHeight")
#pragma comment(linker, "/alternatename:?BackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_g_BackBufferHeight")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_DELTA_NOTIONAL_ZERO")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_PMainGameComponent")
#pragma comment(linker, "/alternatename:_abort=_Unused")
#pragma comment(linker, "/alternatename:_puts=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=@DropPointer@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@8")
struct Case { const char* answers; int set; const char* log; const char* ends; };   // the log with other holders of the definitions; and what is ended without them: the place in that log and the name
static const Case g_cases[] = {
    { "GetType=0;one region=1;cards=4;IsCore=1,0;IsOptional=0,1;show.1=1;show.2=2;show.3=3;offmap=3;GetRegionNumberMapIsIn=2", 0, "{this+248=0} this+130.IsInventoryScreen() GetRegionsToDisplay(out) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) "
     "PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(3) GetWorldMap.GetRegionNumberMapIsIn(21) "
     "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) GetInstance.CreateComponent('PC_WORLD_MAP',0) {this+188=PC_WORLD_MAP} "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_WORLD_MAP.SetMaxZoom(1.5 1.5) PC_WORLD_MAP.SetMinZoom(0.2 0.2) "
     "PC_WORLD_MAP.SetZoomCenter(3020 4495) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_MAP_LIST',0) PC_MAP_LIST.FindChild('PC_LIST_POSITION_DUMMY') "
     "PC_MAP_LIST.FindChild('PC_UI_MAP_FRAME') PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_MAP_FRAME) {this+214=PC_MAP_LIST} PC_MAP_LIST.FindChild('PC_UI_MAP_FRAME') "
     "PC_MAP_LIST.FindChild('PC_TITLE_WORLD_MAP') PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_WORLD_MAP) PC_MAP_LIST.FindChild('PC_TITLE_TELEPORT_REGIONS') "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT_REGIONS) GetInstance.CreateComponent('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT',0) "
     "PC_MAP_LIST.AddNonScrollingChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT*1) GetInstance.CreateComponent('PC_DESCRIPTION_VIEWPORT',0) "
     "PC_MAP_LIST.AddNonScrollingChild(PC_DESCRIPTION_VIEWPORT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) PC_MAP_LIST.InitialiseOffsets(2) GetRegionsToDisplay(out) this+130.IsInventoryScreen() "
     "PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(2) "
     "PeekWorld.PeekWorldMap.GetRegion(3) players.GetMainPlayer.GetPControlledCreature() GetInstance.CreateComponent('UI_HERO_MARKER_MAIN',0) "
     "GetWorldMap.GetRegionNumberMapIsIn(21) GetWorldMap.GetRegion(2) GetRegion(2).GetWorldMapOffset() physics.GetFacingAngleXY() UI_HERO_MARKER_MAIN.SetAngle(-0.5) "
     "PC_WORLD_MAP.AddChild(UI_HERO_MARKER_MAIN*1) card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() "
     "card2.GetTeleporterRegionName() card3.GetTeleporterRegionName() card3.GetTeleporterRegionName() card4.GetTeleporterRegionName() card4.GetTeleporterRegionName() "
     "card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card3.GetTeleporterRegionName() "
     "card3.GetTeleporterRegionName() card4.GetTeleporterRegionName() card4.GetTeleporterRegionName() card1.GetRegionName() number of 'card1.GetRegionName'=1 "
     "card2.GetRegionName() number of 'card2.GetRegionName'=1 card3.GetRegionName() number of 'card3.GetRegionName'=1 card4.GetRegionName() number of 'card4.GetRegionName'=1 "
     "card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.IsCore() GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_HERO_MARKER_MAIN let go "
     "card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.GetRegionName() number of 'card1.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) "
     "GetRegion(1).GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN*1) card2.GetRegionName() number of 'card2.GetRegionName'=1 card2.IsCore() card2.IsOptional() "
     "GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_CORE_MARKER_MAIN let go card2.GetRegionName() number of 'card2.GetRegionName'=1 card2.GetRegionName() number of "
     "'card2.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) GetRegion(1).GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN#2*1) card3.GetRegionName() number "
     "of 'card3.GetRegionName'=1 card3.IsCore() card3.IsOptional() GetInstance.CreateComponent('UI_OPTIONAL_MARKER_MAIN',0) UI_CORE_MARKER_MAIN#2 let go card3.GetRegionName() "
     "number of 'card3.GetRegionName'=1 card3.GetRegionName() number of 'card3.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) GetRegion(1).GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_OPTIONAL_MARKER_MAIN*1) card4.GetRegionName() number of 'card4.GetRegionName'=1 card4.IsCore() card4.IsOptional() "
     "GetInstance.CreateComponent('UI_OPTIONAL_MARKER_MAIN',0) UI_OPTIONAL_MARKER_MAIN let go card4.GetRegionName() number of 'card4.GetRegionName'=1 card4.GetRegionName() "
     "number of 'card4.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) GetRegion(1).GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_OPTIONAL_MARKER_MAIN#2*1) "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region1.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER.SetGraphicIndex(7) Region1.GetNameGraphicOffset() "
     "Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER*1) GetRegionTeleporter(Region1) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_OPTIONAL_MARKER_MAIN#2 let go Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN*1) UI_REGION_NAME_MARKER let go "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region2.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#2.SetGraphicIndex(7) Region2.GetNameGraphicOffset() "
     "Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#2*1) GetRegionTeleporter(Region2) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_TELEPORT_MARKER_MAIN let go Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#2*1) UI_REGION_NAME_MARKER#2 let go "
     "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) UI_TELEPORT_MARKER_MAIN#2 let go this+130.IsInventoryScreen() "
     "texts.GetTextBySymbol('Shown1') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown1.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown1*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT.SetValue('Shown1',1,1) Shown1.AddChild(PC_SUBTITLE_INDEPENDANT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT) number of 'Region1'=1 "
     "GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT,Region1,1) Shown1.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown1.AddChild(PC_SUB_LIST*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_REGION_MAP*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.GetType() GetMiniMapGraphic(Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "TEXT_GUI_MENU_ZOOMED_REGION.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE*1) PC_SUB_LIST.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE,Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE let go PC_MAP_MENU_MINI_MAP_TEMPLATE let go TEXT_GUI_MENU_ZOOMED_REGION "
     "let go PC_TITLE_REGION_MAP let go PC_SUB_LIST let go {this+21c=1} GetInstance.GetUIScale() Region1.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() "
     "PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT let go PC_SUBTITLE_INDEPENDANT let go Shown1 let go texts.GetTextBySymbol('Shown2') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown2.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown2*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#2.SetValue('Shown2',1,1) Shown2.AddChild(PC_SUBTITLE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#2) number of "
     "'Region2'=2 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() PC_MAP_LIST.SetDefaultChild(1) "
     "GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2,Region2,1) "
     "Shown2.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown2.AddChild(PC_SUB_LIST#2*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_REGION_MAP#2*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP#2) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.GetType() GetMiniMapGraphic(Region2) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "TEXT_GUI_MENU_ZOOMED_REGION#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2*1) PC_SUB_LIST#2.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION#2*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#2,Region2) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2 let go PC_MAP_MENU_MINI_MAP_TEMPLATE#2 let go "
     "TEXT_GUI_MENU_ZOOMED_REGION#2 let go PC_TITLE_REGION_MAP#2 let go PC_SUB_LIST#2 let go {this+21c=2} GetInstance.GetUIScale() Region2.GetWorldMapOffset() "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2 let go PC_SUBTITLE_INDEPENDANT#2 let go Shown2 let go "
     "PC_MAP_LIST.AddNonScrollingChild(PC_WORLD_MAP*1) PC_DESCRIPTION_VIEWPORT let go PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT let go PC_WORLD_MAP let go = PC_MAP_LIST has 55; "
     "states of PC_WORLD_MAP 8:1920 3274/ +0=103 +4=3 +1c=0.5f; 9:920 2174/ +0=103 +4=3 +1c=0.5f; states of UI_HERO_MARKER_MAIN 0:210 211/; states of UI_CORE_MARKER_MAIN 0:125 "
     "111/; states of UI_CORE_MARKER_MAIN#2 0:110 96/; states of UI_OPTIONAL_MARKER_MAIN 0:110 126/; states of UI_OPTIONAL_MARKER_MAIN#2 0:110 111/; states of "
     "UI_REGION_NAME_MARKER 0:0 0/; states of UI_TELEPORT_MARKER_MAIN 0:110 111/; states of UI_REGION_NAME_MARKER#2 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#2 0:210 211/; the "
     "map has 2: 0=Region1 1=Region2 ", "10961 def7|" }, // the hero stands in the second of two regions; one is not on the map; four quests lead to the first
    { "show.1=3;show.2=4;GetRegionNumberMapIsIn=3;offmap=3;cards=1;active=1;IsCore=0;vignette=0;paths=1", 0, "{this+248=0} this+130.IsInventoryScreen() GetRegionsToDisplay(out) PeekWorld.PeekWorldMap.GetRegion(3) GetWorldMap.GetRegionNumberMapIsIn(21) "
     "PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(4) Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) "
     "Get.GetPDefFromGlobalIndex(7) GetInstance.CreateComponent('PC_WORLD_MAP',0) {this+188=PC_WORLD_MAP} GetInstance.GetUIScale() GetInstance.GetUIScale() "
     "GetInstance.GetUIScale() PC_WORLD_MAP.SetMaxZoom(1.5 1.5) PC_WORLD_MAP.SetMinZoom(0.2 0.2) PC_WORLD_MAP.SetZoomCenter(3020 4495) this+130.IsInventoryScreen() "
     "GetInstance.CreateComponent('PC_MAP_LIST',0) PC_MAP_LIST.FindChild('PC_LIST_POSITION_DUMMY') PC_MAP_LIST.FindChild('PC_UI_MAP_FRAME') "
     "PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_MAP_FRAME) {this+214=PC_MAP_LIST} PC_MAP_LIST.FindChild('PC_UI_MAP_FRAME') PC_MAP_LIST.FindChild('PC_TITLE_WORLD_MAP') "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_WORLD_MAP) PC_MAP_LIST.FindChild('PC_TITLE_TELEPORT_REGIONS') PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT_REGIONS) "
     "GetInstance.CreateComponent('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT',0) PC_MAP_LIST.AddNonScrollingChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT*1) "
     "GetInstance.CreateComponent('PC_DESCRIPTION_VIEWPORT',0) PC_MAP_LIST.AddNonScrollingChild(PC_DESCRIPTION_VIEWPORT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT) PC_UI_MAP_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) PC_MAP_LIST.InitialiseOffsets(2) "
     "GetRegionsToDisplay(out) this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(4) "
     "players.GetMainPlayer.GetPControlledCreature() GetInstance.CreateComponent('UI_HERO_MARKER_MAIN',0) GetWorldMap.GetRegionNumberMapIsIn(21) GetWorldMap.GetRegion(3) "
     "GetRegion(3).GetWorldMapOffset() physics.GetFacingAngleXY() UI_HERO_MARKER_MAIN.SetAngle(-0.5) PC_WORLD_MAP.AddChild(UI_HERO_MARKER_MAIN*1) "
     "card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.GetRegionName() number of "
     "'card1.GetRegionName'=1 card1.IsCore() GetInstance.CreateComponent('UI_VIGNETTE_MARKER_MAIN',0) UI_HERO_MARKER_MAIN let go card1.GetRegionName() number of "
     "'card1.GetRegionName'=1 card1.GetRegionName() number of 'card1.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) GetRegion(1).GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_VIGNETTE_MARKER_MAIN*1) GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region4.GetWorldMapNameGraphic() "
     "UI_REGION_NAME_MARKER.SetGraphicIndex(7) Region4.GetNameGraphicOffset() Region4.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER*1) "
     "GetRegionTeleporter(Region4) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_VIGNETTE_MARKER_MAIN let go Region4.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN*1) UI_REGION_NAME_MARKER let go Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) "
     "number of 'Region1'=1 number of 'Region2'=2 GetInstance.CreateComponent('UI_REGION_PATH_MARKER',0) UI_REGION_PATH_MARKER.SetGraphicIndex(55) Region1.GetWorldMapOffset() "
     "Region2.GetWorldMapOffset() Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_PATH_MARKER*1) UI_REGION_PATH_MARKER let go UI_TELEPORT_MARKER_MAIN let go "
     "this+130.IsInventoryScreen() texts.GetTextBySymbol('Shown3') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown3',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown3.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown3*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT.SetValue('Shown3',1,1) Shown3.AddChild(PC_SUBTITLE_INDEPENDANT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT) number of 'Region3'=3 "
     "GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() PC_MAP_LIST.SetDefaultChild(0) "
     "GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT,Region3,1) Shown3.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown3.AddChild(PC_SUB_LIST*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_REGION_MAP*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.GetType() PC_MAP_MENU_MINI_MAP_TEMPLATE.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE*1) "
     "PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) TEXT_GUI_MENU_ZOOMED_REGION.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE*1) "
     "PC_SUB_LIST.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE,Region3) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE let go "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE let go TEXT_GUI_MENU_ZOOMED_REGION let go PC_TITLE_REGION_MAP let go PC_SUB_LIST let go {this+21c=1} GetInstance.GetUIScale() "
     "Region3.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT let go PC_SUBTITLE_INDEPENDANT let "
     "go Shown3 let go texts.GetTextBySymbol('Shown4') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown4',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown4.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown4*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#2.SetValue('Shown4',1,1) Shown4.AddChild(PC_SUBTITLE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#2) number of "
     "'Region4'=4 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2,Region4,1) "
     "Shown4.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown4.AddChild(PC_SUB_LIST#2*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_REGION_MAP#2*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP#2) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.GetType() PC_MAP_MENU_MINI_MAP_TEMPLATE#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2*1) "
     "PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) TEXT_GUI_MENU_ZOOMED_REGION#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2*1) "
     "PC_SUB_LIST#2.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION#2*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#2,Region4) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2 let "
     "go PC_MAP_MENU_MINI_MAP_TEMPLATE#2 let go TEXT_GUI_MENU_ZOOMED_REGION#2 let go PC_TITLE_REGION_MAP#2 let go PC_SUB_LIST#2 let go {this+21c=2} GetInstance.GetUIScale() "
     "Region4.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2 let go PC_SUBTITLE_INDEPENDANT#2 "
     "let go Shown4 let go PC_MAP_LIST.AddNonScrollingChild(PC_WORLD_MAP*1) PC_DESCRIPTION_VIEWPORT let go PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT let go PC_WORLD_MAP let go = "
     "PC_MAP_LIST has 55; states of PC_WORLD_MAP 8:-80 1074/ +0=103 +4=3 +1c=0.5f; 9:-1080 -26/ +0=103 +4=3 +1c=0.5f; states of UI_HERO_MARKER_MAIN 0:310 311/; states of "
     "UI_VIGNETTE_MARKER_MAIN 0:110 111/; states of UI_REGION_NAME_MARKER 0:0 0/; states of UI_TELEPORT_MARKER_MAIN 0:410 411/; states of UI_REGION_PATH_MARKER 0:160 161/; the "
     "map has 2: 0=Region3 1=Region4 ", "8694 def7|" }, // the region of the hero counts though it is not on the map
    { "GetType=0;IsInventoryScreen=0;GetRegionCount=5;GetRegionTeleporter=1,0,1,1,1;GetLoadedRegion=3;show.1=1;guild=4;GetRegionNumberMapIsIn=6;recall=1", 0, "{this+248=0} this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(1) GetRegionTeleporter(Region1) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegionCount() "
     "PeekWorld.PeekWorldMap.GetRegion(2) GetRegionTeleporter(Region2) PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(3) GetRegionTeleporter(Region3) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(4) GetRegionTeleporter(HeroGuildComplexInside) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegionCount() "
     "card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() number of 'card1.GetTeleporterRegionN'=1 "
     "PeekWorld.PeekWorldMap.GetRegion(1) GetRegionTeleporter(Region1) card1.GetTeleporterRegionName() number of 'card1.GetTeleporterRegionN'=1 "
     "PeekWorld.PeekWorldMap.GetRegion(1) card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() "
     "number of 'card2.GetTeleporterRegionN'=2 PeekWorld.PeekWorldMap.GetRegion(2) GetRegionTeleporter(Region2) card2.GetTeleporterRegionName() number of "
     "'card2.GetTeleporterRegionN'=2 PeekWorld.PeekWorldMap.GetRegion(2) card2.GetTeleporterRegionName() PeekWorldMap.GetLoadedRegion() PeekWorldMap.GetRegion(3) "
     "this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) PeekWorld.PeekWorldMap.GetRegion(6) "
     "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) GetInstance.CreateComponent('PC_WORLD_MAP',0) {this+188=PC_WORLD_MAP} "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_WORLD_MAP.SetMaxZoom(1.5 1.5) PC_WORLD_MAP.SetMinZoom(0.2 0.2) "
     "PC_WORLD_MAP.SetZoomCenter(3020 4495) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_TELEPORT_LIST',0) PC_TELEPORT_LIST.FindChild('PC_LIST_POSITION_DUMMY') "
     "PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_MAP_FRAME) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_UP') "
     "GetInstance.AddObserver(SCROLL_DESCRIPTION_UP+4) SCROLL_DESCRIPTION_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_DOWN') "
     "GetInstance.AddObserver(SCROLL_DESCRIPTION_DOWN+4) SCROLL_DESCRIPTION_DOWN+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_BACK_CLICKABLE') "
     "GetInstance.AddObserver(PC_BACK_CLICKABLE+4) PC_BACK_CLICKABLE+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_CLOSE_CLICKABLE') "
     "GetInstance.AddObserver(PC_CLOSE_CLICKABLE+4) PC_CLOSE_CLICKABLE+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_LIST_UP') "
     "GetInstance.AddObserver(SCROLL_LIST_UP+4) SCROLL_LIST_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_LIST_DOWN') GetInstance.AddObserver(SCROLL_LIST_DOWN+4) "
     "SCROLL_LIST_DOWN+4.ObserveEvent(25) {this+214=PC_TELEPORT_LIST} PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') PC_TELEPORT_LIST.FindChild('PC_TITLE_WORLD_MAP') "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_WORLD_MAP) PC_TELEPORT_LIST.FindChild('PC_TITLE_TELEPORT_REGIONS') PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT_REGIONS) "
     "GetInstance.CreateComponent('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT',0) PC_TELEPORT_LIST.AddNonScrollingChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT*1) "
     "GetInstance.CreateComponent('PC_DESCRIPTION_VIEWPORT',0) PC_TELEPORT_LIST.AddNonScrollingChild(PC_DESCRIPTION_VIEWPORT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT) PC_UI_MAP_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) PC_TELEPORT_LIST.InitialiseOffsets(4) "
     "GetRegionsToDisplay(out) this+130.IsInventoryScreen() number of 'Region1'=1 number of 'HeroGuildComplexInside'=4 number of 'Region2'=2 number of 'Region6'=6 "
     "PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(2) "
     "PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(6) PeekWorld.PeekWorldMap.GetRegion(6) "
     "players.GetMainPlayer.GetPControlledCreature() GetInstance.CreateComponent('UI_HERO_MARKER_MAIN',0) GetWorldMap.GetRegionNumberMapIsIn(21) GetWorldMap.GetRegion(6) "
     "GetRegion(6).GetWorldMapOffset() physics.GetFacingAngleXY() UI_HERO_MARKER_MAIN.SetAngle(-0.5) PC_WORLD_MAP.AddChild(UI_HERO_MARKER_MAIN*1) "
     "card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card1.GetTeleporterRegionName() "
     "card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() "
     "card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() "
     "card2.GetTeleporterRegionName() card1.GetRegionName() number of 'card1.GetRegionName'=1 card2.GetRegionName() number of 'card2.GetRegionName'=2 card1.GetRegionName() "
     "number of 'card1.GetRegionName'=1 card1.IsCore() GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_HERO_MARKER_MAIN let go card1.GetRegionName() number of "
     "'card1.GetRegionName'=1 card1.GetRegionName() number of 'card1.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) GetRegion(1).GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN*1) card2.GetRegionName() number of 'card2.GetRegionName'=2 card2.IsCore() GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) "
     "UI_CORE_MARKER_MAIN let go card2.GetRegionName() number of 'card2.GetRegionName'=2 card2.GetRegionName() number of 'card2.GetRegionName'=2 "
     "PeekWorld.PeekWorldMap.GetRegion(2) GetRegion(2).GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN#2*1) "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region1.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER.SetGraphicIndex(7) Region1.GetNameGraphicOffset() "
     "Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER*1) GetRegionTeleporter(Region1) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_CORE_MARKER_MAIN#2 let go Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN*1) UI_REGION_NAME_MARKER let go "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region2.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#2.SetGraphicIndex(7) Region2.GetNameGraphicOffset() "
     "Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#2*1) GetRegionTeleporter(Region2) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_TELEPORT_MARKER_MAIN let go Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#2*1) UI_REGION_NAME_MARKER#2 let go "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) HeroGuildComplexInside.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#3.SetGraphicIndex(7) "
     "HeroGuildComplexInside.GetNameGraphicOffset() HeroGuildComplexInside.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#3*1) "
     "GetRegionTeleporter(HeroGuildComplexInside) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#2 let go "
     "HeroGuildComplexInside.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#3*1) UI_REGION_NAME_MARKER#3 let go "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region6.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#4.SetGraphicIndex(7) Region6.GetNameGraphicOffset() "
     "Region6.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#4*1) GetRegionTeleporter(Region6) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_TELEPORT_MARKER_MAIN#3 let go Region6.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#4*1) UI_REGION_NAME_MARKER#4 let go "
     "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) UI_TELEPORT_MARKER_MAIN#4 let go this+130.IsInventoryScreen() "
     "PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) number of 'Region1'=1 PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) "
     "PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) number of 'HeroGuildComplexInside'=4 PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) "
     "PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) number of 'Region2'=2 PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) "
     "number of 'Region6'=6 texts.GetTextBySymbol('Shown6') this+130.IsInventoryScreen() number of 'Region6'=6 PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) "
     "PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) texts.GetTextBySymbol('TEXT_GUI_MENU_RECALL') GetInstance.CreateMenuEntryComponent('Shown6 "
     "TEXT_GUI_MENU_RECALL',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown6 TEXT_GUI_MENU_RECALL.AddActionOnBack([80: valid "
     "1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown6 TEXT_GUI_MENU_RECALL*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT.SetValue('Shown6 TEXT_GUI_MENU_RECALL',1,1) Shown6 TEXT_GUI_MENU_RECALL.AddChild(PC_SUBTITLE_INDEPENDANT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT) number of 'Region6'=6 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() "
     "PC_TELEPORT_LIST.SetDefaultChild(0) GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT,Region6,1) Shown6 "
     "TEXT_GUI_MENU_RECALL.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_TELEPORT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT) Shown6 "
     "TEXT_GUI_MENU_RECALL.AddChild(PC_SUB_LIST*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChild(TEXT_GUI_MENU_TELEPORT*1) TEXT_GUI_MENU_TELEPORT.AddAction([61: valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.GetType() GetMiniMapGraphic(Region6) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "TEXT_GUI_MENU_TELEPORT.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE,Region6) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE let go "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE let go end[61: valid 1] TEXT_GUI_MENU_TELEPORT let go PC_TITLE_TELEPORT let go PC_SUB_LIST let go {this+21c=1} GetInstance.GetUIScale() "
     "Region6.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT let go PC_SUBTITLE_INDEPENDANT let "
     "go Shown6 TEXT_GUI_MENU_RECALL let go texts.GetTextBySymbol('Shown4') this+130.IsInventoryScreen() number of 'HeroGuildComplexInside'=4 "
     "PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) "
     "GetInstance.CreateMenuEntryComponent('Shown4',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown4.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown4*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#2.SetValue('Shown4',1,1) Shown4.AddChild(PC_SUBTITLE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#2) number of "
     "'HeroGuildComplexInside'=4 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() "
     "GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2,HeroGuildComplexInside,1) "
     "Shown4.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_TELEPORT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#2) "
     "Shown4.AddChild(PC_SUB_LIST#2*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#2.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#2*1) GetRegionTeleporter(HeroGuildComplexInside) PeekWorldMap.GetRegionNumberMapIsIn(0) "
     "TEXT_GUI_MENU_TELEPORT#2.AddAction([5: | 6 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.GetType() GetMiniMapGraphic(HeroGuildComplexInside) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "TEXT_GUI_MENU_TELEPORT#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#2,HeroGuildComplexInside) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2 let go PC_MAP_MENU_MINI_MAP_TEMPLATE#2 let go end[5: | 6 valid 1] TEXT_GUI_MENU_TELEPORT#2 let go PC_TITLE_TELEPORT#2 let go "
     "PC_SUB_LIST#2 let go {this+21c=2} GetInstance.GetUIScale() HeroGuildComplexInside.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() "
     "PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2 let go PC_SUBTITLE_INDEPENDANT#2 let go Shown4 let go texts.GetTextBySymbol('Shown2') "
     "this+130.IsInventoryScreen() number of 'Region2'=2 PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) "
     "GetInstance.CreateMenuEntryComponent('Shown2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown2.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown2*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#3.SetValue('Shown2',1,1) Shown2.AddChild(PC_SUBTITLE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#3) number of "
     "'Region2'=2 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3,Region2,1) "
     "Shown2.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE_TELEPORT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#3) "
     "Shown2.AddChild(PC_SUB_LIST#3*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#3.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#3*1) GetRegionTeleporter(Region2) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#3.AddAction([5: | "
     "6 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3.GetType() GetMiniMapGraphic(Region2) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3.SetGraphicIndex(7) PC_MAP_MENU_MINI_MAP_TEMPLATE#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3*1) "
     "PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) TEXT_GUI_MENU_TELEPORT#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#3,Region2) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3 let go PC_MAP_MENU_MINI_MAP_TEMPLATE#3 let go end[5: | 6 valid 1] "
     "TEXT_GUI_MENU_TELEPORT#3 let go PC_TITLE_TELEPORT#3 let go PC_SUB_LIST#3 let go {this+21c=3} GetInstance.GetUIScale() Region2.GetWorldMapOffset() "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3 let go PC_SUBTITLE_INDEPENDANT#3 let go Shown2 let go "
     "texts.GetTextBySymbol('Shown1') this+130.IsInventoryScreen() number of 'Region1'=1 PeekWorld.PeekWorldMap.GetMapNumberAt(3 4 0) "
     "PeekWorld.PeekWorldMap.GetRegionNumberMapIsIn(7) GetInstance.CreateMenuEntryComponent('Shown1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "this+130.IsInventoryScreen() Shown1.AddActionOnBack([80: valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown1*1) "
     "GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) PC_SUBTITLE_INDEPENDANT#4.SetValue('Shown1',1,1) Shown1.AddChild(PC_SUBTITLE_INDEPENDANT#4*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#4) number of 'Region1'=1 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() "
     "GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4,Region1,1) "
     "Shown1.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#4.AddNonScrollingChild(PC_TITLE_TELEPORT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#4) "
     "Shown1.AddChild(PC_SUB_LIST#4*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#4.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#4*1) GetRegionTeleporter(Region1) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#4.AddAction([5: | "
     "6 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4.GetType() GetMiniMapGraphic(Region1) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4.SetGraphicIndex(7) PC_MAP_MENU_MINI_MAP_TEMPLATE#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4*1) "
     "PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) TEXT_GUI_MENU_TELEPORT#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#4,Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4 let go PC_MAP_MENU_MINI_MAP_TEMPLATE#4 let go end[5: | 6 valid 1] "
     "TEXT_GUI_MENU_TELEPORT#4 let go PC_TITLE_TELEPORT#4 let go PC_SUB_LIST#4 let go {this+21c=4} GetInstance.GetUIScale() Region1.GetWorldMapOffset() "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4 let go PC_SUBTITLE_INDEPENDANT#4 let go Shown1 let go "
     "PC_TELEPORT_LIST.AddNonScrollingChild(PC_WORLD_MAP*1) PC_DESCRIPTION_VIEWPORT let go PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT let go PC_WORLD_MAP let go = PC_TELEPORT_LIST "
     "has 55; states of PC_WORLD_MAP 8:-3080 -2226/ +0=103 +4=3 +1c=0.5f; 9:2920 4374/ +0=103 +4=3 +1c=0.5f; 10:920 2174/ +0=103 +4=3 +1c=0.5f; 11:1920 3274/ +0=103 +4=3 "
     "+1c=0.5f; states of UI_HERO_MARKER_MAIN 0:610 611/; states of UI_CORE_MARKER_MAIN 0:110 111/; states of UI_CORE_MARKER_MAIN#2 0:210 211/; states of UI_REGION_NAME_MARKER "
     "0:0 0/; states of UI_TELEPORT_MARKER_MAIN 0:110 111/; states of UI_REGION_NAME_MARKER#2 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#2 0:210 211/; states of "
     "UI_REGION_NAME_MARKER#3 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#3 0:10 11/; states of UI_REGION_NAME_MARKER#4 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#4 0:610 611/; "
     "the map has 4: 0=Region6 1=HeroGuildComplexInside 2=Region2 3=Region1 ", "20235 def7|" }, // teleporting: regions with a teleporter, the goals of the quests, the guild and the seal
    { "IsInventoryScreen=0;GetRegionCount=4;GetLoadedRegion=9;active=0;guild=2;GetRegionNumberMapIsIn=6", 0, "{this+248=0} this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(1) GetRegionTeleporter(Region1) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegionCount() "
     "PeekWorld.PeekWorldMap.GetRegion(2) GetRegionTeleporter(HeroGuildComplexInside) PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(2) "
     "PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(3) GetRegionTeleporter(Region3) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegionCount() "
     "this+130.IsInventoryScreen() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) GetInstance.CreateComponent('PC_WORLD_MAP',0) "
     "{this+188=PC_WORLD_MAP} GetInstance.GetUIScale() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_WORLD_MAP.SetMaxZoom(1.5 1.5) PC_WORLD_MAP.SetMinZoom(0.2 0.2) "
     "PC_WORLD_MAP.SetZoomCenter(3020 4495) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_TELEPORT_LIST',0) PC_TELEPORT_LIST.FindChild('PC_LIST_POSITION_DUMMY') "
     "PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_MAP_FRAME) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_UP') "
     "GetInstance.AddObserver(SCROLL_DESCRIPTION_UP+4) SCROLL_DESCRIPTION_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_DOWN') "
     "GetInstance.AddObserver(SCROLL_DESCRIPTION_DOWN+4) SCROLL_DESCRIPTION_DOWN+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_BACK_CLICKABLE') "
     "GetInstance.AddObserver(PC_BACK_CLICKABLE+4) PC_BACK_CLICKABLE+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_CLOSE_CLICKABLE') "
     "GetInstance.AddObserver(PC_CLOSE_CLICKABLE+4) PC_CLOSE_CLICKABLE+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_LIST_UP') "
     "GetInstance.AddObserver(SCROLL_LIST_UP+4) SCROLL_LIST_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_LIST_DOWN') GetInstance.AddObserver(SCROLL_LIST_DOWN+4) "
     "SCROLL_LIST_DOWN+4.ObserveEvent(25) {this+214=PC_TELEPORT_LIST} PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') PC_TELEPORT_LIST.FindChild('PC_TITLE_WORLD_MAP') "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_WORLD_MAP) PC_TELEPORT_LIST.FindChild('PC_TITLE_TELEPORT_REGIONS') PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT_REGIONS) "
     "GetInstance.CreateComponent('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT',0) PC_TELEPORT_LIST.AddNonScrollingChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT*1) "
     "GetInstance.CreateComponent('PC_DESCRIPTION_VIEWPORT',0) PC_TELEPORT_LIST.AddNonScrollingChild(PC_DESCRIPTION_VIEWPORT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT) PC_UI_MAP_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) PC_TELEPORT_LIST.InitialiseOffsets(3) "
     "GetRegionsToDisplay(out) this+130.IsInventoryScreen() number of 'Region1'=1 number of 'HeroGuildComplexInside'=2 number of 'Region3'=3 "
     "PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(2) "
     "PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(3) players.GetMainPlayer.GetPControlledCreature() "
     "GetInstance.CreateComponent('UI_HERO_MARKER_MAIN',0) GetWorldMap.GetRegionNumberMapIsIn(21) GetWorldMap.GetRegion(6) GetRegion(6).GetWorldMapOffset() "
     "physics.GetFacingAngleXY() UI_HERO_MARKER_MAIN.SetAngle(-0.5) PC_WORLD_MAP.AddChild(UI_HERO_MARKER_MAIN*1) GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "Region1.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER.SetGraphicIndex(7) Region1.GetNameGraphicOffset() Region1.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER*1) GetRegionTeleporter(Region1) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_HERO_MARKER_MAIN let go "
     "Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN*1) UI_REGION_NAME_MARKER let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "HeroGuildComplexInside.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#2.SetGraphicIndex(7) HeroGuildComplexInside.GetNameGraphicOffset() "
     "HeroGuildComplexInside.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#2*1) GetRegionTeleporter(HeroGuildComplexInside) "
     "GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN let go HeroGuildComplexInside.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#2*1) UI_REGION_NAME_MARKER#2 let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region3.GetWorldMapNameGraphic() "
     "UI_REGION_NAME_MARKER#3.SetGraphicIndex(7) Region3.GetNameGraphicOffset() Region3.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#3*1) "
     "GetRegionTeleporter(Region3) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#2 let go Region3.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#3*1) UI_REGION_NAME_MARKER#3 let go Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) "
     "UI_TELEPORT_MARKER_MAIN#3 let go this+130.IsInventoryScreen() number of 'Region1'=1 number of 'HeroGuildComplexInside'=2 number of 'Region3'=3 "
     "texts.GetTextBySymbol('Shown2') this+130.IsInventoryScreen() number of 'HeroGuildComplexInside'=2 "
     "GetInstance.CreateMenuEntryComponent('Shown2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown2.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown2*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT.SetValue('Shown2',1,1) Shown2.AddChild(PC_SUBTITLE_INDEPENDANT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT) number of "
     "'HeroGuildComplexInside'=2 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() PC_TELEPORT_LIST.SetDefaultChild(0) "
     "GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT,HeroGuildComplexInside,1) "
     "Shown2.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_TELEPORT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT) "
     "Shown2.AddChild(PC_SUB_LIST*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChild(TEXT_GUI_MENU_TELEPORT*1) GetRegionTeleporter(HeroGuildComplexInside) PeekWorldMap.GetRegionNumberMapIsIn(0) "
     "TEXT_GUI_MENU_TELEPORT.AddAction([5: | 6 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.GetType() PC_MAP_MENU_MINI_MAP_TEMPLATE.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE*1) "
     "PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) TEXT_GUI_MENU_TELEPORT.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE,HeroGuildComplexInside) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE let go PC_MAP_MENU_MINI_MAP_TEMPLATE let go end[5: | 6 "
     "valid 1] TEXT_GUI_MENU_TELEPORT let go PC_TITLE_TELEPORT let go PC_SUB_LIST let go {this+21c=1} GetInstance.GetUIScale() HeroGuildComplexInside.GetWorldMapOffset() "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT let go PC_SUBTITLE_INDEPENDANT let go Shown2 let go "
     "texts.GetTextBySymbol('Shown1') this+130.IsInventoryScreen() number of 'Region1'=1 "
     "GetInstance.CreateMenuEntryComponent('Shown1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown1.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown1*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#2.SetValue('Shown1',1,1) Shown1.AddChild(PC_SUBTITLE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#2) number of "
     "'Region1'=1 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2,Region1,1) "
     "Shown1.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_TELEPORT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#2) "
     "Shown1.AddChild(PC_SUB_LIST#2*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#2.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#2*1) GetRegionTeleporter(Region1) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#2.AddAction([5: | "
     "6 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "TEXT_GUI_MENU_TELEPORT#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#2,Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#2 let go end[5: | 6 valid 1] TEXT_GUI_MENU_TELEPORT#2 let go PC_TITLE_TELEPORT#2 let go PC_SUB_LIST#2 let go {this+21c=2} "
     "GetInstance.GetUIScale() Region1.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2 let go "
     "PC_SUBTITLE_INDEPENDANT#2 let go Shown1 let go texts.GetTextBySymbol('Shown3') this+130.IsInventoryScreen() number of 'Region3'=3 "
     "GetInstance.CreateMenuEntryComponent('Shown3',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown3.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown3*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#3.SetValue('Shown3',1,1) Shown3.AddChild(PC_SUBTITLE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#3) number of "
     "'Region3'=3 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3,Region3,1) "
     "Shown3.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE_TELEPORT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#3) "
     "Shown3.AddChild(PC_SUB_LIST#3*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#3.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#3*1) GetRegionTeleporter(Region3) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#3.AddAction([5: | "
     "6 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "TEXT_GUI_MENU_TELEPORT#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#3,Region3) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#3 let go end[5: | 6 valid 1] TEXT_GUI_MENU_TELEPORT#3 let go PC_TITLE_TELEPORT#3 let go PC_SUB_LIST#3 let go {this+21c=3} "
     "GetInstance.GetUIScale() Region3.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3 let go "
     "PC_SUBTITLE_INDEPENDANT#3 let go Shown3 let go PC_TELEPORT_LIST.AddNonScrollingChild(PC_WORLD_MAP*1) PC_DESCRIPTION_VIEWPORT let go PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT "
     "let go PC_WORLD_MAP let go = PC_TELEPORT_LIST has 55; states of PC_WORLD_MAP 8:2920 4374/ +0=103 +4=3 +1c=0.5f; 9:1920 3274/ +0=103 +4=3 +1c=0.5f; 10:-80 1074/ +0=103 "
     "+4=3 +1c=0.5f; states of UI_HERO_MARKER_MAIN 0:610 611/; states of UI_REGION_NAME_MARKER 0:0 0/; states of UI_TELEPORT_MARKER_MAIN 0:110 111/; states of "
     "UI_REGION_NAME_MARKER#2 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#2 0:10 11/; states of UI_REGION_NAME_MARKER#3 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#3 0:310 311/; "
     "the map has 3: 0=HeroGuildComplexInside 1=Region1 2=Region3 ", "13451 def7|" }, // teleporting without quests or a seal
    { "IsInventoryScreen=0;GetRegionCount=3;active=0;GetRegionTeleporter=0", 0, "{this+248=0} this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(1) GetRegionTeleporter(Region1) "
     "PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(2) GetRegionTeleporter(Region2) PeekWorld.PeekWorldMap.GetRegionCount() "
     "this+130.IsInventoryScreen() = 0 has 55; the map has 0: ", "" }, // no region at all
    { "IsInventoryScreen=1;show.1=1", 1, "{this+248=0} this+130.IsInventoryScreen() GetRegionsToDisplay(out) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) = 0 has 1; the map has 0: ", "" }, // only asked whether there are any
    { "IsInventoryScreen=0;GetRegionCount=1;active=0", 1, "{this+248=0} this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegionCount() this+130.IsInventoryScreen() = 0 has 0; the map has 0: ", "" }, // only asked: there are none
    { "GetType=0;cards=1;show.1=1;show.2=2;show.3=3;show.4=4;old region=1;GetRegionNumberMapIsIn=2", 0, "{this+21c=0} {this+248=0} this+130.IsInventoryScreen() GetRegionsToDisplay(out) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) "
     "PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(3) "
     "PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(4) Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) "
     "GetInstance.CreateComponent('PC_WORLD_MAP',0) {this+188=PC_WORLD_MAP} GetInstance.GetUIScale() GetInstance.GetUIScale() GetInstance.GetUIScale() "
     "PC_WORLD_MAP.SetMaxZoom(1.5 1.5) PC_WORLD_MAP.SetMinZoom(0.2 0.2) PC_WORLD_MAP.SetZoomCenter(3020 4495) this+130.IsInventoryScreen() "
     "GetInstance.CreateComponent('PC_MAP_LIST',0) PC_MAP_LIST.FindChild('PC_LIST_POSITION_DUMMY') PC_MAP_LIST.FindChild('PC_UI_MAP_FRAME') "
     "PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_MAP_FRAME) {this+214=PC_MAP_LIST} PC_MAP_LIST.FindChild('PC_UI_MAP_FRAME') PC_MAP_LIST.FindChild('PC_TITLE_WORLD_MAP') "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_WORLD_MAP) PC_MAP_LIST.FindChild('PC_TITLE_TELEPORT_REGIONS') PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT_REGIONS) "
     "GetInstance.CreateComponent('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT',0) PC_MAP_LIST.AddNonScrollingChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT*1) "
     "GetInstance.CreateComponent('PC_DESCRIPTION_VIEWPORT',0) PC_MAP_LIST.AddNonScrollingChild(PC_DESCRIPTION_VIEWPORT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT) PC_UI_MAP_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) PC_MAP_LIST.InitialiseOffsets(4) "
     "GetRegionsToDisplay(out) this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(2) "
     "PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(4) "
     "PeekWorld.PeekWorldMap.GetRegion(4) players.GetMainPlayer.GetPControlledCreature() GetInstance.CreateComponent('UI_HERO_MARKER_MAIN',0) "
     "GetWorldMap.GetRegionNumberMapIsIn(21) GetWorldMap.GetRegion(2) GetRegion(2).GetWorldMapOffset() physics.GetFacingAngleXY() UI_HERO_MARKER_MAIN.SetAngle(-0.5) "
     "PC_WORLD_MAP.AddChild(UI_HERO_MARKER_MAIN*1) card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() "
     "card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() "
     "card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.IsCore() "
     "GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_HERO_MARKER_MAIN let go card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.GetRegionName() number of "
     "'card1.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) GetRegion(1).GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN*1) "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region1.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER.SetGraphicIndex(7) Region1.GetNameGraphicOffset() "
     "Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER*1) GetRegionTeleporter(Region1) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_CORE_MARKER_MAIN let go Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN*1) UI_REGION_NAME_MARKER let go "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region2.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#2.SetGraphicIndex(7) Region2.GetNameGraphicOffset() "
     "Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#2*1) GetRegionTeleporter(Region2) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_TELEPORT_MARKER_MAIN let go Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#2*1) UI_REGION_NAME_MARKER#2 let go "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region3.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#3.SetGraphicIndex(7) Region3.GetNameGraphicOffset() "
     "Region3.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#3*1) GetRegionTeleporter(Region3) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_TELEPORT_MARKER_MAIN#2 let go Region3.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#3*1) UI_REGION_NAME_MARKER#3 let go "
     "GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region4.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#4.SetGraphicIndex(7) Region4.GetNameGraphicOffset() "
     "Region4.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#4*1) GetRegionTeleporter(Region4) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) "
     "UI_TELEPORT_MARKER_MAIN#3 let go Region4.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#4*1) UI_REGION_NAME_MARKER#4 let go "
     "Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) UI_TELEPORT_MARKER_MAIN#4 let go this+130.IsInventoryScreen() "
     "texts.GetTextBySymbol('Shown1') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown1.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown1*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT.SetValue('Shown1',1,1) Shown1.AddChild(PC_SUBTITLE_INDEPENDANT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT) number of 'Region1'=1 "
     "GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT,Region1,1) Shown1.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown1.AddChild(PC_SUB_LIST*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_REGION_MAP*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.GetType() GetMiniMapGraphic(Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "TEXT_GUI_MENU_ZOOMED_REGION.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE*1) PC_SUB_LIST.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE,Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE let go PC_MAP_MENU_MINI_MAP_TEMPLATE let go TEXT_GUI_MENU_ZOOMED_REGION "
     "let go PC_TITLE_REGION_MAP let go PC_SUB_LIST let go {this+21c=1} GetInstance.GetUIScale() Region1.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() "
     "PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT let go PC_SUBTITLE_INDEPENDANT let go Shown1 let go texts.GetTextBySymbol('Shown2') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown2.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown2*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#2.SetValue('Shown2',1,1) Shown2.AddChild(PC_SUBTITLE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#2) number of "
     "'Region2'=2 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() PC_MAP_LIST.SetDefaultChild(1) "
     "GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2,Region2,1) "
     "Shown2.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown2.AddChild(PC_SUB_LIST#2*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_REGION_MAP#2*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP#2) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.GetType() GetMiniMapGraphic(Region2) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "TEXT_GUI_MENU_ZOOMED_REGION#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2*1) PC_SUB_LIST#2.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION#2*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#2,Region2) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2 let go PC_MAP_MENU_MINI_MAP_TEMPLATE#2 let go "
     "TEXT_GUI_MENU_ZOOMED_REGION#2 let go PC_TITLE_REGION_MAP#2 let go PC_SUB_LIST#2 let go {this+21c=2} GetInstance.GetUIScale() Region2.GetWorldMapOffset() "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2 let go PC_SUBTITLE_INDEPENDANT#2 let go Shown2 let go "
     "texts.GetTextBySymbol('Shown3') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown3',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown3.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown3*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#3.SetValue('Shown3',1,1) Shown3.AddChild(PC_SUBTITLE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#3) number of "
     "'Region3'=3 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3,Region3,1) "
     "Shown3.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown3.AddChild(PC_SUB_LIST#3*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE_REGION_MAP#3*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP#3) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3.GetType() GetMiniMapGraphic(Region3) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "TEXT_GUI_MENU_ZOOMED_REGION#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3*1) PC_SUB_LIST#3.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION#3*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#3,Region3) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3 let go PC_MAP_MENU_MINI_MAP_TEMPLATE#3 let go "
     "TEXT_GUI_MENU_ZOOMED_REGION#3 let go PC_TITLE_REGION_MAP#3 let go PC_SUB_LIST#3 let go {this+21c=3} GetInstance.GetUIScale() Region3.GetWorldMapOffset() "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3 let go PC_SUBTITLE_INDEPENDANT#3 let go Shown3 let go "
     "texts.GetTextBySymbol('Shown4') this+130.IsInventoryScreen() "
     "GetInstance.CreateMenuEntryComponent('Shown4',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown4.AddActionOnBack([274: "
     "valid 1]*1) end[274: valid 1] PC_MAP_LIST.AddScrollingChildAndSetOffsets(Shown4*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#4.SetValue('Shown4',1,1) Shown4.AddChild(PC_SUBTITLE_INDEPENDANT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#4) number of "
     "'Region4'=4 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4,Region4,1) "
     "Shown4.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "Shown4.AddChild(PC_SUB_LIST#4*2) GetInstance.CreateComponent('PC_TITLE_REGION_MAP',0) PC_SUB_LIST#4.AddNonScrollingChild(PC_TITLE_REGION_MAP#4*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_REGION_MAP#4) texts.GetTextBySymbol('TEXT_GUI_MENU_ZOOMED_REGION') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_ZOOMED_REGION',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4.GetType() GetMiniMapGraphic(Region4) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4.SetGraphicIndex(7) "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "TEXT_GUI_MENU_ZOOMED_REGION#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4*1) PC_SUB_LIST#4.AddScrollingChild(TEXT_GUI_MENU_ZOOMED_REGION#4*1) "
     "CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#4,Region4) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4 let go PC_MAP_MENU_MINI_MAP_TEMPLATE#4 let go "
     "TEXT_GUI_MENU_ZOOMED_REGION#4 let go PC_TITLE_REGION_MAP#4 let go PC_SUB_LIST#4 let go {this+21c=4} GetInstance.GetUIScale() Region4.GetWorldMapOffset() "
     "GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4 let go PC_SUBTITLE_INDEPENDANT#4 let go Shown4 let go "
     "PC_MAP_LIST.AddNonScrollingChild(PC_WORLD_MAP*1) PC_DESCRIPTION_VIEWPORT let go PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT let go PC_WORLD_MAP let go = PC_MAP_LIST has 55; "
     "states of PC_WORLD_MAP 8:1920 3274/ +0=103 +4=3 +1c=0.5f; 9:920 2174/ +0=103 +4=3 +1c=0.5f; 10:-80 1074/ +0=103 +4=3 +1c=0.5f; 11:-1080 -26/ +0=103 +4=3 +1c=0.5f; states "
     "of UI_HERO_MARKER_MAIN 0:210 211/; states of UI_CORE_MARKER_MAIN 0:110 111/; states of UI_REGION_NAME_MARKER 0:0 0/; states of UI_TELEPORT_MARKER_MAIN 0:110 111/; states "
     "of UI_REGION_NAME_MARKER#2 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#2 0:210 211/; states of UI_REGION_NAME_MARKER#3 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#3 0:310 "
     "311/; states of UI_REGION_NAME_MARKER#4 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#4 0:410 411/; the map has 4: 0=Region1 1=Region2 2=Region3 3=Region4 ", "15809 def7|" }, // four regions on the map; an old one goes
    { "cards=1;active=1;IsCore=0;GetRegionNumberMapIsIn=6;offmap=6", 0, "{this+248=0} this+130.IsInventoryScreen() GetRegionsToDisplay(out) = 0 has 55; the map has 0: ", "" }, // nothing is shown but the region of the hero
    { "IsInventoryScreen=0;GetRegionCount=7;GetRegionTeleporter=1;GetLoadedRegion=9;active=0;guild=99;GetRegionNumberMapIsIn=8", 0, "{this+248=0} this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(1) GetRegionTeleporter(Region1) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegionCount() "
     "PeekWorld.PeekWorldMap.GetRegion(2) GetRegionTeleporter(Region2) PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(2) "
     "PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(3) GetRegionTeleporter(Region3) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegionCount() "
     "PeekWorld.PeekWorldMap.GetRegion(4) GetRegionTeleporter(Region4) PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(4) "
     "PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(5) GetRegionTeleporter(Region5) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(5) PeekWorld.PeekWorldMap.GetRegion(5) PeekWorld.PeekWorldMap.GetRegionCount() "
     "PeekWorld.PeekWorldMap.GetRegion(6) GetRegionTeleporter(Region6) PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(6) "
     "PeekWorld.PeekWorldMap.GetRegion(6) PeekWorld.PeekWorldMap.GetRegionCount() this+130.IsInventoryScreen() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) "
     "Get.GetPDefFromGlobalIndex(7) GetInstance.CreateComponent('PC_WORLD_MAP',0) {this+188=PC_WORLD_MAP} GetInstance.GetUIScale() GetInstance.GetUIScale() "
     "GetInstance.GetUIScale() PC_WORLD_MAP.SetMaxZoom(1.5 1.5) PC_WORLD_MAP.SetMinZoom(0.2 0.2) PC_WORLD_MAP.SetZoomCenter(3020 4495) this+130.IsInventoryScreen() "
     "GetInstance.CreateComponent('PC_TELEPORT_LIST',0) PC_TELEPORT_LIST.FindChild('PC_LIST_POSITION_DUMMY') PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') "
     "PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_MAP_FRAME) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_UP') GetInstance.AddObserver(SCROLL_DESCRIPTION_UP+4) "
     "SCROLL_DESCRIPTION_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_DOWN') GetInstance.AddObserver(SCROLL_DESCRIPTION_DOWN+4) "
     "SCROLL_DESCRIPTION_DOWN+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_BACK_CLICKABLE') GetInstance.AddObserver(PC_BACK_CLICKABLE+4) "
     "PC_BACK_CLICKABLE+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_CLOSE_CLICKABLE') GetInstance.AddObserver(PC_CLOSE_CLICKABLE+4) PC_CLOSE_CLICKABLE+4.ObserveEvent(25) "
     "PC_TELEPORT_LIST.FindChild('SCROLL_LIST_UP') GetInstance.AddObserver(SCROLL_LIST_UP+4) SCROLL_LIST_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_LIST_DOWN') "
     "GetInstance.AddObserver(SCROLL_LIST_DOWN+4) SCROLL_LIST_DOWN+4.ObserveEvent(25) {this+214=PC_TELEPORT_LIST} PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') "
     "PC_TELEPORT_LIST.FindChild('PC_TITLE_WORLD_MAP') PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_WORLD_MAP) PC_TELEPORT_LIST.FindChild('PC_TITLE_TELEPORT_REGIONS') "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT_REGIONS) GetInstance.CreateComponent('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT',0) "
     "PC_TELEPORT_LIST.AddNonScrollingChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT*1) GetInstance.CreateComponent('PC_DESCRIPTION_VIEWPORT',0) "
     "PC_TELEPORT_LIST.AddNonScrollingChild(PC_DESCRIPTION_VIEWPORT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) PC_TELEPORT_LIST.InitialiseOffsets(6) GetRegionsToDisplay(out) this+130.IsInventoryScreen() number of "
     "'Region1'=1 number of 'Region2'=2 number of 'Region3'=3 number of 'Region4'=4 number of 'Region5'=5 number of 'Region6'=6 PeekWorld.PeekWorldMap.GetRegion(1) "
     "PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(3) "
     "PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(5) "
     "PeekWorld.PeekWorldMap.GetRegion(5) PeekWorld.PeekWorldMap.GetRegion(6) PeekWorld.PeekWorldMap.GetRegion(6) players.GetMainPlayer.GetPControlledCreature() "
     "GetInstance.CreateComponent('UI_HERO_MARKER_MAIN',0) GetWorldMap.GetRegionNumberMapIsIn(21) GetWorldMap.GetRegion(8) GetRegion(8).GetWorldMapOffset() "
     "physics.GetFacingAngleXY() UI_HERO_MARKER_MAIN.SetAngle(-0.5) PC_WORLD_MAP.AddChild(UI_HERO_MARKER_MAIN*1) GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "Region1.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER.SetGraphicIndex(7) Region1.GetNameGraphicOffset() Region1.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER*1) GetRegionTeleporter(Region1) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_HERO_MARKER_MAIN let go "
     "Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN*1) UI_REGION_NAME_MARKER let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "Region2.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#2.SetGraphicIndex(7) Region2.GetNameGraphicOffset() Region2.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#2*1) GetRegionTeleporter(Region2) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN let go "
     "Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#2*1) UI_REGION_NAME_MARKER#2 let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "Region3.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#3.SetGraphicIndex(7) Region3.GetNameGraphicOffset() Region3.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#3*1) GetRegionTeleporter(Region3) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#2 let go "
     "Region3.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#3*1) UI_REGION_NAME_MARKER#3 let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "Region4.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#4.SetGraphicIndex(7) Region4.GetNameGraphicOffset() Region4.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#4*1) GetRegionTeleporter(Region4) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#3 let go "
     "Region4.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#4*1) UI_REGION_NAME_MARKER#4 let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "Region5.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#5.SetGraphicIndex(7) Region5.GetNameGraphicOffset() Region5.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#5*1) GetRegionTeleporter(Region5) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#4 let go "
     "Region5.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#5*1) UI_REGION_NAME_MARKER#5 let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) "
     "Region6.GetWorldMapNameGraphic() UI_REGION_NAME_MARKER#6.SetGraphicIndex(7) Region6.GetNameGraphicOffset() Region6.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#6*1) GetRegionTeleporter(Region6) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#5 let go "
     "Region6.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#6*1) UI_REGION_NAME_MARKER#6 let go Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) "
     "Get.GetPDefFromGlobalIndex(7) UI_TELEPORT_MARKER_MAIN#6 let go this+130.IsInventoryScreen() number of 'Region1'=1 number of 'Region2'=2 number of 'Region3'=3 number of "
     "'Region4'=4 number of 'Region5'=5 number of 'Region6'=6 texts.GetTextBySymbol('Shown1') this+130.IsInventoryScreen() number of 'Region1'=1 "
     "GetInstance.CreateMenuEntryComponent('Shown1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown1.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown1*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT.SetValue('Shown1',1,1) Shown1.AddChild(PC_SUBTITLE_INDEPENDANT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT) number of 'Region1'=1 "
     "GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT,Region1,1) Shown1.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_TELEPORT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT) "
     "Shown1.AddChild(PC_SUB_LIST*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChild(TEXT_GUI_MENU_TELEPORT*1) GetRegionTeleporter(Region1) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT.AddAction([5: | 8 "
     "valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "TEXT_GUI_MENU_TELEPORT.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE,Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE let go "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT let go PC_TITLE_TELEPORT let go PC_SUB_LIST let go {this+21c=1} GetInstance.GetUIScale() "
     "Region1.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT let go PC_SUBTITLE_INDEPENDANT let "
     "go Shown1 let go texts.GetTextBySymbol('Shown2') this+130.IsInventoryScreen() number of 'Region2'=2 "
     "GetInstance.CreateMenuEntryComponent('Shown2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown2.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown2*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#2.SetValue('Shown2',1,1) Shown2.AddChild(PC_SUBTITLE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#2) number of "
     "'Region2'=2 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2,Region2,1) "
     "Shown2.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_TELEPORT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#2) "
     "Shown2.AddChild(PC_SUB_LIST#2*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#2.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#2*1) GetRegionTeleporter(Region2) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#2.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "TEXT_GUI_MENU_TELEPORT#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#2,Region2) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#2 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#2 let go PC_TITLE_TELEPORT#2 let go PC_SUB_LIST#2 let go {this+21c=2} "
     "GetInstance.GetUIScale() Region2.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2 let go "
     "PC_SUBTITLE_INDEPENDANT#2 let go Shown2 let go texts.GetTextBySymbol('Shown3') this+130.IsInventoryScreen() number of 'Region3'=3 "
     "GetInstance.CreateMenuEntryComponent('Shown3',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown3.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown3*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#3.SetValue('Shown3',1,1) Shown3.AddChild(PC_SUBTITLE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#3) number of "
     "'Region3'=3 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3,Region3,1) "
     "Shown3.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE_TELEPORT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#3) "
     "Shown3.AddChild(PC_SUB_LIST#3*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#3.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#3*1) GetRegionTeleporter(Region3) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#3.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "TEXT_GUI_MENU_TELEPORT#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#3,Region3) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#3 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#3 let go PC_TITLE_TELEPORT#3 let go PC_SUB_LIST#3 let go {this+21c=3} "
     "GetInstance.GetUIScale() Region3.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3 let go "
     "PC_SUBTITLE_INDEPENDANT#3 let go Shown3 let go texts.GetTextBySymbol('Shown4') this+130.IsInventoryScreen() number of 'Region4'=4 "
     "GetInstance.CreateMenuEntryComponent('Shown4',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown4.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown4*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#4.SetValue('Shown4',1,1) Shown4.AddChild(PC_SUBTITLE_INDEPENDANT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#4) number of "
     "'Region4'=4 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4,Region4,1) "
     "Shown4.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#4.AddNonScrollingChild(PC_TITLE_TELEPORT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#4) "
     "Shown4.AddChild(PC_SUB_LIST#4*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#4.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#4*1) GetRegionTeleporter(Region4) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#4.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "TEXT_GUI_MENU_TELEPORT#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#4,Region4) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#4 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#4 let go PC_TITLE_TELEPORT#4 let go PC_SUB_LIST#4 let go {this+21c=4} "
     "GetInstance.GetUIScale() Region4.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4 let go "
     "PC_SUBTITLE_INDEPENDANT#4 let go Shown4 let go texts.GetTextBySymbol('Shown5') this+130.IsInventoryScreen() number of 'Region5'=5 "
     "GetInstance.CreateMenuEntryComponent('Shown5',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown5.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown5*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#5.SetValue('Shown5',1,1) Shown5.AddChild(PC_SUBTITLE_INDEPENDANT#5*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#5) number of "
     "'Region5'=5 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#5,Region5,1) "
     "Shown5.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#5*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#5) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#5) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#5.AddNonScrollingChild(PC_TITLE_TELEPORT#5*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#5) "
     "Shown5.AddChild(PC_SUB_LIST#5*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#5.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#5*1) GetRegionTeleporter(Region5) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#5.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#5) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#5.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#5.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#5*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#5) "
     "TEXT_GUI_MENU_TELEPORT#5.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#5*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#5,Region5) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#5 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#5 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#5 let go PC_TITLE_TELEPORT#5 let go PC_SUB_LIST#5 let go {this+21c=5} "
     "GetInstance.GetUIScale() Region5.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#5 let go "
     "PC_SUBTITLE_INDEPENDANT#5 let go Shown5 let go texts.GetTextBySymbol('Shown6') this+130.IsInventoryScreen() number of 'Region6'=6 "
     "GetInstance.CreateMenuEntryComponent('Shown6',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown6.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown6*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#6.SetValue('Shown6',1,1) Shown6.AddChild(PC_SUBTITLE_INDEPENDANT#6*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#6) number of "
     "'Region6'=6 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#6,Region6,1) "
     "Shown6.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#6*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#6) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#6) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#6.AddNonScrollingChild(PC_TITLE_TELEPORT#6*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#6) "
     "Shown6.AddChild(PC_SUB_LIST#6*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#6.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#6*1) GetRegionTeleporter(Region6) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#6.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#6) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#6.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#6.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#6*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#6) "
     "TEXT_GUI_MENU_TELEPORT#6.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#6*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#6,Region6) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#6 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#6 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#6 let go PC_TITLE_TELEPORT#6 let go PC_SUB_LIST#6 let go {this+21c=6} "
     "GetInstance.GetUIScale() Region6.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#6 let go "
     "PC_SUBTITLE_INDEPENDANT#6 let go Shown6 let go PC_TELEPORT_LIST.AddNonScrollingChild(PC_WORLD_MAP*1) PC_DESCRIPTION_VIEWPORT let go PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT "
     "let go PC_WORLD_MAP let go = PC_TELEPORT_LIST has 55; states of PC_WORLD_MAP 8:1920 3274/ +0=103 +4=3 +1c=0.5f; 9:920 2174/ +0=103 +4=3 +1c=0.5f; 10:-80 1074/ +0=103 "
     "+4=3 +1c=0.5f; 11:-1080 -26/ +0=103 +4=3 +1c=0.5f; 12:-2080 -1126/ +0=103 +4=3 +1c=0.5f; 13:-3080 -2226/ +0=103 +4=3 +1c=0.5f; states of UI_HERO_MARKER_MAIN 0:810 811/; "
     "states of UI_REGION_NAME_MARKER 0:0 0/; states of UI_TELEPORT_MARKER_MAIN 0:110 111/; states of UI_REGION_NAME_MARKER#2 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#2 0:210 "
     "211/; states of UI_REGION_NAME_MARKER#3 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#3 0:310 311/; states of UI_REGION_NAME_MARKER#4 0:0 0/; states of "
     "UI_TELEPORT_MARKER_MAIN#4 0:410 411/; states of UI_REGION_NAME_MARKER#5 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#5 0:510 511/; states of UI_REGION_NAME_MARKER#6 0:0 0/; "
     "states of UI_TELEPORT_MARKER_MAIN#6 0:610 611/; the map has 6: 0=Region1 1=Region2 2=Region3 3=Region4 4=Region5 5=Region6 ", "23612 def7|" }, // seven regions to teleport to
    { "IsInventoryScreen=0;GetRegionCount=4;GetRegionTeleporter=1;GetLoadedRegion=9;cards=4;active=4;GetRegionNumberMapIsIn=8;guild=99", 0, "{this+248=0} this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(1) GetRegionTeleporter(Region1) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegionCount() "
     "PeekWorld.PeekWorldMap.GetRegion(2) GetRegionTeleporter(Region2) PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(2) "
     "PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegionCount() PeekWorld.PeekWorldMap.GetRegion(3) GetRegionTeleporter(Region3) "
     "PeekWorld.PeekWorldMap.GetLoadedRegion() PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegionCount() "
     "card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() number of 'card1.GetTeleporterRegionN'=1 "
     "PeekWorld.PeekWorldMap.GetRegion(1) GetRegionTeleporter(Region1) card1.GetTeleporterRegionName() number of 'card1.GetTeleporterRegionN'=1 "
     "PeekWorld.PeekWorldMap.GetRegion(1) card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() "
     "number of 'card2.GetTeleporterRegionN'=2 PeekWorld.PeekWorldMap.GetRegion(2) GetRegionTeleporter(Region2) card2.GetTeleporterRegionName() number of "
     "'card2.GetTeleporterRegionN'=2 PeekWorld.PeekWorldMap.GetRegion(2) card2.GetTeleporterRegionName() card3.GetTeleporterRegionName() card3.GetTeleporterRegionName() "
     "card3.GetTeleporterRegionName() number of 'card3.GetTeleporterRegionN'=3 PeekWorld.PeekWorldMap.GetRegion(3) GetRegionTeleporter(Region3) card3.GetTeleporterRegionName() "
     "number of 'card3.GetTeleporterRegionN'=3 PeekWorld.PeekWorldMap.GetRegion(3) card3.GetTeleporterRegionName() card4.GetTeleporterRegionName() "
     "card4.GetTeleporterRegionName() card4.GetTeleporterRegionName() number of 'card4.GetTeleporterRegionN'=4 PeekWorld.PeekWorldMap.GetRegion(4) GetRegionTeleporter(Region4) "
     "card4.GetTeleporterRegionName() number of 'card4.GetTeleporterRegionN'=4 PeekWorld.PeekWorldMap.GetRegion(4) card4.GetTeleporterRegionName() "
     "PeekWorldMap.GetLoadedRegion() PeekWorldMap.GetRegion(9) this+130.IsInventoryScreen() Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) "
     "Get.GetPDefFromGlobalIndex(7) GetInstance.CreateComponent('PC_WORLD_MAP',0) {this+188=PC_WORLD_MAP} GetInstance.GetUIScale() GetInstance.GetUIScale() "
     "GetInstance.GetUIScale() PC_WORLD_MAP.SetMaxZoom(1.5 1.5) PC_WORLD_MAP.SetMinZoom(0.2 0.2) PC_WORLD_MAP.SetZoomCenter(3020 4495) this+130.IsInventoryScreen() "
     "GetInstance.CreateComponent('PC_TELEPORT_LIST',0) PC_TELEPORT_LIST.FindChild('PC_LIST_POSITION_DUMMY') PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') "
     "PC_LIST_POSITION_DUMMY.AddPositionChild(PC_UI_MAP_FRAME) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_UP') GetInstance.AddObserver(SCROLL_DESCRIPTION_UP+4) "
     "SCROLL_DESCRIPTION_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_DESCRIPTION_DOWN') GetInstance.AddObserver(SCROLL_DESCRIPTION_DOWN+4) "
     "SCROLL_DESCRIPTION_DOWN+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_BACK_CLICKABLE') GetInstance.AddObserver(PC_BACK_CLICKABLE+4) "
     "PC_BACK_CLICKABLE+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('PC_CLOSE_CLICKABLE') GetInstance.AddObserver(PC_CLOSE_CLICKABLE+4) PC_CLOSE_CLICKABLE+4.ObserveEvent(25) "
     "PC_TELEPORT_LIST.FindChild('SCROLL_LIST_UP') GetInstance.AddObserver(SCROLL_LIST_UP+4) SCROLL_LIST_UP+4.ObserveEvent(25) PC_TELEPORT_LIST.FindChild('SCROLL_LIST_DOWN') "
     "GetInstance.AddObserver(SCROLL_LIST_DOWN+4) SCROLL_LIST_DOWN+4.ObserveEvent(25) {this+214=PC_TELEPORT_LIST} PC_TELEPORT_LIST.FindChild('PC_UI_MAP_FRAME') "
     "PC_TELEPORT_LIST.FindChild('PC_TITLE_WORLD_MAP') PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_WORLD_MAP) PC_TELEPORT_LIST.FindChild('PC_TITLE_TELEPORT_REGIONS') "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT_REGIONS) GetInstance.CreateComponent('PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT',0) "
     "PC_TELEPORT_LIST.AddNonScrollingChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT*1) GetInstance.CreateComponent('PC_DESCRIPTION_VIEWPORT',0) "
     "PC_TELEPORT_LIST.AddNonScrollingChild(PC_DESCRIPTION_VIEWPORT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) PC_TELEPORT_LIST.InitialiseOffsets(4) GetRegionsToDisplay(out) this+130.IsInventoryScreen() number of "
     "'Region1'=1 number of 'Region2'=2 number of 'Region3'=3 number of 'Region4'=4 PeekWorld.PeekWorldMap.GetRegion(1) PeekWorld.PeekWorldMap.GetRegion(1) "
     "PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(2) PeekWorld.PeekWorldMap.GetRegion(3) PeekWorld.PeekWorldMap.GetRegion(3) "
     "PeekWorld.PeekWorldMap.GetRegion(4) PeekWorld.PeekWorldMap.GetRegion(4) players.GetMainPlayer.GetPControlledCreature() "
     "GetInstance.CreateComponent('UI_HERO_MARKER_MAIN',0) GetWorldMap.GetRegionNumberMapIsIn(21) GetWorldMap.GetRegion(8) GetRegion(8).GetWorldMapOffset() "
     "physics.GetFacingAngleXY() UI_HERO_MARKER_MAIN.SetAngle(-0.5) PC_WORLD_MAP.AddChild(UI_HERO_MARKER_MAIN*1) card1.GetTeleporterRegionName() "
     "card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card3.GetTeleporterRegionName() card3.GetTeleporterRegionName() "
     "card4.GetTeleporterRegionName() card4.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() "
     "card2.GetTeleporterRegionName() card3.GetTeleporterRegionName() card3.GetTeleporterRegionName() card4.GetTeleporterRegionName() card4.GetTeleporterRegionName() "
     "card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card3.GetTeleporterRegionName() "
     "card3.GetTeleporterRegionName() card4.GetTeleporterRegionName() card4.GetTeleporterRegionName() card1.GetTeleporterRegionName() card1.GetTeleporterRegionName() "
     "card2.GetTeleporterRegionName() card2.GetTeleporterRegionName() card3.GetTeleporterRegionName() card3.GetTeleporterRegionName() card4.GetTeleporterRegionName() "
     "card4.GetTeleporterRegionName() card1.GetRegionName() number of 'card1.GetRegionName'=1 card2.GetRegionName() number of 'card2.GetRegionName'=2 card3.GetRegionName() "
     "number of 'card3.GetRegionName'=3 card4.GetRegionName() number of 'card4.GetRegionName'=4 card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.IsCore() "
     "GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_HERO_MARKER_MAIN let go card1.GetRegionName() number of 'card1.GetRegionName'=1 card1.GetRegionName() number of "
     "'card1.GetRegionName'=1 PeekWorld.PeekWorldMap.GetRegion(1) GetRegion(1).GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN*1) card2.GetRegionName() number of "
     "'card2.GetRegionName'=2 card2.IsCore() GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_CORE_MARKER_MAIN let go card2.GetRegionName() number of "
     "'card2.GetRegionName'=2 card2.GetRegionName() number of 'card2.GetRegionName'=2 PeekWorld.PeekWorldMap.GetRegion(2) GetRegion(2).GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN#2*1) card3.GetRegionName() number of 'card3.GetRegionName'=3 card3.IsCore() "
     "GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_CORE_MARKER_MAIN#2 let go card3.GetRegionName() number of 'card3.GetRegionName'=3 card3.GetRegionName() number of "
     "'card3.GetRegionName'=3 PeekWorld.PeekWorldMap.GetRegion(3) GetRegion(3).GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN#3*1) card4.GetRegionName() number "
     "of 'card4.GetRegionName'=4 card4.IsCore() GetInstance.CreateComponent('UI_CORE_MARKER_MAIN',0) UI_CORE_MARKER_MAIN#3 let go card4.GetRegionName() number of "
     "'card4.GetRegionName'=4 card4.GetRegionName() number of 'card4.GetRegionName'=4 PeekWorld.PeekWorldMap.GetRegion(4) GetRegion(4).GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_CORE_MARKER_MAIN#4*1) GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region1.GetWorldMapNameGraphic() "
     "UI_REGION_NAME_MARKER.SetGraphicIndex(7) Region1.GetNameGraphicOffset() Region1.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER*1) "
     "GetRegionTeleporter(Region1) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_CORE_MARKER_MAIN#4 let go Region1.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN*1) UI_REGION_NAME_MARKER let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region2.GetWorldMapNameGraphic() "
     "UI_REGION_NAME_MARKER#2.SetGraphicIndex(7) Region2.GetNameGraphicOffset() Region2.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#2*1) "
     "GetRegionTeleporter(Region2) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN let go Region2.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#2*1) UI_REGION_NAME_MARKER#2 let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region3.GetWorldMapNameGraphic() "
     "UI_REGION_NAME_MARKER#3.SetGraphicIndex(7) Region3.GetNameGraphicOffset() Region3.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#3*1) "
     "GetRegionTeleporter(Region3) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#2 let go Region3.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#3*1) UI_REGION_NAME_MARKER#3 let go GetInstance.CreateComponent('UI_REGION_NAME_MARKER',0) Region4.GetWorldMapNameGraphic() "
     "UI_REGION_NAME_MARKER#4.SetGraphicIndex(7) Region4.GetNameGraphicOffset() Region4.GetWorldMapOffset() PC_WORLD_MAP.AddChild(UI_REGION_NAME_MARKER#4*1) "
     "GetRegionTeleporter(Region4) GetInstance.CreateComponent('UI_TELEPORT_MARKER_MAIN',0) UI_TELEPORT_MARKER_MAIN#3 let go Region4.GetWorldMapOffset() "
     "PC_WORLD_MAP.AddChild(UI_TELEPORT_MARKER_MAIN#4*1) UI_REGION_NAME_MARKER#4 let go Get.GetGlobalIndexFromClassIndex('UI_MISC_THINGS_DEF',1) Get.GetPDefFromGlobalIndex(7) "
     "UI_TELEPORT_MARKER_MAIN#4 let go this+130.IsInventoryScreen() number of 'Region1'=1 number of 'Region2'=2 number of 'Region3'=3 number of 'Region4'=4 "
     "texts.GetTextBySymbol('Shown1') this+130.IsInventoryScreen() number of 'Region1'=1 "
     "GetInstance.CreateMenuEntryComponent('Shown1',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown1.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown1*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT.SetValue('Shown1',1,1) Shown1.AddChild(PC_SUBTITLE_INDEPENDANT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT) number of 'Region1'=1 "
     "GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT,Region1,1) Shown1.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT*1) "
     "PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST.AddNonScrollingChild(PC_TITLE_TELEPORT*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT) "
     "Shown1.AddChild(PC_SUB_LIST*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST.AddScrollingChild(TEXT_GUI_MENU_TELEPORT*1) GetRegionTeleporter(Region1) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT.AddAction([5: | 8 "
     "valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE) "
     "TEXT_GUI_MENU_TELEPORT.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE,Region1) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE let go "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT let go PC_TITLE_TELEPORT let go PC_SUB_LIST let go {this+21c=1} GetInstance.GetUIScale() "
     "Region1.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT let go PC_SUBTITLE_INDEPENDANT let "
     "go Shown1 let go texts.GetTextBySymbol('Shown2') this+130.IsInventoryScreen() number of 'Region2'=2 "
     "GetInstance.CreateMenuEntryComponent('Shown2',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown2.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown2*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#2.SetValue('Shown2',1,1) Shown2.AddChild(PC_SUBTITLE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#2) number of "
     "'Region2'=2 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2,Region2,1) "
     "Shown2.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#2.AddNonScrollingChild(PC_TITLE_TELEPORT#2*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#2) "
     "Shown2.AddChild(PC_SUB_LIST#2*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#2.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#2*1) GetRegionTeleporter(Region2) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#2.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2) "
     "TEXT_GUI_MENU_TELEPORT#2.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#2*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#2,Region2) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#2 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#2 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#2 let go PC_TITLE_TELEPORT#2 let go PC_SUB_LIST#2 let go {this+21c=2} "
     "GetInstance.GetUIScale() Region2.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#2 let go "
     "PC_SUBTITLE_INDEPENDANT#2 let go Shown2 let go texts.GetTextBySymbol('Shown3') this+130.IsInventoryScreen() number of 'Region3'=3 "
     "GetInstance.CreateMenuEntryComponent('Shown3',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown3.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown3*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#3.SetValue('Shown3',1,1) Shown3.AddChild(PC_SUBTITLE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#3) number of "
     "'Region3'=3 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3,Region3,1) "
     "Shown3.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#3.AddNonScrollingChild(PC_TITLE_TELEPORT#3*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#3) "
     "Shown3.AddChild(PC_SUB_LIST#3*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#3.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#3*1) GetRegionTeleporter(Region3) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#3.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3) "
     "TEXT_GUI_MENU_TELEPORT#3.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#3*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#3,Region3) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#3 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#3 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#3 let go PC_TITLE_TELEPORT#3 let go PC_SUB_LIST#3 let go {this+21c=3} "
     "GetInstance.GetUIScale() Region3.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#3 let go "
     "PC_SUBTITLE_INDEPENDANT#3 let go Shown3 let go texts.GetTextBySymbol('Shown4') this+130.IsInventoryScreen() number of 'Region4'=4 "
     "GetInstance.CreateMenuEntryComponent('Shown4',0,1,'PC_MENU_ENTRY_BRANCH_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') this+130.IsInventoryScreen() Shown4.AddActionOnBack([80: "
     "valid 1]*1) end[80: valid 1] PC_TELEPORT_LIST.AddScrollingChildAndSetOffsets(Shown4*1) GetInstance.CreateComponent('PC_SUBTITLE_INDEPENDANT',0) "
     "PC_SUBTITLE_INDEPENDANT#4.SetValue('Shown4',1,1) Shown4.AddChild(PC_SUBTITLE_INDEPENDANT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_SUBTITLE_INDEPENDANT#4) number of "
     "'Region4'=4 GetWorldMap.GetRegionNumberMapIsIn(21) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT',0) "
     "ConstructRegionDescription(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4,Region4,1) "
     "Shown4.AddChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) "
     "PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4) this+130.IsInventoryScreen() GetInstance.CreateComponent('PC_SUB_LIST',0) "
     "GetInstance.CreateComponent('PC_TITLE_TELEPORT',0) PC_SUB_LIST#4.AddNonScrollingChild(PC_TITLE_TELEPORT#4*1) PC_UI_MAP_FRAME.AddPositionChild(PC_TITLE_TELEPORT#4) "
     "Shown4.AddChild(PC_SUB_LIST#4*2) texts.GetTextBySymbol('TEXT_GUI_MENU_TELEPORT') "
     "GetInstance.CreateMenuEntryComponent('TEXT_GUI_MENU_TELEPORT',0,1,'PC_MENU_ENTRY_TEMPLATE',0,'',0,'PC_BUTTON_BASTARD') "
     "PC_SUB_LIST#4.AddScrollingChild(TEXT_GUI_MENU_TELEPORT#4*1) GetRegionTeleporter(Region4) PeekWorldMap.GetRegionNumberMapIsIn(0) TEXT_GUI_MENU_TELEPORT#4.AddAction([5: | "
     "8 valid 1]*1) GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE',0) PC_UI_MAP_FRAME.AddPositionChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "GetInstance.CreateComponent('PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE',0) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4.GetType() "
     "PC_MAP_MENU_MINI_MAP_TEMPLATE#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4*1) PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT.AddFakeChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4) "
     "TEXT_GUI_MENU_TELEPORT#4.AddChild(PC_MAP_MENU_MINI_MAP_TEMPLATE#4*1) CreateMiniMapMarkers(PC_MAP_MENU_MINI_MAP_TEMPLATE#4,Region4) PC_MAP_MENU_MINI_MAP_TEMPLATE_SPRITE#4 "
     "let go PC_MAP_MENU_MINI_MAP_TEMPLATE#4 let go end[5: | 8 valid 1] TEXT_GUI_MENU_TELEPORT#4 let go PC_TITLE_TELEPORT#4 let go PC_SUB_LIST#4 let go {this+21c=4} "
     "GetInstance.GetUIScale() Region4.GetWorldMapOffset() GetInstance.GetUIScale() GetInstance.GetUIScale() PC_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE_INDEPENDANT#4 let go "
     "PC_SUBTITLE_INDEPENDANT#4 let go Shown4 let go PC_TELEPORT_LIST.AddNonScrollingChild(PC_WORLD_MAP*1) PC_DESCRIPTION_VIEWPORT let go PC_EXPERIENCE_SPENDING_MOVIE_VIEWPORT "
     "let go PC_WORLD_MAP let go = PC_TELEPORT_LIST has 55; states of PC_WORLD_MAP 8:1920 3274/ +0=103 +4=3 +1c=0.5f; 9:920 2174/ +0=103 +4=3 +1c=0.5f; 10:-80 1074/ +0=103 "
     "+4=3 +1c=0.5f; 11:-1080 -26/ +0=103 +4=3 +1c=0.5f; states of UI_HERO_MARKER_MAIN 0:810 811/; states of UI_CORE_MARKER_MAIN 0:110 111/; states of UI_CORE_MARKER_MAIN#2 "
     "0:210 211/; states of UI_CORE_MARKER_MAIN#3 0:310 311/; states of UI_CORE_MARKER_MAIN#4 0:410 411/; states of UI_REGION_NAME_MARKER 0:0 0/; states of "
     "UI_TELEPORT_MARKER_MAIN 0:110 111/; states of UI_REGION_NAME_MARKER#2 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#2 0:210 211/; states of UI_REGION_NAME_MARKER#3 0:0 0/; "
     "states of UI_TELEPORT_MARKER_MAIN#3 0:310 311/; states of UI_REGION_NAME_MARKER#4 0:0 0/; states of UI_TELEPORT_MARKER_MAIN#4 0:410 411/; the map has 4: 0=Region1 "
     "1=Region2 2=Region3 3=Region4 ", "20653 def7|" }, // three regions to teleport to and the one of the fourth quest
    { "IsInventoryScreen=0;GetRegionCount=1;active=0;old region=1", 1, "{this+21c=0} {this+248=0} this+130.IsInventoryScreen() PeekWorld.PeekWorldMap.GetRegionCount() this+130.IsInventoryScreen() = 0 has 0; the map has 0: ", "" }, // only asked: there are none; an old region goes
};
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); int set = c.set; (void)set;
    D self = (D)Make("this", 0x400)->at; (void)self; 
    Object* game = Make("game", 0x60); g_PMainGameComponent[0] = (D)game->at; FIELD(game->at, 0x14, D) = (D)Make("texts", 0x10)->at; Object* world = Make("world", 0x200, t_CWorld); FIELD(game->at, 0x24, D) = (D)world->at; FIELD(game->at, 0x1c, D) = (D)Make("players", 0x10)->at;
    FIELD(self, 0x130, D) = (D)t_HeroScreen; Object* hero = Make("hero", 0x100); FIELD(self, 4, D) = (D)hero->at; static D things[4]; int n = (int)Answer("cards", 2); for (int i = 0; i < n; ++i) { char b[20]; sprintf(b, "thing%d", i + 1); Object* t = Make(b, 0x100); things[i] = (D)t->at; sprintf(b, "card%d", i + 1); Object* c = Make(b, 0x60); Component(t, 108, (D)c->at); sprintf(b, "deed%d", i + 1); Object* d = Make(b, 0x80, t_Def, true); FIELD(c->at, 0xc, D) = (D)d->at; FIELD(c->at, 0x28, D) = Word(i ? "SecondQuest" : "FirstQuest"); FIELD(c->at, 0x2c, long) = 100 + i; FIELD(c->at, 0x30, long) = 200 + i; FIELD(d->at, 0x59, char) = Answer("vignette", -1) == i; FIELD(d->at, 0x68, long) = i ? 0 : (long)Answer("boasts", 3); FIELD(d->at, 0x38, long) = 70 + i; NewMap((D)d->at + 0x5c, 0, 0, 0); if (Answer("renown", -1) == i) { static const long key[] = { 0, 1, 2, 3, 4, 5 }; long levels[6] = { 9, 9, 9, 9, 9, 9 }; NewMap((D)d->at + 0x5c, 6, key, (const float*)levels); } }
    Object* quests = Make("quests", 0x100); g_quests[0] = (D)quests->at; g_quests[1] = 0; static D active[2]; Things(active, (int)Answer("active", n), things); FIELD(quests->at, 0x5c, D) = (D)active; FIELD(self, 0x218, D) = NewHead(0x6c); static D pairs[3]; pairs[0] = pairs[1] = (D)pairs; FIELD(self, 0x24c, D) = (D)pairs; FIELD(hero->at, 0x8e, unsigned short) = 21;
    static D pair[4]; if (Answer("paths", 0)) { static char ends[2][0x58]; for (int i = 0; i < 2; ++i) { FIELD(ends[i], 0x18, D) = Word(i ? "Region2" : "Region1"); pair[2 + i] = (D)ends[i]; } pair[0] = pair[1] = (D)pairs; pairs[0] = pairs[1] = (D)pair; }
    static D has; has = 0x55; FIELD(self, 0x248, char) = 1; if (Answer("old region", 0)) { D* h = (D*)FIELD(self, 0x218, D); D* n = (D*)Take(0x6c); memset(n, 0, 0x6c); n[0] = 1; n[1] = (D)h; n[4] = 42; h[1] = h[2] = h[3] = (D)n; FIELD(self, 0x21c, D) = 1; }
    for (int k = 0; k < g_count; ++k) Known(&g_objects[k]);
    g_inside = true; { A2 a = { { (D)(set & 1), set & 1 ? (D)&has : 0 } }; D r = Subject(Fresh(self), 0, a); Put("= "); Value(r, 0); Put(" has %lx; ", has); } g_inside = false; Look(); CHECK(!FIELD(self, 0x248, char)); AllStates(); { D* m = (D*)(self + 0x218); { D* h = (D*)m[0]; D* f = (D*)h[1]; D* l = f; while (f && f[2]) f = (D*)f[2]; while (l && l[3]) l = (D*)l[3]; CHECK(h[2] == (f ? (D)f : (D)h) && h[3] == (l ? (D)l : (D)h)); } Put("the map has %ld: ", m[1]); struct Go { static void Down(D* n) { if (!n) return; Down((D*)n[2]); Put("%ld=", n[4]); Whom((D)(n + 5)); Put(" "); Down((D*)n[3]); } }; Go::Down(*(D**)(m[0] + 4)); EndAll((D*)m[0], *(D**)(m[0] + 4)); Give((void*)m[0]); m[0] = m[1] = 0; Known(Named("this")); } CHECK(g_pointers == 0); g_pointers = 0;
    CHECK(g_lives == 0); CHECK(TextsAreWhole()); CHECK(!memcmp(g_pairs, g_pairsWere, sizeof g_pairs)); for (int i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (int i = 0; i < g_count; ++i) if (g_objects[i].counted && !g_objects[i].gone && *(long*)(g_objects[i].at + 4) != g_objects[i].held) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
int main()
{
    int i; for (i = 0; i < 24; ++i) t_Def[i] = (void*)Trap; t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef;
    for (i = 0; i < 45; ++i) t_Manager[i] = (void*)Trap;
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
    for (i = 0; i < 4; ++i) t_HeroScreen[i] = (void*)Trap;
    t_Manager[0] = (void*)SetEvent;
    t_Manager[2] = (void*)AddObserver;
    t_Observer[3] = (void*)ObserveEvent;
    t_CComponent[1] = (void*)Update;
    t_CComponent[2] = (void*)Draw;
    t_CComponent[3] = (void*)FindChild;
    t_CComponent[13] = (void*)SetColour;
    t_CComponent[16] = (void*)GetPosition;
    t_CComponent[59] = (void*)AddChild;
    t_CComponent[63] = (void*)GetDeletion;
    t_CComponent[65] = (void*)GetType;
    t_CComponent[66] = (void*)AddAction;
    t_CComponent[68] = (void*)AddActionOnBack;
    t_CComponent[82] = (void*)GetStates;
    t_CComponent[124] = (void*)AddPositionChild;
    t_CZoomingComponent[1] = (void*)Update_2;
    t_CZoomingComponent[2] = (void*)Draw;
    t_CZoomingComponent[3] = (void*)FindChild;
    t_CZoomingComponent[13] = (void*)SetColour;
    t_CZoomingComponent[16] = (void*)GetPosition;
    t_CZoomingComponent[59] = (void*)AddChild;
    t_CZoomingComponent[63] = (void*)GetDeletion;
    t_CZoomingComponent[65] = (void*)GetType;
    t_CZoomingComponent[66] = (void*)AddAction;
    t_CZoomingComponent[68] = (void*)AddActionOnBack;
    t_CZoomingComponent[82] = (void*)GetStates;
    t_CZoomingComponent[124] = (void*)AddPositionChild;
    t_CZoomingComponent[142] = (void*)Pan;
    t_CZoomingComponent[143] = (void*)SetMinZoom;
    t_CZoomingComponent[144] = (void*)SetMaxZoom;
    t_CZoomingComponent[145] = (void*)SetZoomCenter;
    t_CList[1] = (void*)Update_3;
    t_CList[2] = (void*)Draw;
    t_CList[3] = (void*)FindChild;
    t_CList[13] = (void*)SetColour;
    t_CList[16] = (void*)GetPosition;
    t_CList[59] = (void*)AddChild;
    t_CList[63] = (void*)GetDeletion;
    t_CList[65] = (void*)GetType;
    t_CList[66] = (void*)AddAction;
    t_CList[68] = (void*)AddActionOnBack;
    t_CList[82] = (void*)GetStates;
    t_CList[124] = (void*)AddPositionChild;
    t_CList[142] = (void*)GetSelectedChild;
    t_CList[143] = (void*)AddScrollingChildDynamically;
    t_CList[144] = (void*)AddScrollingChild;
    t_CList[145] = (void*)AddNonScrollingChild;
    t_CList[152] = (void*)AddScrollingChildAndSetOffsets;
    t_CList[156] = (void*)InitialiseOffsets;
    t_CList[158] = (void*)SetDefaultChild;
    t_CViewport[1] = (void*)Update_2;
    t_CViewport[2] = (void*)Draw_2;
    t_CViewport[3] = (void*)FindChild;
    t_CViewport[13] = (void*)SetColour;
    t_CViewport[16] = (void*)GetPosition;
    t_CViewport[59] = (void*)AddChild;
    t_CViewport[63] = (void*)GetDeletion;
    t_CViewport[65] = (void*)GetType;
    t_CViewport[66] = (void*)AddAction;
    t_CViewport[68] = (void*)AddActionOnBack;
    t_CViewport[82] = (void*)GetStates;
    t_CViewport[124] = (void*)AddPositionChild;
    t_CViewport[142] = (void*)AddFakeChild;
    t_CComponentContainer[1] = (void*)Update_2;
    t_CComponentContainer[2] = (void*)Draw;
    t_CComponentContainer[3] = (void*)FindChild;
    t_CComponentContainer[13] = (void*)SetColour;
    t_CComponentContainer[16] = (void*)GetPosition;
    t_CComponentContainer[59] = (void*)AddChild;
    t_CComponentContainer[63] = (void*)GetDeletion;
    t_CComponentContainer[65] = (void*)GetType;
    t_CComponentContainer[66] = (void*)AddAction;
    t_CComponentContainer[68] = (void*)AddActionOnBack;
    t_CComponentContainer[82] = (void*)GetStates;
    t_CComponentContainer[124] = (void*)AddPositionChild;
    t_CComponentContainer[142] = (void*)AddTextLine;
    t_CComponentContainer[143] = (void*)AddTextLine_2;
    t_CText[1] = (void*)Update_2;
    t_CText[2] = (void*)Draw;
    t_CText[3] = (void*)FindChild;
    t_CText[13] = (void*)SetColour;
    t_CText[16] = (void*)GetPosition;
    t_CText[59] = (void*)AddChild;
    t_CText[63] = (void*)GetDeletion;
    t_CText[65] = (void*)GetType;
    t_CText[66] = (void*)AddAction;
    t_CText[68] = (void*)AddActionOnBack;
    t_CText[82] = (void*)GetStates;
    t_CText[124] = (void*)AddPositionChild;
    t_CText[142] = (void*)GetValue;
    t_CText[143] = (void*)SetValue;
    t_CText[144] = (void*)SetValue_2;
    t_CText[145] = (void*)SetValue_3;
    t_CSprite[1] = (void*)Update_2;
    t_CSprite[2] = (void*)Draw_3;
    t_CSprite[3] = (void*)FindChild;
    t_CSprite[13] = (void*)SetColour;
    t_CSprite[16] = (void*)GetPosition;
    t_CSprite[59] = (void*)AddChild;
    t_CSprite[63] = (void*)GetDeletion;
    t_CSprite[65] = (void*)GetType;
    t_CSprite[66] = (void*)AddAction;
    t_CSprite[68] = (void*)AddActionOnBack;
    t_CSprite[82] = (void*)GetStates;
    t_CSprite[124] = (void*)AddPositionChild;
    t_CSprite[142] = (void*)SetAngle;
    t_CSprite[143] = (void*)SetWidth;
    t_CSprite[144] = (void*)SetHeight;
    t_CSprite[145] = (void*)SetGraphicIndex;
    t_CMesh[1] = (void*)Update_4;
    t_CMesh[2] = (void*)Draw_4;
    t_CMesh[3] = (void*)FindChild;
    t_CMesh[13] = (void*)SetColour;
    t_CMesh[16] = (void*)GetPosition;
    t_CMesh[59] = (void*)AddChild;
    t_CMesh[63] = (void*)GetDeletion;
    t_CMesh[65] = (void*)GetType;
    t_CMesh[66] = (void*)AddAction;
    t_CMesh[68] = (void*)AddActionOnBack;
    t_CMesh[82] = (void*)GetStates;
    t_CMesh[124] = (void*)AddPositionChild;
    t_CMesh[142] = (void*)GetMeshIndex;
    t_CMesh[143] = (void*)SetMeshIndex;
    t_CMesh[144] = (void*)SetHeight_2;
    t_CMesh[145] = (void*)SetWidth_2;
    t_CWorld[1] = (void*)PostLoadInit;
    t_CWorld[2] = (void*)LoadWorldFromFile;
    t_CWorld[3] = (void*)GetThingManager;
    t_CWorld[13] = (void*)PeekWorldMap_2;
    t_CWorldMap[16] = (void*)GetMapNumberAt;
    t_CTCPhysicsBase[63] = (void*)GetFacingAngleXY;
    t_HeroScreen[0] = (void*)GetScreenName;
    t_HeroScreen[1] = (void*)GetPlayerMode;
    t_HeroScreen[2] = (void*)GetScreenType;
    t_HeroScreen[3] = (void*)IsInventoryScreen;
    t_CComponent[0] = (void*)EndObject;
    t_CZoomingComponent[0] = (void*)EndObject;
    t_CList[0] = (void*)EndObject;
    t_CViewport[0] = (void*)EndObject;
    t_CComponentContainer[0] = (void*)EndObject;
    t_CText[0] = (void*)EndObject;
    t_CSprite[0] = (void*)EndObject;
    t_CMesh[0] = (void*)EndObject;
    t_CWorld[0] = (void*)EndObject;
    for (i = 0; i < 2 * (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        const Case& c = g_cases[i / 2]; g_last = i % 2 != 0; Run(c);
        const char* log = g_last ? Ended(c.log, c.ends) : c.log;
        if (strcmp(g_log, log)) { ++g_fails; printf("case %d%s ran\n%s\nexpected\n%s\n", i / 2, g_last ? ", last holder," : "", g_log, log); }
    }

    if (g_fails) { printf("0060eeb0 FAIL\n"); return 1; }
    printf("0060eeb0_TEST PASS\n");
    return 0;
}
