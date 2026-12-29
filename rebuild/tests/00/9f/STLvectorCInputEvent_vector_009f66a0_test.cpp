// Behaviour test for 0x009F66A0 std::vector<CInputEvent>::vector(const vector&), linked with the row object. CInputEvent's copy constructor 0x009E4850 is a
// stub that copies its 0x34 bytes and notes the order; malloc is the test's own, so that the size asked for shows.
#include <stdio.h>
#include <string.h>

class CInputEvent { public: long Words[13]; CInputEvent() { } CInputEvent(const CInputEvent& other); };
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: vector(const vector& other); };
}
typedef std::vector<CInputEvent> CEvents;
struct SVector { CInputEvent* First; CInputEvent* Last; CInputEvent* End; };

static CInputEvent g_from[3], g_block[5]; static int g_copies = 0, g_wrong = 0, g_mallocs = 0, g_frees = 0; static unsigned int g_size = 0; static bool g_on = false;
CInputEvent::CInputEvent(const CInputEvent& other)
{
    if (this != g_block + g_copies || &other != g_from + g_copies) ++g_wrong;
    ++g_copies; memcpy(Words, other.Words, sizeof Words);
}
static void* Ask(unsigned int size) { ++g_mallocs; g_size = size; return g_block; }
struct CRaw { void RowConstructor(const void* other); };
#pragma comment(linker, "/alternatename:?RowConstructor@CRaw@@QAEXPBX@Z=??0?$vector@VCInputEvent@@V?$allocator@VCInputEvent@@@std@@@std@@QAE@ABV01@@Z")
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void*, unsigned long, unsigned long);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void*, unsigned long, void*);
#pragma comment(lib, "kernel32.lib")
extern "C" void* __cdecl malloc(unsigned int size) { return g_on ? Ask(size) : HeapAlloc(GetProcessHeap(), 0, size); }
extern "C" void __cdecl free(void* block) { if (g_on) ++g_frees; else if (block) HeapFree(GetProcessHeap(), 0, block); }

int main()
{
    int bad = 0, i, w;
    for (i = 0; i < 3; ++i) for (w = 0; w < 13; ++w) g_from[i].Words[w] = 100 * i + w;
    for (i = 0; i < 5; ++i) for (w = 0; w < 13; ++w) g_block[i].Words[w] = -1;
    SVector from = { g_from, g_from + 3, g_from + 3 }, none = { g_from, g_from, g_from + 3 };
    unsigned long store[4] = { 0x11111111, 0x22222222, 0x33333333, 0x44444444 };
    SVector* made = (SVector*)store;
    g_on = true; ((CRaw*)store)->RowConstructor(&from); g_on = false;
    if (g_mallocs != 1 || g_size != 3 * 0x34 || g_frees != 0) bad |= 1;                                  // room for the three events, not more
    if (made->First != g_block || made->Last != g_block + 3 || made->End != g_block + 3 || store[3] != 0x44444444) bad |= 2;
    if (g_copies != 3 || g_wrong) bad |= 4;
    for (i = 0; i < 3; ++i) for (w = 0; w < 13; ++w) if (g_block[i].Words[w] != 100 * i + w) bad |= 8;
    if (from.First != g_from || from.Last != g_from + 3) bad |= 16;
    store[0] = store[1] = store[2] = 0x55555555; g_mallocs = g_copies = 0;
    g_on = true; ((CRaw*)store)->RowConstructor(&none); g_on = false;                                    // an empty source with room left: nothing is allocated
    if (g_mallocs != 0 || g_copies != 0 || made->First != 0 || made->Last != 0 || made->End != 0) bad |= 32;
    if (bad) { printf("009f66a0_TEST FAIL %d\n", bad); return 1; }
    printf("009f66a0_TEST PASS\n");
    return 0;
}
