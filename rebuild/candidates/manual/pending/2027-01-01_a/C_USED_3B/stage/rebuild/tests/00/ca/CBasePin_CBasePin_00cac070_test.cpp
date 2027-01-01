// Behaviour test for 0x00CAC070, CBasePin::CBasePin: the base gets the name, every member its first value, the pin's name a copy of its own; when the media type cannot be made, the base that stands is ended by ~CMyBaseObject. Runs the row's object.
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
static char *g_self, g_filter[4], g_lock[4]; static const void* g_name; static int g_begun, g_ended, g_types, g_ended_types, g_throw; struct Stop { int Reason; };
extern "C" void* __fastcall UnknownBegin(char* self, void*, const void* name, void* outer) { CHECK(self == g_self && name == g_name && !outer); ++g_begun; return self; }
extern "C" void __fastcall BaseEnd(char* self) { CHECK(self >= g_self && self < g_self + 0x14 && g_types == g_ended_types); ++g_ended; }
extern "C" void* __fastcall TypeBegin(char* self) { CHECK(self == g_self + 0x34); if (g_throw == 1) { Stop s = { 1 }; throw s; } ++g_types; return self; }
extern "C" void __fastcall TypeEnd(char* self) { CHECK(self == g_self + 0x34 && !g_ended); ++g_ended_types; }
#pragma comment(linker, "/alternatename:??0CUnknown@@QAE@PBGPAUIUnknown@@@Z=@UnknownBegin@16")
#pragma comment(linker, "/alternatename:??1CMyBaseObject@@QAE@XZ=@BaseEnd@4")
#pragma comment(linker, "/alternatename:??0CMediaType@@QAE@XZ=@TypeBegin@4")
#pragma comment(linker, "/alternatename:??1CMediaType@@QAE@XZ=@TypeEnd@4")
extern "C" char* __fastcall Function(char* self, void*, const void* name, void* filter, void* lock, long* result, const unsigned short* pin_name, int direction);
#pragma comment(linker, "/alternatename:@Function@32=??0CBasePin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBGW4_PinDirection@@@Z")
static int Try(const unsigned short* pin_name, int direction, long* result) { try { CHECK(Function(g_self, 0, g_name, g_filter, g_lock, result, pin_name, direction) == g_self); return 0; } catch (Stop s) { return s.Reason; } }
int main()
{
    static unsigned short text[20]; static const char name[] = "pin"; g_name = name; int stopped[3] = { 0, 0, 0 };
    for (int turn = 0; turn < 900; ++turn) {
        FreshHeap(); g_begun = g_ended = g_types = g_ended_types = 0; g_throw = turn % 2; g_self = (char*)malloc(0x98); int n = Random(19), i, direction = Random(2); for (i = 0; i < n; ++i) text[i] = (unsigned short)(1 + Random(60000)); text[n] = 0; const unsigned short* given = Random(4) ? text : 0; long result = 77;
        int stop = Try(given, direction, &result); ++stopped[stop]; CHECK(stop == g_throw && g_begun == 1 && result == 77);
        if (stop) CHECK(g_ended == 1 && g_types == 0 && g_ended_types == 0 && g_mallocs == 1);
        else {
            CHECK(!g_ended && g_types == 1 && !g_ended_types && At<int>(g_self, 0x18) == 0 && At<int>(g_self, 0x1C) == direction && At<void*>(g_self, 0x20) == g_lock && !At<char>(g_self, 0x24) && !At<char>(g_self, 0x25) && !At<char>(g_self, 0x26) && At<void*>(g_self, 0x28) == g_filter && At<int>(g_self, 0x2C) == 0 && At<int>(g_self, 0x30) == 1);
            CHECK(At<__int64>(g_self, 0x80) == 0 && At<unsigned __int64>(g_self, 0x88) == 0x7FFFFFFFFFFFFFFFui64 && At<double>(g_self, 0x90) == 1.0); unsigned short* copy = At<unsigned short*>(g_self, 0x14);
            if (!given) { CHECK(!copy); } else { CHECK(copy != text && SizeOf(copy) == 2u * (n + 1) && EndIsClean(copy) && !memcmp(copy, text, 2 * (n + 1))); free(copy); }
        }
        free(g_self); HeapIsEmpty();
    }
    CHECK(stopped[0] == 450 && stopped[1] == 450);
    printf(g_fails ? "00cac070_TEST FAIL\n" : "00cac070_TEST PASS\n");
    return g_fails ? 1 : 0;
}
