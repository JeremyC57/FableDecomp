// Shared fixture of the tests that run the object of the unit 0x005A04F7 (tc_inventory_trade.cpp, part 1). A test defines ROW and PASS, includes this file and
// gives its cases, what it sets up (Prepare) and the call (Act).
// Every call that leaves the unit goes to a stand-in, which writes its name and arguments into a log; writes into watched objects stand in the log too. Calls from one
// function of the unit to another are real. Every text and every piece of memory has to be given back once, and the reference counts of the definitions have to be the
// old ones at the end. Every case runs twice: with other holders of the definitions, and without, so that the last release ends them ("ends def5" in the log).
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
static Object* ChildOf(D parent, char* name) { int n = (int)strlen(name), k = 1; for (int i = 0; i < g_count; ++i) { Object* o = &g_objects[i]; if (o->gone || strncmp(o->name, name, n) || (o->name[n] && o->name[n] != '#') || strchr(o->name + n, '.')) continue; if (!o->from || o->from == parent) return o; ++k; } if (k > 1) sprintf(name + (n < 66 ? n : 66), "#%d", k); return 0; }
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
static void EndText(D s) { if (!g_inside && Lives((void*)s) < 0) return; int i = Lives((void*)s); if (i < 0) { CHECK(!"ends a text that is not there"); return; } g_live[i] = g_live[--g_lives]; }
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
        if ((o->size == 0x400 && (k == 0x24 || k == 0x28) && strcmp(o->name, "this")) || !strcmp(o->name, "states")) continue;   // told at the end
        Put("{%s+%x=", o->name, k); Value(*(D*)(o->at + k), 0); Put("} "); *(D*)(o->old + k) = *(D*)(o->at + k); } }
}
static bool Stack(D p) { char here; return p > (D)&here - 0x100 && p < (D)&here + 0x8000; }

struct Sig { const char* name; bool member; const char* args; char back; const char* cls; };
// The class tables. A place without a stand-in names itself (Trap).
static void* t_Def[24]; static void* t_Manager[48]; static void* t_Observer[4]; static void* t_CComponent[190]; static void* t_CList[190]; static void* t_CViewport[190]; static void* t_CWorld[14];
static void* t_HeroScreen[4]; static void* t_CTCInventoryBaseX[90]; static void* t_Sound[60];
static bool Like(const char* name, const char* whole) { int n = (int)strlen(whole); return !strncmp(name, whole, n) && (!name[n] || name[n] == '#'); }
static void** Table(const char* cls, const char* name) { if (!strcmp(cls, "CManager")) return t_Manager; if (!strcmp(cls, "CBase")) return t_HeroScreen; if (strcmp(cls, "CComponent") && strcmp(cls, "CList")) return 0; return strstr(name, "VIEWPORT") ? t_CViewport : strstr(name, "_LIST") || strstr(name, "List") || Like(name, "UI_TRADING_MENU") ? t_CList : t_CComponent; }
#define DEFTABLE t_Def

