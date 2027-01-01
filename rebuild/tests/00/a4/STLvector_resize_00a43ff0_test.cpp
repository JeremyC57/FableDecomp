// Behaviour test for 0x00A43FF0, vector<CLipSyncDataBankEntry>::resize: new entries are empty, entries that go give their data back; resize with a value makes every new entry a counted holder of its data. Runs the row's object.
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
struct Data { void** Table; int Count; int Killed; }; struct Entry { Data* Object; int Key; }; static Data g_data[6];
extern "C" void __fastcall Kill(Data* d) { CHECK(d->Count == 0 && !d->Killed); d->Killed = 1; } extern "C" void __fastcall WrongCall(Data*) { CHECK(!"the class table's first entry ran"); }
static void Take(Entry* e, int k) { e->Object = k < 0 ? 0 : &g_data[k]; if (e->Object) ++e->Object->Count; }
static bool Counts(const Vec* v, const Entry* value) { int n[6] = { 0 }, i; for (const Entry* e = (Entry*)v->First; e != (Entry*)v->Last; ++e) if (e->Object) ++n[e->Object - g_data]; if (value && value->Object) ++n[value->Object - g_data]; for (i = 0; i < 6; ++i) if (g_data[i].Count != n[i] || g_data[i].Killed && n[i]) return false; return true; }
extern "C" void __fastcall Function(Vec* self, void*, unsigned int n); extern "C" void __fastcall Resize(Vec* self, void*, unsigned int n, const Entry* value);
#pragma comment(linker, "/alternatename:@Function@12=?resize@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntry@@@std@@@std@@QAEXI@Z")
#pragma comment(linker, "/alternatename:@Resize@16=?resize@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntry@@@std@@@std@@QAEXIABVCLipSyncDataBankEntry@@@Z")
extern "C" void __fastcall FillInsert(Vec* self, void*, Entry* place, unsigned int n, const Entry* value);
#pragma comment(linker, "/alternatename:@FillInsert@20=?_M_fill_insert@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntry@@@std@@@std@@QAEXPAVCLipSyncDataBankEntry@@IABV3@@Z")
int main()
{
    void* table[2] = { (void*)WrongCall, (void*)Kill }; int killed = 0;
    int turn; for (turn = 0; turn < 3000; ++turn) {
        int i, k, size = Random(9), room = size + Random(4); FreshHeap(); for (i = 0; i < 6; ++i) { g_data[i].Table = table; g_data[i].Count = g_data[i].Killed = 0; }
        Entry* c = room ? (Entry*)malloc(8 * room) : 0; Entry model[20]; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; for (i = 0; i < size; ++i) { Take(&c[i], Random(7) - 1); c[i].Key = 100 + i; model[i] = c[i]; }
        for (k = 0; k < 3; ++k) {
            int n = Random(16); Entry value = { 0, 0 }; bool given = Random(2) != 0; if (given) { int d = Random(7) - 1; if (d >= 0 && g_data[d].Killed) d = -1; Take(&value, d); value.Key = Random(1000); } int want = n > room ? size + (size > n - size ? size : n - size) : room; if (n > size && size + (size > n - size ? size : n - size) < n) want = n;
            if (given) Resize(&v, 0, n, &value); else Function(&v, 0, n); for (i = size; i < n; ++i) model[i] = value; size = n; room = want; c = (Entry*)v.First;
            CHECK(v.Last == (char*)(c + n) && v.End == (char*)(c + room) && SizeOf(c) == 8 * (unsigned)room && (!c || EndIsClean(c)) && g_mallocs == g_frees + (c != 0)); CHECK(Counts(&v, &value)); if (g_fails) break; for (i = 0; i < n; ++i) CHECK(c[i].Object == model[i].Object && c[i].Key == model[i].Key); if (value.Object && --value.Object->Count == 0) value.Object->Killed = 1;
        }
        if (g_fails) break; for (i = 0; i < 6; ++i) killed += g_data[i].Killed; free(c); HeapIsEmpty();
    }
    for (turn = 0; turn < 3000 && !g_fails; ++turn) {        // the insertion by itself, at any place, with and without room; the value may be one of the entries
        int i, size = Random(9), room = size + Random(7), at = Random(size + 1), n = Random(6); FreshHeap(); for (i = 0; i < 6; ++i) { g_data[i].Table = table; g_data[i].Count = g_data[i].Killed = 0; } Entry *c = room ? (Entry*)malloc(8 * room) : 0, model[20], value; for (i = 0; i < size; ++i) { Take(&c[i], Random(7) - 1); c[i].Key = 100 + i; model[i] = c[i]; }
        Take(&value, Random(7) - 1); value.Key = Random(1000); const Entry* x = &value; Entry k = value; if (size && Random(3) == 0) { x = c + Random(size); k = *x; } Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; int want = size + n > room && n ? size + (size > n ? size : n) : room; FillInsert(&v, 0, c + at, n, x);
        for (i = size - 1; i >= at; --i) model[i + n] = model[i]; for (i = at; i < at + n; ++i) model[i] = k; size += n; c = (Entry*)v.First; CHECK(v.Last == (char*)(c + size) && v.End == (char*)(c + want) && SizeOf(c) == 8 * (unsigned)want && (!c || EndIsClean(c)) && g_mallocs == g_frees + (c != 0)); CHECK(Counts(&v, &value)); if (!g_fails) for (i = 0; i < size; ++i) CHECK(c[i].Object == model[i].Object && c[i].Key == model[i].Key); free(c); HeapIsEmpty();
    }
    CHECK(killed > 300); Vec v = { 0, 0, 0 }; FreshHeap(); g_refuse = 0; Function(&v, 0, 1); CHECK(v.First == 0 && v.Last == (char*)8 && v.End == (char*)8); HeapIsEmpty();        // no memory: nothing is written to address 0
    printf(g_fails ? "00a43ff0_TEST FAIL\n" : "00a43ff0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
