// Behaviour test of 0x004F932C, std::vector<CAttackHistoryCombo>::operator=(const vector&), run on the row's own object.
// Expected from the code of Fable.exe: the same vector changes nothing. More elements than the block holds: a new block with the copies first, then the old elements and block go. Not more than there are:
// the copies are assigned and the rest is destroyed, each through 0x004E1CFC, which frees the element's own block if it has one. In between: assign up to the old size, copy-construct the others.
// The finish is set each time, the block stays as large as it was. An element is a vector of pairs (12 bytes) and a float; 0x004E1CFC also frees the element itself when bit 0 of its flag is set.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
class CAttackHistoryCombo { public: long* First; long* Last; long* End; long Multiplier; }; typedef CAttackHistoryCombo Combo;   // pairs of 8 bytes
namespace std {   // the two callees that are templates are written under their own names here
struct __false_type { }; template <class T> class allocator { };
template <class From, class To> To __fastcall __copy_ptrs(From first, From last, To result, const __false_type&);
template <class T, class A> class vector { protected: template <class From> T* _M_allocate_and_copy(unsigned int count, From first, From last); };
}
struct Combos { Combo* First; Combo* Last; Combo* End; };
extern "C" Combos* __fastcall Assign(Combos* self, int, const Combos* other);
#pragma comment(linker, "/alternatename:@Assign@12=??4?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@QAEAAV01@ABV01@@Z")
extern "C" Combo* __fastcall DeleteCombo(Combo* self, int, unsigned int flag);
#pragma comment(linker, "/alternatename:@DeleteCombo@12=??_GCAttackHistoryCombo@@QAEPAXI@Z")
static char g_heap[60000]; static unsigned int g_top; static int g_live; static char g_log[60]; static bool g_on;
static void Log(char c) { int n = strlen(g_log); if (n < 58) { g_log[n] = c; g_log[n + 1] = 0; } }
static void* Take(unsigned int size) { char* p = g_heap + g_top + 8; g_top += size + 16; CHECK(g_top < sizeof g_heap); *(long*)(p - 8) = 0x600D; memset(p, 0x5B, size + 8); ++g_live; return p; }
static void Give(void* p) { CHECK(p && ((long*)p)[-2] == 0x600D); if (p) ((long*)p)[-2] = 0; --g_live; }
extern "C" void __cdecl free(void* p) { if (g_on) { Log('F'); Give(p); } }
void __cdecl operator delete(void* p) { Log('D'); Give(p); }
static void Clone(Combo* to, const Combo* from) { int n = from->Last - from->First; to->First = n ? (long*)Take(n * 4) : 0; memcpy(to->First, from->First, n * 4); to->Last = to->End = to->First + n; }
static void Drop(Combo* combo) { if (combo->First) Give(combo->First); }
extern "C" void __fastcall CopyPairs(Combo* self, int, const Combo* other) { CHECK(self->First == (long*)0x5B5B5B5B); Log('c'); Clone(self, other); }
#pragma comment(linker, "/alternatename:??0?$vector@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@QAE@ABV01@@Z=@CopyPairs@12")
template <> Combo* __fastcall std::__copy_ptrs<Combo*, Combo*>(Combo* first, Combo* last, Combo* result, const __false_type&) { Log('P'); for (; first != last; ++first, ++result) { Drop(result); Clone(result, first); result->Multiplier = first->Multiplier; } return result; }
static Combos* g_self; static int g_had;
extern "C" void __fastcall Clear(Combos* self) { CHECK(self == g_self && self->Last - self->First == g_had); Log('C'); for (Combo* p = self->First; p != self->Last; ++p) Drop(p); if (self->First) Give(self->First); self->First = self->Last = self->End = (Combo*)0x1230; }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@IAEXXZ=@Clear@4")
template <class T, class A> template <class From> T* std::vector<T, A>::_M_allocate_and_copy(unsigned int count, From first, From last)
{
    CHECK((void*)this == (void*)g_self && count == (unsigned int)(last - first)); Log('A'); Combo* made = (Combo*)Take(count * sizeof(Combo)); for (Combo* p = made; first != last; ++first, ++p) { Clone(p, first); p->Multiplier = first->Multiplier; } return made;
}
template Combo* std::vector<Combo, std::allocator<Combo> >::_M_allocate_and_copy<const Combo*>(unsigned int, const Combo*, const Combo*);
static unsigned int g_seed = 7;
static int Any(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7FFF) % n; }
static int Blocks(const Combos* v) { int n = v->First ? 1 : 0; for (Combo* p = v->First; p != v->Last; ++p) n += p->First != 0; return n; }
static void Make(Combos* v, int size, int room)
{
    v->First = room ? (Combo*)Take(room * sizeof(Combo)) : 0; v->Last = v->First + size; v->End = v->First + room;
    for (int i = 0; i < size; ++i) { long steps[8]; Combo from; int n = Any(4) * 2, k; for (k = 0; k < n; ++k) steps[k] = Any(1000); from.First = steps; from.Last = steps + n; Clone(&v->First[i], &from); v->First[i].Multiplier = Any(1000); }
}
static void Run(int size, int room, int others, bool same)
{
    Combos pair[3]; memset(pair, 0x5A, sizeof pair); Combos* self = &pair[1]; Combos other; int i; char want[60]; int n = 0;
    g_top = 0; g_live = 0; Make(self, size, room); Make(&other, others, others + Any(2)); Combos before = other, was = *self; Combo* block = self->First;
    if (!same) {
        if (others > room) { want[n++] = 'A'; want[n++] = 'C'; } else { want[n++] = 'P'; for (i = others; i < size; ++i) if (self->First[i].First) want[n++] = 'F'; for (i = size; i < others; ++i) want[n++] = 'c'; }
    }
    want[n] = 0; g_self = self; g_had = size; g_log[0] = 0; g_on = true;
    char* level = (char*)_alloca(16); Combos* got = Assign(self, 0, same ? self : &other); int moved = level - (char*)_alloca(16); g_on = false;
    CHECK(moved == 16 && got == self); CHECK(!strcmp(g_log, want)); CHECK(!memcmp(&other, &before, sizeof other)); for (i = 0; i < 3; ++i) CHECK(((long*)&pair[0])[i] == 0x5A5A5A5A && ((long*)&pair[2])[i] == 0x5A5A5A5A);
    if (same) { CHECK(!memcmp(&was, self, sizeof was) && g_live == Blocks(self) + Blocks(&other)); return; }
    CHECK(self->Last - self->First == others && self->End - self->First == (others > room ? others : room) && (others > room || self->First == block)); CHECK(g_live == Blocks(self) + Blocks(&other));
    for (i = 0; i < others; ++i) { Combo* a = &self->First[i]; Combo* b = &other.First[i]; int k = b->Last - b->First; CHECK(a->Last - a->First == k && (!k || a->First != b->First) && !memcmp(a->First, b->First, k * 4) && a->Multiplier == b->Multiplier); }
}
int main()
{
    for (int size = 0; size < 5; ++size) for (int room = size; room < 7; ++room) for (int others = 0; others < 8; ++others) { Run(size, room, others, false); Run(size, room, others, true); }
    for (unsigned int flag = 0; flag < 8; ++flag) for (int full = 0; full < 2; ++full) {
        g_top = 0; g_live = 0; g_log[0] = 0; Combo* combo = (Combo*)Take(sizeof(Combo)); long steps[2] = { 1, 2 }; Combo from; from.First = steps; from.Last = steps + 2 * full; Clone(combo, &from);
        g_on = true; char* level = (char*)_alloca(16); Combo* got = DeleteCombo(combo, 0, flag); int moved = level - (char*)_alloca(16); g_on = false;
        CHECK(moved == 16 && got == combo); CHECK(!strcmp(g_log, full ? (flag & 1 ? "FD" : "F") : (flag & 1 ? "D" : ""))); CHECK(g_live == (flag & 1 ? 0 : 1));
    }
    printf(g_fails ? "004f932c_TEST FAIL\n" : "004f932c_TEST PASS\n"); return g_fails ? 1 : 0;
}