static void Special(const Sig& s, D self, D hidden, D* a);
static void Whose(const char* name, D self, bool known); static float g_shift; static bool Quiet(const char* name);                              // whose call it is, when the object is none of the test
static void Fill(Object* o, const char* name, const char* words, D* a);   // the row's own contents of a new object
static void Side(const char* name, D self, D* a);                         // what a call writes back
static void Action(D* a);
static void Held(D v);
static long Usual(const char* name, const char* words, D first);          // the number that a call gives when the case does not say one
static float g_float;
static D Do(const Sig& s, D self, D second, D* stack)
{
    int g_len0 = g_len; D regs[2]; regs[0] = self; regs[1] = second; int used = 0, wide = 0; D hidden = 0, a[14]; Look(); g_len0 = g_len; bool big = strchr("SW23LXDOZ", s.back) != 0;
    if (s.member) { if (big) hidden = *stack++; Object* o = Find(self); if (o && strcmp(o->name, "this")) Put(self == (D)o->at ? "%s." : "%s+%lx.", o->name, self - (D)o->at); else if (o && self != (D)o->at) Put("this+%lx.", self - (D)o->at); else if (!o && self && !Stack(self) && !Part(self) && (self < 0x400000 || self >= 0x2000000)) Put("a wrong object %08lx.", self);
        g_shift = 0; Whose(s.name, self, o != 0);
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
        case 'V': { long* v = *(long**)a[i]; Put("["); for (; v != ((long**)a[i])[1]; v += 2) Put(v == *(long**)a[i] ? "%ld*%ld" : " %ld*%ld", v[0], v[1]); Put("]"); break; }   // items with their numbers
        case 'B': { float* v = (float*)a[i]; Put("%g %g %g %g", v[0], v[1], v[2], v[3]); break; }
        default: Put("%ld", (long)a[i]);
        }
    }
    (void)wide; int last = g_len; Put(") ");
    bool quiet = Quiet(s.name);
    Side(s.name, self, a); D r = hidden; char full[72]; int n = last - first; if (n > 50) n = 50; memcpy(full, g_log + first, n); full[n] = 0; if (quiet) { g_len = start; g_log[g_len] = 0; }
    switch (s.back) {
    case 'v': return 0;
    case 'b': return Answer(s.name, 1) != 0;
    case 'i': return (D)(long)Answer(s.name, Usual(s.name, words, a[0]));
    case 'f': g_float = (float)Answer(s.name, 1.5); return 0;
    case 'T': return self;
    case 'S': {
        char b[80];
        Object* o = s.member ? Find(self) : 0; _snprintf(b, 79, "%.30s%s%.20s%s%.24s%s", o ? o->name : "", o ? "." : "", s.name, words[0] || full[0] ? "(" : "", words[0] ? words : full, words[0] || full[0] ? ")" : ""); b[79] = 0;
        if (!strcmp(s.name, "GetTextBySymbol")) strcpy(b, words);
        NewText(r, b); break; }
    case '2': case '3': { static float f; f = (float)Answer(s.name, 10); 
        f += g_shift;
        for (int i = 0; i < s.back - '0'; ++i) ((float*)r)[i] = f + i; break; }
    case 'D': { if (!s.args[0]) { Special(s, self, hidden, a); break; } char b[72]; long k = (long)a[0]; if (Answer("nodef", -1) == k || !k || !Answer(s.name, 1)) { *(D*)r = 0; break; } sprintf(b, "def%ld", k); Object* o = Named(b); if (!o) { int first = g_count; o = Make(b, 0x240, DEFTABLE, true); if (g_last) *(long*)(o->at + 4) = o->held = 0;   // nobody else holds what a lookup gives
        Fill(o, b, words, a); while (first < g_count) Known(&g_objects[first++]); } ++*(long*)(o->at + 4); *(D*)r = (D)o->at; break; }
    case 'p': {
        if (!Answer(s.name, 1)) return 0;
        if (!strcmp(s.name, "GetStates")) return self + 0x24;
        if (!strcmp(s.name, "GetChildren")) return self + 0xb0;
        if (words[0] && !Answer(words, 1)) return 0;
        char b[72]; if (words[0]) strncpy(b, words, 70); else {
            Object* w = s.member && !full[0] ? Find(self) : 0; if (w && strcmp(w->name, "this")) _snprintf(b, 71, "%.40s.%.28s", w->name, s.name); else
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
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; }; struct A4 { D v[4]; }; struct A5 { D v[5]; }; struct A6 { D v[6]; };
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
extern "C" void __fastcall Trap(D self, D) { Object* o = Find(self); printf("%s: a table place that has no stand-in, on %s, after %s\n", ROW, o ? o->name : "?", g_log); exit(3); }
extern "C" int Unused[1024]; int Unused[1024];
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
extern "C" D __fastcall CopyText(D self, D, A1 a) { NewText(self, Text(a.v[0])); return self; }
extern "C" void __fastcall DropText(D self, D) { EndText(self); }
extern "C" D __fastcall BitTest(D self, D, A1 a) { return ((D*)self)[a.v[0] >> 5] >> (a.v[0] & 31) & 1; }
extern "C" D __fastcall AssignText(D self, D, A1 a) { *(D*)self = *(D*)a.v[0]; return self; }
// CDefClassBase, slot 14 GetPSubDefInfo: the index of the part of that name; "part:NAME=0" says that there is none.
extern "C" D __fastcall SubDef(D self, D, A1 a) { static long info[64]; static int at; Look(); Object* o = Find(self); CHECK(o != 0); Put("%s.Part('%s') ", o ? o->name : "?", Text(a.v[0])); char b[80]; sprintf(b, "part:%.60s", Text(a.v[0])); long k = (long)Answer(b, 100 + (o ? atol(o->name + 3) : 0)); if (!k) return 0; info[at &= 63] = k; return (D)&info[at++]; }
extern "C" void __fastcall EndDef(D self, D) { Object* o = Find(self); Look(); CHECK(o && o->counted && !o->gone && !o->held && *(long*)(o->at + 4) == 0); if (!o) return; Put("ends %s ", o->name); o->gone = true; memset(o->at + 4, 0xdd, o->size - 4); Known(o); }
// The function starts on a stack full of 0x5A, in the second run of 0xC1 (as a float a number of usual size, as an address none that the program has), so that a start value that it does not write is seen.
static char* g_below;
static D Fresh(D self) { char below[0x8000]; g_below = below; memset(below, g_last ? 0xc1 : 0x5a, sizeof below); return self; }

CALL0(GetUIInventoryCategory, SIG("GetUIInventoryCategory", false, "i", 'i', ""))
CALL0(GetInventoryCategory, SIG("GetInventoryCategory", false, "i", 'i', ""))
CALL(1, GetDefGlobalIndexFromName, SIG("GetDefGlobalIndexFromName", true, "s", 'i', ""))
CALL0(Get, SIG("Get", false, "", 'p', "CGameDefinitionManager"))
CALL(3, RefreshEntriesAmountsAndAvailabilities, SIG("RefreshEntriesAmountsAndAvailabilities", true, "pp", 'O', ""))
CALL0(IsBarberShop, SIG("IsBarberShop", true, "", 'b', ""))
CALL0(IsTattooShop, SIG("IsTattooShop", true, "", 'b', ""))
CALL0(IsTitleShop, SIG("IsTitleShop", true, "", 'b', ""))
CALL0(UpdateSellActionsList, SIG("UpdateSellActionsList", true, "", 'v', ""))
CALL0(UpdateBuyActionsList, SIG("UpdateBuyActionsList", true, "", 'v', ""))
CALL0(RefreshDescriptions, SIG("RefreshDescriptions", true, "", 'v', ""))
CALL(1, AlreadyHaveSpecial, SIG("AlreadyHaveSpecial", true, "i", 'b', ""))
CALL(2, CreateComponent, SIG("CreateComponent", true, "sb", 'p', "CComponent"))
CALL0(GetInstance, SIG("GetInstance", false, "", 'p', "CManager"))
CALL(5, AddSellItemToList, SIG("AddSellItemToList", true, "iippb", 'b', ""))
CALL(2, RefreshSubtitles, SIG("RefreshSubtitles", true, "pp", 'v', ""))
CALL0(GFIntToWideString, SIG("GFIntToWideString", false, "i", 'S', ""))
CALL(2, GetTextBySymbol, SIG("GetTextBySymbol", true, "s", 'S', ""))
CALL0(IsSellable, SIG("IsSellable", false, "i", 'b', ""))
CALL0(IsWeapon, SIG("IsWeapon", false, "i", 'b', ""))
CALL(1, SellItem, SIG("SellItem", true, "i", 'v', ""))
CALL(1, SetTitle, SIG("SetTitle", true, "i", 'v', ""))
CALL(1, ApplyHairCard, SIG("ApplyHairCard", true, "p", 'v', ""))
CALL0(GetDescription, SIG("GetDescription", false, "i", 'S', ""))
CALL0(RefreshBuyPossibility, SIG("RefreshBuyPossibility", true, "", 'v', ""))
CALL(1, ApplyTattooCard, SIG("ApplyTattooCard", true, "i", 'v', ""))
CALL(2, AddMoney, SIG("AddMoney", true, "ib", 'v', ""))
CALL0(GetDefinitionManager, SIG("GetDefinitionManager", true, "", 'p', "CGameDefinitionManager"))
CALL(2, GetCurrentSellPrice, SIG("GetCurrentSellPrice", true, "ii", 'i', ""))
CALL0(GetBuildingThing, SIG("GetBuildingThing", true, "", 'p', "CThing"))
CALL0(GetHairCardDef, SIG("GetHairCardDef", false, "i", 'D', ""))
CALL0(GetTattooCardDef, SIG("GetTattooCardDef", false, "i", 'D', ""))
CALL(1, IsSpaceInInventoryForItem, SIG("IsSpaceInInventoryForItem", true, "i", 'b', ""))
CALL0(GetInventoryType, SIG("GetInventoryType", false, "i", 'i', ""))
CALL0(GetPControlledCreature, SIG("GetPControlledCreature", true, "", 'p', "CThingPlayerCreature"))
CALL0(GetMainPlayer, SIG("GetMainPlayer", true, "", 'p', "CPlayer"))
CALL(3, RefreshNameAndTitle, SIG("RefreshNameAndTitle", true, "pii", 'v', ""))
CALL(1, IsSpecialCase, SIG("IsSpecialCase", true, "i", 'b', ""))
CALL0(GetXString, SIG("GetXString", false, "", 'S', ""))
CALL(2, GetPDefFromGlobalIndex, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(2, GetPDefFromGlobalIndex_2, SIG("GetPDefFromGlobalIndex", true, "i", 'D', ""))
CALL(1, SetEvent, SIG("SetEvent", true, "i", 'v', ""))
CALL(1, ObserveEvent, SIG("ObserveEvent", true, "i", 'v', ""))
CALL(1, FindChild, SIG("FindChild", true, "t", 'p', "CComponent"))
CALL(1, FindFirstChildOfType, SIG("FindFirstChildOfType", true, "i", 'p', "CComponent"))
CALL(1, AddChildDynamically, SIG("AddChildDynamically", true, "g", 'v', ""))
CALL(2, SetDeletion, SIG("SetDeletion", true, "d", 'v', ""))
CALL(1, SetName, SIG("SetName", true, "s", 'v', ""))
CALL0(MakeUnavailableDynamically, SIG("MakeUnavailableDynamically", true, "", 'v', ""))
CALL0(MakeAvailableDynamically, SIG("MakeAvailableDynamically", true, "", 'v', ""))
CALL(1, InitialiseOffsets, SIG("InitialiseOffsets", true, "i", 'v', ""))
CALL(1, AddFakeChild, SIG("AddFakeChild", true, "p", 'v', ""))
CALL0(GetValue, SIG("GetValue", true, "", 'p', "CWideString"))
CALL(3, SetValue, SIG("SetValue", true, "sbb", 'v', ""))
CALL0(IsInventoryScreen, SIG("IsInventoryScreen", true, "", 'b', ""))
CALL(6, AddItemToInventory, SIG("AddItemToInventory", true, "iibbib", 'b', ""))
// The trees: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
static void Held(D v);
static void Set(D self, const char* text) { *(D*)self = Word(text); }
// Texts are joined, compared and copied as they are; "/" stands for the end of a line.
static void Join(D to, const char* a, const char* b) { char t[2000]; _snprintf(t, 1999, "%s%s", a, b); t[1999] = 0; NewText(to, t); }
extern "C" D __fastcall NoText(D self, D) { NewText(self, ""); return self; }
extern "C" D __fastcall JoinTexts(D to, D a, A1 b) { Join(to, Text(a), Text(b.v[0])); return to; }
extern "C" D __fastcall AddText(D self, D, A1 a) { char t[2000]; _snprintf(t, 1999, "%s%s", Text(self), Text(a.v[0])); t[1999] = 0; Set(self, t); return self; }
extern "C" D __fastcall MoveBytes(const char* first, const char* last, A1 to) { memmove((void*)to.v[0], first, last - first); return to.v[0] + (last - first); }
static D NewHead(int size) { D* h = (D*)Take(size); memset(h, 0, size); h[2] = h[3] = (D)h; return (D)h; }
extern "C" D __fastcall EndObject(D self, D, A1 a) { Look(); Object* o = Find(self); Put("%s.end(%ld) ", o ? o->name : "?", a.v[0]); return self; }
static void Held(D v) { if (!v) { Put("0"); return; } Object* o = Find(v); if (o) Put("%s", o->name); else Value(v, 1); }
extern "C" void __fastcall EndHeldOnce(D* v, D) { Look(); Put("%s let go ", Find((D)v)->name); }
extern "C" D __fastcall MakeHolder(D* p, D, A1 a) { p[0] = a.v[0]; p[1] = 0; if (a.v[0]) { D* c = (D*)operator new(12); c[0] = 1; c[1] = (D)EndHeldOnce; c[2] = a.v[0]; p[1] = (D)c; } return (D)p; }
// The maps by component: { colour, parent, left, right, component, first, second }, in the order of the addresses.
static void Put3(D set, D key, D first, D second, bool text) { D* v[40]; int n = Nodes(*(D**)set, v), i = 0; while (i < n && v[i][4] < key) ++i; CHECK(i == n || v[i][4] != key); for (int k = n; k > i; --k) v[k] = v[k - 1]; v[i] = (D*)Take(28); v[i][0] = 1; v[i][4] = key; v[i][5] = first; v[i][6] = second; if (text) NewText((D)&v[i][5], Text((D)&first)); Chain((D*)set, v, n + 1); }
static D Found(D set, D key) { D* v[40]; int n = Nodes(*(D**)set, v); for (int i = 0; i < n; ++i) if (v[i][4] == key) return (D)v[i]; return 0; }
extern "C" D __fastcall InsertPair(D self, D, A3 a) { D* p = (D*)a.v[2]; Put3(self, p[0], p[1], p[2], false); *(D*)a.v[0] = Found(self, p[0]); return a.v[0]; }
extern "C" D __fastcall InsertText(D self, D, A3 a) { D* p = (D*)a.v[2]; Put3(self, p[0], p[1], p[2], true); *(D*)a.v[0] = Found(self, p[0]); return a.v[0]; }
extern "C" D __fastcall InsertList(D self, D, A3 a) { D* p = (D*)a.v[2]; Put3(self, p[0], p[1], 0, false); *(D*)a.v[0] = Found(self, p[0]); return a.v[0]; }
extern "C" D __fastcall MakeDeletion(D* self, D) { D* h = (D*)Take(12); h[0] = h[1] = (D)h; self[0] = 0; self[1] = (D)h; return (D)self; }
extern "C" D __fastcall CopyDeletion(D* self, D, A1 a) { MakeDeletion(self, 0); self[0] = *(D*)a.v[0]; return (D)self; }
// Hooks of a test: what a new object holds, and what a call writes back or answers of its own.
#ifndef QUIET
#define QUIET ""   // the calls that a test does not log, as another test shows them
#endif
static bool Quiet(const char* name) { return strstr("GetInstance,GetMainPlayer,GetChildren," QUIET, name) != 0; }
static void Whose(const char*, D, bool) { }
// A vector of counted pointers to `n` children of a component; GetName gives their names.
static void Children(Object* o, const char* const* names, int n) { static D arrays[64][8]; static int at; static long count = 1000; D* v = arrays[at++ & 63]; for (int i = 0; i < n; ++i) { char b[72]; _snprintf(b, 71, names[i], o->name); b[71] = 0; Object* c = Named(b); if (!c) c = Make(b, 0x400, t_CComponent); v[2 * i] = (D)c->at; v[2 * i + 1] = (D)&count; } FIELD(o->at, 0xb0, D) = (D)v; FIELD(o->at, 0xb4, D) = FIELD(o->at, 0xb8, D) = (D)(v + 2 * n); }
static void Fill(Object* o, const char* name, const char*, D*)
{
    static const char* const pad[] = { "UI_TRADING_MENU_CLOTHING_ENTRY", "UI_TRADING_MENU_WEAPONS_ENTRY", "another entry", "UI_TRADING_MENU_ITEMS_ENTRY" }; static const char* const mouse[] = { "PC_TRADING_MENU_CLOTHING_ENTRY", "PC_TRADING_MENU_WEAPONS_ENTRY", "another entry", "PC_TRADING_MENU_ITEMS_ENTRY" }; static const char* const any[] = { "%.40s.a", "%.40s.b" };
    if (Like(o->name, "UI_TRADING_GOODS_LIST")) Children(o, pad, (int)Answer("children", 4)); else if (Like(o->name, "PC_TRADING_GOODS_LIST")) Children(o, mouse, (int)Answer("children", 4));
    else if (strstr(o->name, "_CLOTHING_LIST")) Children(o, any, (int)Answer("kids", 1)); else if (strstr(o->name, "_WEAPONS_LIST")) Children(o, any, (int)Answer("kids", 2)); else if (strstr(o->name, "_ITEMS_LIST")) Children(o, any, (int)Answer("kids", 1)); else if (o->size == 0x400) FIELD(o->at, 0xb0, D) = 0x20000, FIELD(o->at, 0xb4, D) = 0x20000;
    if (!strcmp(name, "GetBuildingThing")) Component(o, 83, (D)Make("shop", 0x10)->at);
    if (strstr(name, "ControlledCreature")) { Component(o, 17, (D)Make("inventory", 0x10, t_CTCInventoryBaseX)->at); Component(o, 4, (D)Make("stats", 0x100)->at); FIELD(Named("stats")->at, 0x3c, long) = (long)Answer("money", 700); Component(o, 41, (D)Make("part", 0x20)->at); FIELD(Named("part")->at, 0xc, char) = (char)Answer("usable", 1); }
    if (!strcmp(name, "GetValue")) FIELD(o->at, 0, D) = Word("Old title"); if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager; if (o->counted && Named("definitions")) FIELD(o->at, 0x1c, D) = (D)Named("definitions")->at;
    if (!strcmp(name, "GetSelectedCategory")) FIELD(o->at, 0x24, long) = 5;
}
// Every category has a number of its own, in the order of the function's questions; item 11 is of the first one, 12 of the second and so on.
static long Usual(const char* name, const char* words, D first)
{
    static const char* const all[] = { "FOOD", "MELEE_WEAPONS", "RANGED_WEAPONS", "CLOTHES_HEADWEAR", "CLOTHES_TORSO_WEAR", "CLOTHES_GLOVES", "CLOTHES_LEGWEAR", "CLOTHES_FOOTWEAR", "CLOTHES_SUITS", "GIFTS", "TROPHIES", "POTIONS" };
    if (!strcmp(name, "GetDefGlobalIndexFromName") && !strncmp(words, "INVENTORY_CATEGORY_", 19)) for (int i = 0; i < 12; ++i) if (!strcmp(words + 19, all[i])) return i + 1;
    return !strcmp(name, "GetInventoryCategory") ? (long)first - 10 : !strcmp(name, "GetUIInventoryCategory") ? (long)first % 6 : !strcmp(name, "GetInventoryType") ? 17 : 7;
}
// Items by number: "56" stands for item 15, 100 of it, and item 16, 101 of it; "0" for item 10, none of it; "9" for item 19, one of it.
static void Pairs(D to, const char* list) { D* v = (D*)to; CHECK(v[0] == 0); long n = (long)strlen(list); long* p = n ? (long*)Take(8 * n) : 0; for (long i = 0; i < n; ++i) { p[2 * i] = 10 + (list[i] - '0'); p[2 * i + 1] = list[i] == '0' ? 0 : list[i] == '9' ? 1 : 100 + i; } v[0] = (D)p; v[1] = v[2] = (D)(p + 2 * n); }
static const char* const g_items[] = { "", "1", "142414", "123", "1234", "987654321", "01358", "2230441", "95" };
static void Side(const char* name, D, D* a) { if (!strcmp(name, "GetAllItems")) Pairs(a[0], g_items[(int)Answer("items", 2)]); }
static void Special(const Sig& s, D, D hidden, D*)
{
    if (!strncmp(s.name, "RefreshEntriesAmounts", 21)) { ((D*)hidden)[0] = ((D*)hidden)[1] = 0; return; }
    if (!strcmp(s.name, "GetStockList")) {   // "1230": two of item 11, none of item 13; "/" stands for -1
        *(D*)hidden = NewHead(24); ((D*)hidden)[1] = 0; static const char* const stock[] = { "", "12305062", "11", "1122334054607183", "1/71", "1070" }; for (const char* c = stock[(int)Answer("stock", 1)]; *c; c += 2) Put3(hidden, 10 + (c[0] - '0'), c[1] - '0', 0, false); return; }
    if (!strcmp(s.name, "GetWantedItemsList")) { const char* list = g_items[(int)Answer("wanted", 2)]; int n = (int)strlen(list); long* p = n ? (long*)Take(4 * n) : 0; for (int i = 0; i < n; ++i) p[i] = 10 + (list[i] - '0'); ((D*)hidden)[0] = (D)p; ((D*)hidden)[1] = ((D*)hidden)[2] = (D)(p + n); return; }
    printf("no answer for %s\n", s.name); exit(4);
}
// The branch of the menu for the mouse: three kinds, two branches of each.
extern "C" D __fastcall GetMenuBranchFromDefIndexPC(D, D, A3 a) { Look(); long k = (long)a.v[0]; Put("branch(%ld,", k); Value(a.v[1], 0); Put(",out) "); *(long*)a.v[2] = k % 3; char b[40]; sprintf(b, "branch %ld%c", k % 3, k & 1 ? 'a' : 'b'); Object* o = Named(b); if (!o) { o = Make(b, 0x400, t_CComponent); Known(o); } return (D)o->at; }
extern "C" D __fastcall GetTypeFromDefIndexPC(D, D, A1 a) { Look(); Put("type(%ld) ", (long)a.v[0]); return Answer("type", 0) ? 3 : a.v[0] % 3; }
extern "C" D __fastcall GetNameOf(D self, D, A1 to) { Look(); Object* o = Find(self); CHECK(o != 0); if (!o) return 0; Put("%s.GetName() ", o->name); NewText(to.v[0], o->name); return to.v[0]; }
// The trees: every key is there once; erase(first, last) takes the nodes from first up to last.
extern "C" D __fastcall InsertNumber(D self, D, A3 a) { D* p = (D*)a.v[2]; Put3(self, p[0], p[1], 0, false); *(D*)a.v[0] = Found(self, p[0]); return a.v[0]; }
extern "C" D __fastcall InsertPairAt(D self, D, A5 a) { D* p = (D*)a.v[3]; Put3(self, p[0], p[1], p[2], false); *(D*)a.v[0] = Found(self, p[0]); return a.v[0]; }
extern "C" void __fastcall EraseNodes(D self, D, A2 a) { D* v[40]; int n = Nodes(*(D**)self, v), i = 0, k = 0; D* w[40]; bool in = false; for (; i < n; ++i) { if ((D)v[i] == a.v[1]) in = false; if ((D)v[i] == a.v[0]) in = true; if (in) Give(v[i]); else w[k++] = v[i]; } Chain((D*)self, w, k); }
CALL(5, AddBuyItemToList, SIG("AddBuyItemToList", true, "iippb", 'b', ""))
CALL(6, AddBuyItemToListPC, SIG("AddBuyItemToListPC", true, "piippb", 'b', ""))
CALL(6, AddSellItemToListPC, SIG("AddSellItemToListPC", true, "piippb", 'b', ""))
CALL(3, AddWantedItemToList, SIG("AddWantedItemToList", true, "ipp", 'v', ""))
CALL(4, AddWantedItemToListPC, SIG("AddWantedItemToListPC", true, "pipp", 'v', ""))
CALL(3, AddItem, SIG("AddItem", true, "pbi", 'b', ""))
CALL(4, AddItem_2, SIG("AddItem", true, "ibii", 'b', ""))
CALL(1, AttachToFrame, SIG("AttachToFrame", true, "p", 'v', ""))
CALL(1, BuyItem, SIG("BuyItem", true, "i", 'v', ""))
CALL0(ConstructActualSpecialInventoryPC, SIG("ConstructActualSpecialInventoryPC", true, "", 'v', ""))
CALL(2, ConstructSpecialShopListPC, SIG("ConstructSpecialShopListPC", true, "Vs", 'p', "CComponent"))
CALL(2, ConstructSubtitles, SIG("ConstructSubtitles", true, "pp", 'v', ""))
CALL(3, ConstructSubtitlesPC, SIG("ConstructSubtitlesPC", true, "ppp", 'v', ""))
CALL0(DeleteComponents, SIG("DeleteComponents", true, "", 'v', ""))
CALL(1, EntryExists, SIG("EntryExists", true, "i", 'b', ""))
CALL(1, GetAllItems, SIG("GetAllItems", true, "V", 'v', ""))
CALL(1, GetCategoryWithIndex, SIG("GetCategoryWithIndex", true, "i", 'p', "CCategory"))
CALL(2, GetCurrentBuyPrice, SIG("GetCurrentBuyPrice", true, "ii", 'i', ""))
CALL(2, GetGlobalIndexFromClassIndex, SIG("GetGlobalIndexFromClassIndex", true, "si", 'i', ""))
CALL0(GetHighlightedItem, SIG("GetHighlightedItem", true, "", 'i', ""))
CALL(1, GetItemInSlotWithIndex, SIG("GetItemInSlotWithIndex", true, "i", 'i', ""))
CALL(1, GetMaxStock, SIG("GetMaxStock", true, "i", 'i', ""))
CALL0(GetName, SIG("GetName", true, "", 'i', ""))
CALL(3, GetPTextEntry, SIG("GetPTextEntry", true, "ib", 'D', ""))
CALL0(GetSelectedCategory, SIG("GetSelectedCategory", true, "", 'p', "CCategory"))
CALL(1, GetStockList, SIG("GetStockList", true, "", 'O', ""))
CALL(1, GetWantedItemsList, SIG("GetWantedItemsList", true, "", 'O', ""))
CALL(1, GetText, SIG("GetText", true, "", 'S', ""))
CALL(1, GetTextInfo, SIG("GetTextInfo", true, "i", 'p', "CDataBankTextEntry"))
CALL0(InitialiseSellableItems, SIG("InitialiseSellableItems", true, "", 'v', ""))
CALL0(IsBuyable, SIG("IsBuyable", false, "i", 'b', ""))
CALL0(IsInvalidCustomTattoo, SIG("IsInvalidCustomTattoo", true, "", 'b', ""))
CALL(2, IsItemAffordable, SIG("IsItemAffordable", true, "ii", 'b', ""))
CALL(1, IsValidStockItem, SIG("IsValidStockItem", true, "i", 'b', ""))
CALL0(PeekPControlledCreature, SIG("PeekPControlledCreature", true, "", 'p', "CThingPlayerCreature"))
CALL(3, RefreshEntriesAmountsAndAvailabilitiesPC, SIG("RefreshEntriesAmountsAndAvailabilitiesPC", true, "pp", 'O', ""))
CALL(1, RemoveAllItemsFromCategory, SIG("RemoveAllItemsFromCategory", true, "i", 'v', ""))
CALL(2, RemoveItem, SIG("RemoveItem", true, "ii", 'v', ""))
CALL(1, ResetInventoryAnim, SIG("ResetInventoryAnim", true, "i", 'v', ""))
CALL(1, SetNumberOfSelectedItemOwned, SIG("SetNumberOfSelectedItemOwned", true, "i", 'v', ""))
CALL0(OnOpenMenus, SIG("OnOpenMenus", false, "", 'v', ""))
CALL0(GetPlayer, SIG("GetPlayer", true, "", 'p', "CPlayer"))
CALL0(GetPHeroInfoScreensManager, SIG("GetPHeroInfoScreensManager", true, "", 'p', "CManagerOfScreens"))
CALL0(GetCurrentScreen, SIG("GetCurrentScreen", true, "", 'p', "CBase"))
CALL(1, SelectScreenOfType, SIG("SelectScreenOfType", true, "i", 'v', ""))
CALL0(OpenInventory, SIG("CTCInventoryBase::OpenInventory", true, "", 'v', ""))
CALL(1, SetInventoryAnimRenderBox, SIG("SetInventoryAnimRenderBox", true, "B", 'v', ""))
CALL(2, ConstructSpecialShopList, SIG("ConstructSpecialShopList", true, "Vs", 'p', "CComponent"))
// Places in class tables.
CALL(1, Enable3DSceneRendering, SIG("Enable3DSceneRendering", true, "b", 'v', ""))
CALL(1, SetPlayerThing, SIG("SetPlayerThing", true, "p", 'v', ""))
CALL0(GetScreenType, SIG("GetScreenType", true, "", 'i', ""))
CALL0(Initialise, SIG("Initialise", true, "", 'v', ""))
CALL(1, ChangeState, SIG("ChangeState", true, "i", 'v', ""))
CALL0(GetChildren, SIG("GetChildren", true, "", 'p', ""))
CALL(1, AddChild, SIG("AddChild", true, "g", 'v', ""))
CALL(1, AddPositionChild, SIG("AddPositionChild", true, "p", 'v', ""))
CALL(1, AddNonScrollingChild, SIG("AddNonScrollingChild", true, "g", 'v', ""))
CALL(1, AddNonScrollingChildDynamically, SIG("AddNonScrollingChildDynamically", true, "g", 'v', ""))
CALL(1, SetDefaultChild, SIG("SetDefaultChild", true, "i", 'v', ""))
CALL(3, SetGainFader, SIG("SetGainFader", true, "iff", 'v', ""))
CALL0(ClearActionParams, SIG("ClearActionParams", true, "", 'v', ""))
CALL(1, SetInventoryTrade, SIG("SetInventoryTrade", true, "p", 'v', ""))
CALL0(GetIsEnabled, SIG("GetIsEnabled", true, "", 'b', ""))
CALL0(GetInventoryShoppingValidity, SIG("GetInventoryShoppingValidity", true, "", 'b', ""))
CALL0(AddCloseInventoryEvent, SIG("AddCloseInventoryEvent", true, "", 'v', ""))
CALL(2, RemoveItemFromInventory, SIG("RemoveItemFromInventory", true, "ii", 'v', ""))
template<int N> struct TrapAt { static void __fastcall Hit(D self, D) { Object* o = Find(self); printf("%s: place %d of a class table has no stand-in, on %s, after %s\n", ROW, N, o ? o->name : "?", g_log + (g_len > 600 ? g_len - 600 : 0)); exit(3); } };
template<int N> struct Traps { static void Set(void** t, int n) { Traps<N - 1>::Set(t, n); if (N - 1 < n) t[N - 1] = (void*)&TrapAt<N - 1>::Hit; } };
template<> struct Traps<0> { static void Set(void**, int) { } };
static void* t_Second[8]; static void* t_Engine[80];   // the second base of the screen, and the 3D engine
static void Tables()
{
    Traps<190>::Set(t_CComponent, 190); Traps<24>::Set(t_Def, 24); Traps<60>::Set(t_Manager, 48); Traps<4>::Set(t_Observer, 4); Traps<60>::Set(t_Sound, 60); Traps<100>::Set(t_CTCInventoryBaseX, 90); Traps<8>::Set(t_Second, 8); Traps<80>::Set(t_Engine, 80); Traps<4>::Set(t_HeroScreen, 4); void** c = t_CComponent; t_Second[3] = (void*)IsInventoryScreen; t_Engine[76] = (void*)Enable3DSceneRendering; t_HeroScreen[2] = (void*)GetScreenType; t_Manager[26] = (void*)SetPlayerThing;
    t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef; t_Observer[3] = (void*)ObserveEvent; t_Manager[0] = (void*)SetEvent; t_Manager[23] = (void*)SetInventoryTrade; t_Manager[29] = (void*)ClearActionParams; t_Sound[46] = (void*)SetGainFader;
    c[0] = (void*)EndObject; c[3] = (void*)FindChild; c[9] = (void*)FindFirstChildOfType; c[43] = (void*)Initialise; c[48] = (void*)ChangeState; c[53] = (void*)GetChildren; c[59] = (void*)AddChild; c[60] = (void*)AddChildDynamically; c[62] = (void*)SetDeletion; c[83] = (void*)SetName; c[84] = (void*)GetNameOf; c[93] = (void*)MakeUnavailableDynamically; c[95] = (void*)MakeAvailableDynamically; c[124] = (void*)AddPositionChild;
    memcpy(t_CList, c, sizeof t_CList); memcpy(t_CViewport, c, sizeof t_CViewport); c[142] = (void*)GetValue; c[144] = (void*)SetValue; t_CList[145] = (void*)AddNonScrollingChild; t_CList[146] = (void*)AddNonScrollingChildDynamically; t_CList[156] = (void*)InitialiseOffsets; t_CList[158] = (void*)SetDefaultChild; t_CViewport[142] = (void*)AddFakeChild;
    t_CTCInventoryBaseX[79] = (void*)RemoveItemFromInventory; t_CTCInventoryBaseX[81] = (void*)AddItemToInventory;
}
extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16]; extern "C" long g_Categories[6]; long g_Categories[6] = { 11, 0, 12, 1, 5, 99 };   // two, and a third one that nobody may read
extern "C" D g_Sound; D g_Sound; extern "C" D g_Nothing[4]; D g_Nothing[4];
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_PMainGameComponent")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?g_TradeTypeCategories@@3PAUCTradeTypeCategory@@A=_g_Categories")
#pragma comment(linker, "/alternatename:?RemoveAllItemsFromCategory@CTCInventoryTrade@@QAEXW4EInventoryCategoryIdentifier@NInventory@@@Z=@RemoveAllItemsFromCategory@12")
#pragma comment(linker, "/alternatename:?GetUIInventoryCategory@CTCInventoryItem@@SI?AW4EUIInventoryCategory@@J@Z=@GetUIInventoryCategory@8")
#pragma comment(linker, "/alternatename:?GetInventoryCategory@CTCInventoryItem@@SIJJ@Z=@GetInventoryCategory@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetDefGlobalIndexFromName@12")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Get@8")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@NoText@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:?AddItem@CCategory@NInventory@@QAE_NJ_NJJ@Z=@AddItem_2@24")
#pragma comment(linker, "/alternatename:?GetCategoryWithIndex@CTCInventoryBase@NInventory@@QAEPAVCCategory@2@J@Z=@GetCategoryWithIndex@12")
#pragma comment(linker, "/alternatename:?AddItem@CCategory@NInventory@@QAE_NAAVCThing@@_NJ@Z=@AddItem@20")
#pragma comment(linker, "/alternatename:?RemoveItem@CCategory@NInventory@@QAEXJJ@Z=@RemoveItem@16")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_Nothing")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@2@@Z=@InsertPair@20")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@PAVCList@2@@2@@Z=@InsertList@20")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@2@U32@ABU?$pair@$$CBJJ@2@@Z=@InsertNumber@20")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@2@@Z=@InsertText@20")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@J@std@@@2@@2@U32@ABU?$pair@QAVCComponent@NUISystem@@J@2@@Z=@InsertNumber@20")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex_2@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@2@0@Z=@InsertPairAt@28")
#pragma comment(linker, "/alternatename:?GetWantedItemsList@CTCShop@@QBE?AV?$vector@JV?$allocator@J@std@@@std@@XZ=@GetWantedItemsList@12")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:?AlreadyHaveSpecial@CTCInventoryTrade@@AAE_NJ@Z=@AlreadyHaveSpecial@12")
#pragma comment(linker, "/alternatename:?IsSpecialCase@CTCInventoryTrade@@QAE_NJ@Z=@IsSpecialCase@12")
#pragma comment(linker, "/alternatename:?IsSpaceInInventoryForItem@CTCInventoryBase@NInventory@@QBE_NJ@Z=@IsSpaceInInventoryForItem@12")
#pragma comment(linker, "/alternatename:?IsItemAffordable@CTCInventoryTrade@@QAE_NJJ@Z=@IsItemAffordable@16")
#pragma comment(linker, "/alternatename:?GetInventoryType@CTCInventoryItem@@SI?AW4ETCInterfaceType@@J@Z=@GetInventoryType@8")
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@PeekPControlledCreature@8")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@GetMainPlayer@8")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@AddText@12")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@GFIntToWideString@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@JoinTexts@12")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetTextBySymbol@16")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@GetXString@8")
#pragma comment(linker, "/alternatename:?GetTypeFromDefIndexPC@CTCInventoryTrade@@AAE?AW4EItem_Menu_Type@1@J@Z=@GetTypeFromDefIndexPC@12")
#pragma comment(linker, "/alternatename:?IsValidStockItem@CTCShop@@QBE_NJ@Z=@IsValidStockItem@12")
#pragma comment(linker, "/alternatename:?GetBuildingThing@CTCInventoryBase@NInventory@@QBEPAVCThing@@XZ=@GetBuildingThing@8")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@CreateComponent@16")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetInstance@8")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@2@0@Z=@EraseNodes@16")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@2@0@Z=@EraseNodes@16")
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@MoveBytes@12")
#pragma comment(linker, "/alternatename:?GetText@CTextEntry@NGameText@@QBE?AVCWideString@@XZ=@GetText@12")
#pragma comment(linker, "/alternatename:?GetPTextEntry@CDataBank@NGameText@@QBE?AV?$CIVCountedPointer@$$CBVCTextEntry@NGameText@@@@K_N@Z=@GetPTextEntry@20")
#pragma comment(linker, "/alternatename:?GetTextInfo@CDataBank@NGameText@@QBEPBVCDataBankTextEntry@2@K@Z=@GetTextInfo@12")
#pragma comment(linker, "/alternatename:?EntryExists@CBankFile@@QBE_NK@Z=@EntryExists@12")
#pragma comment(linker, "/alternatename:?GetName@CTCShop@@QBEKXZ=@GetName@8")
#pragma comment(linker, "/alternatename:?AddWantedItemToList@CTCInventoryTrade@@QAEXJPAVCList@NUISystem@@PAVCViewport@3@@Z=@AddWantedItemToList@20")
#pragma comment(linker, "/alternatename:?AddBuyItemToList@CTCInventoryTrade@@QAE_NJJPAVCList@NUISystem@@PAVCViewport@3@_N@Z=@AddBuyItemToList@28")
#pragma comment(linker, "/alternatename:?ConstructSubtitles@CTCInventoryTrade@@AAEXPAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@@Z=@ConstructSubtitles@16")
#pragma comment(linker, "/alternatename:?AddSellItemToList@CTCInventoryTrade@@QAE_NJJPAVCList@NUISystem@@PAVCViewport@3@_N@Z=@AddSellItemToList@28")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@GetGlobalIndexFromClassIndex@16")
#pragma comment(linker, "/alternatename:?IsBuyable@CTCInventoryItem@@SI_NJ@Z=@IsBuyable@8")
#pragma comment(linker, "/alternatename:?GetMaxStock@CTCShop@@QBEJJ@Z=@GetMaxStock@12")
#pragma comment(linker, "/alternatename:?IsTitleShop@CTCShop@@QBE_NXZ=@IsTitleShop@8")
#pragma comment(linker, "/alternatename:?IsBarberShop@CTCShop@@QBE_NXZ=@IsBarberShop@8")
#pragma comment(linker, "/alternatename:?GetHairCardDef@CTCInventoryItem@@SI?AV?$CDefPointer@$$CBVCHairCardDef@@@@J@Z=@GetHairCardDef@8")
#pragma comment(linker, "/alternatename:?IsTattooShop@CTCShop@@QBE_NXZ=@IsTattooShop@8")
#pragma comment(linker, "/alternatename:?GetTattooCardDef@CTCInventoryItem@@SI?AV?$CDefPointer@$$CBVCTattooDef@@@@J@Z=@GetTattooCardDef@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefinitionManager@8")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@GetAllItems@12")
#pragma comment(linker, "/alternatename:?GetStockList@CTCShop@@QBE?BV?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@XZ=@GetStockList@12")
#pragma comment(linker, "/alternatename:?SetNumberOfSelectedItemOwned@CTCInventoryBase@NInventory@@IAEXJ@Z=@SetNumberOfSelectedItemOwned@12")
#pragma comment(linker, "/alternatename:?ResetInventoryAnim@CTCInventoryBase@NInventory@@QAEXJ@Z=@ResetInventoryAnim@12")
#pragma comment(linker, "/alternatename:?GetHighlightedItem@CTCInventoryBase@NInventory@@IBEJXZ=@GetHighlightedItem@8")
#pragma comment(linker, "/alternatename:?InitialiseSellableItems@CTCInventoryTrade@@QAEXXZ=@InitialiseSellableItems@8")
#pragma comment(linker, "/alternatename:?AddMoney@CTCHeroStats@@QAEXJ_N@Z=@AddMoney@16")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetPControlledCreature@8")
#pragma comment(linker, "/alternatename:?BuyItem@CTCShop@@QAEXJ@Z=@BuyItem@12")
#pragma comment(linker, "/alternatename:?GetCurrentBuyPrice@CTCShop@@QBEJJJ@Z=@GetCurrentBuyPrice@16")
#pragma comment(linker, "/alternatename:?GetItemInSlotWithIndex@CCategory@NInventory@@QBEJJ@Z=@GetItemInSlotWithIndex@12")
#pragma comment(linker, "/alternatename:?GetSelectedCategory@CTCInventoryBase@NInventory@@QAEPAVCCategory@2@XZ=@GetSelectedCategory@8")
#pragma comment(linker, "/alternatename:?SellItem@CTCShop@@QAEXJ@Z=@SellItem@12")
#pragma comment(linker, "/alternatename:?GetCurrentSellPrice@CTCShop@@QBEJJJ@Z=@GetCurrentSellPrice@16")
#pragma comment(linker, "/alternatename:?RefreshEntriesAmountsAndAvailabilities@CTCInventoryTrade@@AAE?AU?$pair@KK@std@@PAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@3@@Z=@RefreshEntriesAmountsAndAvailabilities@20")
#pragma comment(linker, "/alternatename:?UpdateSellActionsList@CTCInventoryTrade@@AAEXXZ=@UpdateSellActionsList@8")
#pragma comment(linker, "/alternatename:?UpdateBuyActionsList@CTCInventoryTrade@@AAEXXZ=@UpdateBuyActionsList@8")
#pragma comment(linker, "/alternatename:?RefreshDescriptions@CTCInventoryTrade@@QAEXXZ=@RefreshDescriptions@8")
#pragma comment(linker, "/alternatename:?RefreshSubtitles@CTCInventoryTrade@@AAEXPAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@@Z=@RefreshSubtitles@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@NoText@8")
#pragma comment(linker, "/alternatename:?IsSellable@CTCInventoryItem@@SI_NJ@Z=@IsSellable@8")
#pragma comment(linker, "/alternatename:?IsWeapon@CTCInventoryItem@@SI_NJ@Z=@IsWeapon@8")
#pragma comment(linker, "/alternatename:?SetTitle@CTCHero@@QAEXJ@Z=@SetTitle@12")
#pragma comment(linker, "/alternatename:?ApplyHairCard@CTCInventoryTrade@@QAEXABVCHairCardDef@@@Z=@ApplyHairCard@12")
#pragma comment(linker, "/alternatename:?GetDescription@CTCInventoryItem@@SI?AVCWideString@@J@Z=@GetDescription@8")
#pragma comment(linker, "/alternatename:?RefreshBuyPossibility@CTCInventoryTrade@@AAEXXZ=@RefreshBuyPossibility@8")
#pragma comment(linker, "/alternatename:?ApplyTattooCard@CTCInventoryTrade@@QAEXJ@Z=@ApplyTattooCard@12")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@8")
#pragma comment(linker, "/alternatename:?RefreshNameAndTitle@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@JJ@Z=@RefreshNameAndTitle@20")
#pragma comment(linker, "/alternatename:?RefreshEntriesAmountsAndAvailabilitiesPC@CTCInventoryTrade@@AAE?AU?$pair@KK@std@@PAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@3@@Z=@RefreshEntriesAmountsAndAvailabilitiesPC@20")
#pragma comment(linker, "/alternatename:?ConstructSubtitlesPC@CTCInventoryTrade@@AAEXPAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@0@Z=@ConstructSubtitlesPC@20")
#pragma comment(linker, "/alternatename:?AddBuyItemToListPC@CTCInventoryTrade@@QAE_NPAVCComponent@NUISystem@@JJPAVCList@3@PAVCViewport@3@_N@Z=@AddBuyItemToListPC@32")
#pragma comment(linker, "/alternatename:?GetMenuBranchFromDefIndexPC@CTCInventoryTrade@@AAEPAVCComponent@NUISystem@@JPAV23@AAW4EItem_Menu_Type@1@@Z=@GetMenuBranchFromDefIndexPC@20")
#pragma comment(linker, "/alternatename:?AttachToFrame@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@@Z=@AttachToFrame@12")
#pragma comment(linker, "/alternatename:?AddSellItemToListPC@CTCInventoryTrade@@QAE_NPAVCComponent@NUISystem@@JJPAVCList@3@PAVCViewport@3@_N@Z=@AddSellItemToListPC@32")
#pragma comment(linker, "/alternatename:?AddWantedItemToListPC@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@JPAVCList@3@PAVCViewport@3@@Z=@AddWantedItemToListPC@24")
#pragma comment(linker, "/alternatename:?ConstructSpecialShopListPC@CTCInventoryTrade@@QAEPAVCComponent@NUISystem@@ABV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@AAVCCharString@@@Z=@ConstructSpecialShopListPC@16")
#pragma comment(linker, "/alternatename:?IsInvalidCustomTattoo@CTattooDef@@QBE_NXZ=@IsInvalidCustomTattoo@8")
#pragma comment(linker, "/alternatename:?PSoundManager@@3PAVCASoundManager@@A=_g_Sound")
#pragma comment(linker, "/alternatename:?ConstructSpecialShopList@CTCInventoryTrade@@QAEPAVCComponent@NUISystem@@ABV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@AAVCCharString@@@Z=@ConstructSpecialShopList@16")
#pragma comment(linker, "/alternatename:?SetInventoryAnimRenderBox@CTCInventoryBase@NInventory@@QAEXABVC2DBoxF@@@Z=@SetInventoryAnimRenderBox@12")
#pragma comment(linker, "/alternatename:?OpenInventory@CTCInventoryBase@NInventory@@UAEXXZ=@OpenInventory@8")
#pragma comment(linker, "/alternatename:?SelectScreenOfType@CManager@NHeroInformationScreens@@QAEXW4EScreenType@2@@Z=@SelectScreenOfType@12")
#pragma comment(linker, "/alternatename:?GetCurrentScreen@CManager@NHeroInformationScreens@@QAEPBVCBase@2@XZ=@GetCurrentScreen@8")
#pragma comment(linker, "/alternatename:?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ=@GetPHeroInfoScreensManager@8")
#pragma comment(linker, "/alternatename:?GetPlayer@CThing@@QAEAAVCPlayer@@XZ=@GetPlayer@8")
#pragma comment(linker, "/alternatename:?OnOpenMenus@CManager@NUISystem@@SIXXZ=@OnOpenMenus@8")
#pragma comment(linker, "/alternatename:?ConstructActualSpecialInventoryPC@CTCInventoryTrade@@AAEXXZ=@ConstructActualSpecialInventoryPC@8")
#pragma comment(linker, "/alternatename:?DeleteComponents@CTCInventoryTrade@@QAEXXZ=@DeleteComponents@8")
struct Case { const char* answers; const char* log; const char* ends; };   // the log with other holders of the definitions; and what is ended without them: the place in that log and the name
static void Prepare(D self); static D Act(D self); static void After(D self);
static long A_(const char* name, long usual) { return (long)Answer(name, usual); }
// The maps of the screen: key, and the two words of a pair, a text with a number, or one word.
static void Told(D self, int at, const char* name, int kind) { D* v[40]; int n = Nodes(*(D**)(self + at), v); CHECK(((long*)(self + at))[1] == n); if (n) Put("%s:", name); for (int i = 0; i < n; ++i) { Put(" "); if (Find(v[i][4])) Value(v[i][4], 0); else Put("%ld", (long)v[i][4]); if (kind == 0) Put("=%ld*%ld", v[i][5], v[i][6]); else if (kind == 1) { Put("='%s'*%ld", Text((D)&v[i][5]), v[i][6]); EndText((D)&v[i][5]); } else { Put("="); Value(v[i][5], 0); } Give(v[i]); } if (n) Put("; "); Give(*(void**)(self + at)); FIELD(self, at, D) = FIELD(self, at + 4, D) = 0; }
static const struct { int at; const char* name; int kind; } g_maps[] = { { 0x144, "to buy", 0 }, { 0x150, "to sell", 0 }, { 0x180, "sell lists", 2 }, { 0x18c, "buy lists", 2 }, { 0x198, "wanted lists", 2 }, { 0x1a4, "special", 2 }, { 0x1b0, "buyable", 1 }, { 0x1bc, "sellable", 1 }, { 0x1c8, "wanted", 1 }, { 0x200, "buy entries", 2 }, { 0x20c, "sell entries", 2 } };
static void* t_Trade[90];
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); int i;
    D self = (D)Make("this", 0x400, t_Trade)->at; Object* game = Make("game", 0x60); g_PMainGameComponent[0] = (D)game->at; FIELD(game->at, 0x14, D) = (D)Make("texts", 0x10)->at; FIELD(game->at, 0x1c, D) = (D)Make("players", 0x10)->at; Make("definitions", 0x10); g_Sound = A_("sound", 1) ? (D)Make("sound", 0x10, t_Sound)->at : 0;
    for (i = 0; i < 11; ++i) { FIELD(self, g_maps[i].at, D) = NewHead(28); if (A_("old", 1)) { Object* o = Named("old entry"); if (!o) o = Make("old entry", 0x400, t_CComponent); Put3(self + g_maps[i].at, (D)o->at, g_maps[i].kind == 2 ? (D)o->at : g_maps[i].kind == 1 ? Word("Old") : 55, g_maps[i].kind == 2 ? 0 : 6, g_maps[i].kind == 1); } }   // what was there before
    g_inside = true; NewList(self + 0x140, ""); g_inside = false; for (i = 0x1d4; i < 0x1fc; i += 4) FIELD(self, i, long) = 1000 + i; FIELD(self, 0x168, long) = 88;
    Object* hero = Make("hero", 0x100); FIELD(self, 4, D) = (D)hero->at; FIELD(self, 0x130, D) = (D)t_Second; g_Nothing[0] = (D)Make("player gui", 0x10)->at; Object* look = Make("definition of the screen", 0x100, 0, true); FIELD(self, 0x68, D) = (D)look->at; for (i = 0; i < 4; ++i) FIELD(look->at, 0xa4 + 4 * i, float) = i + 0.5f;
    { Object* display = Make("display", 0x40); FIELD(game->at, 0x28, D) = (D)display->at; FIELD(display->at, 0x2c, D) = (D)Make("engine", 0x10, t_Engine)->at; } Prepare(self);
    for (i = 0; i < g_count; ++i) Known(&g_objects[i]);
    g_inside = true; D r = Act(Fresh(self)); g_inside = false; Look(); After(r);
    for (i = 0; i < 11; ++i) Told(self, g_maps[i].at, g_maps[i].name, g_maps[i].kind); { D* v = (D*)(self + 0xc); if (v[0] != v[1]) Put("open:"); for (D* e = (D*)v[0]; e < (D*)v[1]; ++e) { Put(" "); Value(*e, 0); } if (Part(v[0])) Give((void*)v[0]); } { D* h = *(D**)(self + 0x140); RingIsWhole(h); if ((D*)h[0] != h) Put(" not in stock:"); for (D* n = (D*)h[0]; n != h; ) { D* k = n; Put(" %ld", (long)n[2]); n = (D*)n[0]; Give(k); } Give(h); } Known(Named("this"));
    CHECK(g_lives == 0); CHECK(TextsAreWhole()); CHECK(!memcmp(g_pairs, g_pairsWere, sizeof g_pairs)); for (i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (i = 0; i < g_count; ++i) if (g_objects[i].counted && !g_objects[i].gone && *(long*)(g_objects[i].at + 4) != g_objects[i].held) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
// What the start-up functions of the unit made before main: the fourteen names.
static const char* g_started;
static int Cases(const Case* cases, int n)
{
    setvbuf(stdout, 0, _IONBF, 0); Tables(); memcpy(t_Trade, t_CTCInventoryBaseX, sizeof t_Trade); t_Trade[48] = (void*)GetInventoryShoppingValidity; t_Trade[32] = (void*)AddCloseInventoryEvent; t_Trade[75] = (void*)GetIsEnabled;
    for (int i = 0; i < n; ++i) {
        static char first[60000]; g_last = false; Run(cases[i]); strcpy(first, g_log); if (strcmp(g_log, cases[i].log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, g_log, cases[i].log); }
        g_last = true; Run(cases[i]); if (strcmp(g_log, Ended(cases[i].log, cases[i].ends))) { ++g_fails; printf("case %d without other holders ran\n%s\n", i, g_log); }
    }
    if (g_fails) { printf("%s FAIL\n", ROW); return 1; } printf("%s\n", PASS); return 0;
}
#define CASES int main() { return Cases(g_cases, sizeof g_cases / sizeof *g_cases); }
