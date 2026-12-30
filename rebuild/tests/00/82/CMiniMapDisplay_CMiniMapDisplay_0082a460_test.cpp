// Behaviour test for 0x0082A460: CMiniMapDisplay::CMiniMapDisplay() -- one map handle, an empty marker list, no mini-maps, a closed flash to opaque black
// Every byte that the constructor writes, against a model; the head of the marker list is a block of 0x18 bytes that names itself on both sides; the order of the calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static void Litter(unsigned int size) { void* block[16]; int i; for (i = 0; i < 16; ++i) memset(block[i] = malloc(size), 0xA5, size); for (i = 0; i < 16; ++i) free(block[i]); }      // so that a new block is not all zero by chance
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CMiniMapDisplay@@UAE@XZ=_Unused")
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CMiniMapDisplay@@QAE@XZ")
static unsigned char g_display[0xD0], g_model[0xD0];
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_display); At<long>(g_display, 0) = 1; Log("base"); return self; }
extern "C" void* __fastcall Handles(void* self, void*, unsigned int count) { CHECK(self == g_display + 4 && count == 1 && At<long>(g_display, 0) != 1); Log("handles"); return self; }
extern "C" void* __fastcall Region(void* self) { CHECK(self == g_display + 0x54); Log("region"); return self; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:??0?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAE@I@Z=@Handles@12")
#pragma comment(linker, "/alternatename:??0CRegionMinimap@@QAE@XZ=@Region@4")
int main()
{
    char* const level = Here();
    int i; for (int round = 0; round < 4; ++round) {
        memset(g_display, 0x5A, sizeof g_display); Litter(0x18); Dirty(); CHECK(Function(g_display) == g_display); EXPECT("base handles region ");
        memset(g_model, 0x5A, sizeof g_model); static const unsigned char zero[] = { 0x10, 16, 0x24, 1, 0x30, 2, 0x34, 8, 0x40, 20, 0xB8, 5 }; for (i = 0; i < (int)sizeof zero; i += 2) memset(g_model + zero[i], 0, zero[i + 1]); At<unsigned long>(g_model, 0x3C) = 0xFF000000;
        long* head = At<long*>(g_display, 0x20); CHECK(head && _msize(head) == 0x18 && head[0] == (long)head && head[1] == (long)head); At<long*>(g_model, 0x20) = head; CHECK(At<long>(g_display, 0) != 1); At<long>(g_model, 0) = At<long>(g_display, 0);
        for (i = 0; i < 0xD0; ++i) if (g_display[i] != g_model[i]) { printf("byte +%x\n", i); ++g_fails; } free(head);
    }
    CHECK(Here() == level);
    printf(g_fails ? "0082a460_TEST FAIL\n" : "0082a460_TEST PASS\n");
    return g_fails ? 1 : 0;
}
