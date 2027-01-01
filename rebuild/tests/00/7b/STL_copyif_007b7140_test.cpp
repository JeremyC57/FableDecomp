// Behaviour test for 0x007B7140, std::copy_if over the markers of a list: the crate stacks of one type go to the end of the vector, every one a pointer of its own that the thing counts; the vector grows. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// CIntelligentPointer: +0 class table, +4 control block (item, count of pointers). The stand-ins below count like 0x00A01B10 .. 0x00A01C10 of Fable.exe.
struct Control { void* Item; int Count; }; struct Pointer { void** Table; Control* Block; };
static Control g_controls[8]; static Control* const DEAD = (Control*)0xDEAD0001;
static void* ItemOf(int k) { return k < 0 ? 0 : &g_controls[k]; }
static void Release(Pointer* p) { CHECK(p->Block != DEAD); if (p->Block && p->Block != DEAD) { CHECK(p->Block->Count > 0); --p->Block->Count; } }
extern "C" void* __fastcall PointerCtor(Pointer* p) { p->Block = 0; return p; }
extern "C" void* __fastcall PointerGet(const Pointer* p) { CHECK(p->Block != DEAD); return p->Block && p->Block != DEAD ? p->Block->Item : 0; }
extern "C" void __fastcall PointerSet(Pointer* p, void*, void* item) { Release(p); p->Block = 0; for (int k = 0; item && k < 8; ++k) if (g_controls[k].Item == item) p->Block = &g_controls[k]; CHECK(!item || p->Block); if (p->Block) ++p->Block->Count; }
extern "C" void __fastcall PointerDtor(Pointer* p) { Release(p); p->Block = DEAD; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PointerGet@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@PointerSet@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
static void Fresh() { for (int k = 0; k < 8; ++k) { g_controls[k].Item = &g_controls[k]; g_controls[k].Count = 0; } }
static void* g_plain_table[4]; extern "C" void __fastcall PlainDelete(Pointer* p, void*, int flags) { CHECK(!(flags & 1)); PointerDtor(p); }
static void Make(Pointer* p, int k) { g_plain_table[0] = (void*)PlainDelete; p->Table = g_plain_table; p->Block = (Control*)ItemOf(k); if (p->Block) ++p->Block->Count; }
typedef void (__fastcall *Delete)(Pointer*, void*, int);
static void Destroy(Pointer* p) { ((Delete)p->Table[0])(p, 0, 0); }        // through the class table that the function under test has set
static bool Holds(const Pointer* p, int k) { return p->Block == (Control*)ItemOf(k); }
// CCharString / CWideString: four bytes; the stand-ins count the strings that live and refuse a dead one
struct Str { const char* Text; }; static int g_strings; static const char* const GONE = (const char*)0xDEAD0003;
extern "C" void* __fastcall StrEmpty(Str* s) { s->Text = ""; ++g_strings; return s; }
extern "C" void* __fastcall StrCopy(Str* s, void*, const Str* x) { CHECK(x->Text != GONE); s->Text = x->Text; ++g_strings; return s; }
extern "C" void* __fastcall StrMake(Str* s, void*, const char* text, long) { s->Text = text; ++g_strings; return s; }
extern "C" void __fastcall StrDtor(Str* s) { CHECK(s->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = GONE; --g_strings; }
extern "C" void* __fastcall StrSet(Str* s, void*, const Str* x) { CHECK(s->Text != GONE && x->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = x->Text; return s; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StrMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrDtor@4")
static const char* const g_text[6] = { "", "a", "bb", "ccc", "dddd", "eeeee" };
struct Base { void** Table; char Rest[0x18]; void* Manager; int Index; }; struct Thing { char Head[0x20]; unsigned int Parts[9]; Vec Map; char Rest[0x20]; Base* Def; }; struct Entry { int Kind; void* Part; }; struct Link { Link *Next, *Previous; Pointer Value; }; struct Stack { void** Table; int Count; char Rest[0x20]; int Type; };
static char g_manager[4]; static Stack g_stacks[4]; static int g_asked; extern "C" void __fastcall Deleted(void*) { CHECK(!"a definition that the manager holds was deleted"); }
extern "C" const int* __fastcall IndexOf(Base* base, void*, const Str* name) { CHECK(!strcmp(name->Text, "CCrateStackDef")); return &base->Index; }
extern "C" Stack** __fastcall DefOf(void* manager, void*, Stack** result, int index) { CHECK(manager == g_manager && index >= 0 && index < 4); ++g_asked; *result = &g_stacks[index]; ++g_stacks[index].Count; return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
extern "C" void** __fastcall Function(void** result, void*, Link* first, Link* last, Vec* to, int type); extern "C" void __fastcall Grow(Vec* self, void*, Pointer* place, const Pointer* x, const void* tag, unsigned int n, bool end);
#pragma comment(linker, "/alternatename:@Function@24=??$copy_if@U?$_List_iterator@V?$CIntelligentPointer@VCThingMarker@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@V?$back_insert_iterator@V?$vector@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@@2@VIsCrateStackOfType@@@std@@YI?AV?$back_insert_iterator@V?$vector@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@@0@U?$_List_iterator@V?$CIntelligentPointer@VCThingMarker@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@0@0V10@VIsCrateStackOfType@@@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThingMarker@@@@ABV3@ABU__false_type@2@I_N@Z")
static Thing g_things[8]; static int Length(const Vec* v) { return (v->Last - v->First) / 8; }
static bool Counts(const int* key, int n, const int* more) { int c[8] = { 0 }, i; for (i = 0; i < n; ++i) if (key[i] >= 0) ++c[key[i]]; for (i = 0; i < 8; ++i) if (g_controls[i].Count != c[i] + more[i]) return false; return true; }
static void Drop(Vec* v) { for (Pointer* p = (Pointer*)v->First; p != (Pointer*)v->Last; ++p) Destroy(p); free(v->First); }
int main()
{
    CHECK(sizeof(Thing) == 0x74 && sizeof(Stack) == 0x2C); static void *base_table[15], *stack_table[2]; base_table[14] = (void*)IndexOf; stack_table[1] = (void*)Deleted; static Base bases[8]; static Link links[24], head; Entry map[2]; int turn, i;
    for (turn = 0; turn < 2000; ++turn) {
        Fresh(); FreshHeap(); g_strings = g_asked = 0; for (i = 0; i < 4; ++i) { g_stacks[i].Table = stack_table; g_stacks[i].Count = 1; g_stacks[i].Type = Random(3); } map[0].Kind = 5; map[1].Kind = 0xB5;
        for (i = 0; i < 8; ++i) { bases[i].Table = base_table; bases[i].Manager = g_manager; bases[i].Index = Random(4); memset(&g_things[i], 0, sizeof(Thing)); g_things[i].Def = &bases[i]; g_things[i].Map.First = (char*)map; g_things[i].Map.Last = (char*)(map + 2); if (Random(4)) g_things[i].Parts[5] = 0x200000; else g_things[i].Parts[5] = ~0x200000u; g_controls[i].Item = &g_things[i]; }
        int n = Random(25), type = Random(3), key[40], m = Random(4), room = m + Random(4), more[8] = { 0 }, stacks = 0; Vec v; v.First = room ? (char*)malloc(8 * room) : 0; v.Last = v.First + 8 * m; v.End = v.First + 8 * room; for (i = 0; i < m; ++i) Make((Pointer*)v.First + i, key[i] = Random(8));
        head.Next = head.Previous = &head; for (i = 0; i < n; ++i) { int k = Random(8); Make(&links[i].Value, k); ++more[k]; links[i].Next = &head; links[i].Previous = head.Previous; head.Previous->Next = &links[i]; head.Previous = &links[i]; if (g_things[k].Parts[5] & 0x200000) { ++stacks; if (g_stacks[bases[k].Index].Type == type) key[m++] = k; } }
        void* result = 0; CHECK(Function(&result, 0, head.Next, &head, &v, type) == &result && result == &v); CHECK(Length(&v) == m && SizeOf(v.First) == (unsigned)(v.End - v.First) && g_mallocs == g_frees + (v.First != 0) && g_asked == stacks && g_strings == 0); CHECK(Counts(key, m, more)); for (i = 0; i < 4; ++i) CHECK(g_stacks[i].Count == 1); if (g_fails) return 1;
        for (i = 0; i < m; ++i) CHECK(Holds((Pointer*)v.First + i, key[i]) && ((Pointer*)v.First)[i].Table != (void**)0x5B5B5B5B); Drop(&v); CHECK(Counts(key, 0, more)); HeapIsEmpty();
    }
    static const int none[8] = { 0 };
    for (turn = 0; turn < 3000; ++turn) {        // the growth by itself: n pointers at any place
        int size = Random(9), at = Random(size + 1), n = Random(5), key[16], len = size + (size > n ? size : n), k = Random(9) - 1; bool end = at == size && Random(2); Fresh(); FreshHeap(); Pointer *c = size || Random(2) ? (Pointer*)malloc(8 * size + 8) : 0, other; for (i = 0; i < size; ++i) Make(&c[i], key[i] = Random(9) - 1);
        const Pointer* x = &other; if (size && Random(3) == 0) { int q = Random(size); x = c + q; k = key[q]; } Make(&other, k); int before = g_frees; int more[8] = { 0 }; if (k >= 0) more[k] = 1; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; Grow(&v, 0, c + at, x, 0, n, end);
        Pointer* d = (Pointer*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n; CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 8 * (unsigned)len && (!d || EndIsClean(d)) && Counts(key, size, more)); if (g_fails) return 1;
        for (i = 0; i < size; ++i) CHECK(Holds(&d[i], key[i])); Drop(&v); CHECK(Counts(key, 0, more)); HeapIsEmpty();
    }
    Pointer x; Fresh(); FreshHeap(); Make(&x, 2); Vec v = { 0, 0, 0 }; g_refuse = 0; Grow(&v, 0, 0, &x, 0, 1, true); CHECK(v.First == 0 && v.Last == (char*)8 && v.End == (char*)8 && g_controls[2].Count == 1); CHECK(none[0] == 0); HeapIsEmpty();        // no memory: nothing is written to address 0, nothing counted
    printf(g_fails ? "007b7140_TEST FAIL\n" : "007b7140_TEST PASS\n");
    return g_fails ? 1 : 0;
}
