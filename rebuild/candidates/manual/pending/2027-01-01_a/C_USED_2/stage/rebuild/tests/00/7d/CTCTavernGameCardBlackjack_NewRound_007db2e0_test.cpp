// Behaviour test for 0x007DB2E0, CTCTavernGameCardBlackjack::NewRound: two cards each for the dealer and the player from the top of the pack, one hand left; and the copy of a hand inside it gives every hand cards of its own. Runs the row's object.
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
// a member container that owns one block: the stand-ins of its copy constructor, assignment and destructor give every container a block of its own, as Fable.exe's do
static int g_owners; static char* const LOST = (char*)0xDEAD0005;
static void Fill(Vec* v, int value) { int n = value % 4; v->First = n ? (char*)malloc(4 * n) : 0; v->Last = v->End = v->First + 4 * n; for (int i = 0; i < n; ++i) At<int>(v->First, 4 * i) = value + i; ++g_owners; }
static int ValueOf(const Vec* v) { int n = (v->Last - v->First) / 4; for (int i = 1; i < n; ++i) CHECK(At<int>(v->First, 4 * i) == At<int>(v->First, 0) + i); return n ? At<int>(v->First, 0) : 0; }
static void Empty(Vec* v) { CHECK(v->First != LOST && v->First != (char*)0x5B5B5B5B); if (v->First) { CHECK(SizeOf(v->First) == (unsigned)(v->Last - v->First)); free(v->First); } v->First = LOST; }
extern "C" void* __fastcall OwnerCopy(Vec* v, void*, const Vec* x) { CHECK(x->First != LOST); Fill(v, ValueOf(x)); return v; }
extern "C" void* __fastcall OwnerSet(Vec* v, void*, const Vec* x) { if (v != x) { int value = ValueOf(x); Empty(v); Fill(v, value); --g_owners; } return v; }
extern "C" void __fastcall OwnerEnd(Vec* v) { Empty(v); --g_owners; }
static int Some() { int v = Random(1000); return v % 4 ? v : 0; }
static char g_game[0x400]; static void* g_cards[60]; static char g_log[8]; static int g_calls;
static void Log(char c) { if (g_calls < 7) g_log[g_calls] = c; ++g_calls; g_log[7] = 0; }
extern "C" void __fastcall BaseRound(void* self) { CHECK(self == g_game); Log('b'); }
extern "C" void __fastcall Shuffle(void* self) { CHECK(self == g_game); Log('s'); for (int i = 0; i < 52; ++i) { int k = Random(52); void* c = g_cards[i]; g_cards[i] = g_cards[k]; g_cards[k] = c; } }
extern "C" void __fastcall SetState(void* self, void*, int state);
#pragma comment(linker, "/alternatename:?NewRound@CTCTavernGameCardBase@@UAEXXZ=@BaseRound@4")
#pragma comment(linker, "/alternatename:?SetState@CTCTavernGame@@QAEXW4ETavernGameStates@1@@Z=@SetState@12")
#pragma comment(linker, "/alternatename:??4?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@QAEAAV01@ABV01@@Z=@OwnerSet@12")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?NewRound@CTCTavernGameCardBlackjack@@UAEXXZ")
extern "C" Vec* __fastcall CopyHands(Vec* first, Vec* last, Vec* result, const void* tag, int*);
#pragma comment(linker, "/alternatename:@CopyHands@20=??$__copy@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z")
static int g_state; extern "C" void __fastcall SetState(void* self, void*, int state) { CHECK(self == g_game); Log('S'); g_state = state; }
static void Hand(Vec* v, int n, int room) { v->First = room ? (char*)malloc(4 * room) : 0; v->Last = v->First + 4 * n; v->End = v->First + 4 * room; for (int i = 0; i < n; ++i) At<void*>(v->First, 4 * i) = (void*)0x7777; }
static void Drop(Vec* v) { free(v->First); }
int main()
{
    static void* table[80]; int turn, i; table[0xF0 / 4] = (void*)Shuffle; int state = -1;
    for (turn = 0; turn < 600; ++turn) {
        memset(g_game, 0x5B, sizeof g_game); FreshHeap(); At<void**>(g_game, 0) = table; for (i = 0; i < 60; ++i) g_cards[i] = (void*)(0x1000 + i);
        Vec *table_cards = &At<Vec>(g_game, 0x128), *pack = &At<Vec>(g_game, 0x134), *dealer = &At<Vec>(g_game, 0x318), *hands = &At<Vec>(g_game, 0x324);
        int a = Random(3), b = Random(3), old = Random(3), room = old + Random(2), more = Random(4); pack->First = (char*)g_cards; pack->Last = pack->End = (char*)(g_cards + 52); Hand(table_cards, a, a + more); Hand(dealer, b, b + Random(3));
        hands->First = room ? (char*)malloc(12 * room) : 0; hands->Last = hands->First + 12 * old; hands->End = hands->First + 12 * room; for (i = 0; i < old; ++i) Hand((Vec*)hands->First + i, Random(3), 3);
        g_calls = 0; Function(g_game); CHECK(!strcmp(g_log, "bsS") && g_calls == 3); if (state < 0) state = g_state; CHECK(g_state == state);
        CHECK((table_cards->Last - table_cards->First) / 4 == a + 4 && (dealer->Last - dealer->First) / 4 == b + 2 && hands->Last - hands->First == 12); Vec* hand = (Vec*)hands->First; CHECK(hand->Last - hand->First == 8);
        for (i = 0; i < 4; ++i) CHECK(At<void*>(table_cards->First, 4 * (a + i)) == g_cards[i]);
        for (i = 0; i < 2; ++i) CHECK(At<void*>(dealer->First, 4 * (b + i)) == g_cards[i] && At<void*>(hand->First, 4 * i) == g_cards[2 + i]);
        CHECK(At<int>(g_game, 0x35C) == 4); Drop(hand); Drop(hands); Drop(table_cards); Drop(dealer); HeapIsEmpty();
    }
    for (turn = 0; turn < 1500; ++turn) {
        static Vec h[10]; int n = 1 + Random(9), from = Random(n + 1), to = from + Random(n - from + 1), at = Random(from + 1), key[10]; FreshHeap(); g_owners = 0;
        for (i = 0; i < n; ++i) Fill(&h[i], key[i] = Some());
        CHECK(CopyHands(h + from, h + to, h + at, 0, 0) == h + at + (to - from)); for (i = from; i < to; ++i) key[at + i - from] = key[i];
        for (i = 0; i < n; ++i) { for (int q = i; q < n; ++q) CHECK(ValueOf(&h[q]) == key[q]); Empty(&h[i]); } HeapIsEmpty();              // one hand goes after the other, the rest stays as it is
    }
    printf(g_fails ? "007db2e0_TEST FAIL\n" : "007db2e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
