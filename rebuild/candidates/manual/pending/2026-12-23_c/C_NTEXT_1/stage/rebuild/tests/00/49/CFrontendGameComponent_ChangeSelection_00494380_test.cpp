// Behaviour test for 0x00494380: CFrontendGameComponent::ChangeSelection(ECursorMovement) -- a new direction moves at once; the same one again after 0.4 seconds, then every 0.25
// Every step against the rule, with a clock that goes on by itself between two questions.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(void* self, void*, long movement);
#pragma comment(linker, "/alternatename:@Function@12=?ChangeSelection@CFrontendGameComponent@@AAE_NW4ECursorMovement@NGameComponentHelpers@@@Z")
static unsigned char g_component[0x1E60]; static double g_time, g_step;
extern "C" double __fastcall GetTime() { double now = g_time; g_time += g_step; Log("time"); return now; }
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@GetTime@0")
int main()
{
    char* const level = Here();
    memset(g_component, 0x5A, sizeof g_component); double& last = At<double>(g_component, 0x1E48); unsigned char& repeating = g_component[0x1E50]; long& movement = At<long>(g_component, 0x1E54); static const double waits[] = { 0, 0.125, 0.249, 0.25, 0.251, 0.399, 0.4, 0.401, 1, 100 };
    for (int same = 0; same < 2; ++same) for (int held = 0; held < 2; ++held) for (int i = 0; i < 10; ++i) {
        last = 0; repeating = (unsigned char)held; movement = 3; g_time = waits[i]; g_step = 0.0625; bool moved = (Dirty(), Function(g_component, 0, same ? 3 : 1)), due = waits[i] >= (held ? 0.25 : 0.4);
        if (!same) { EXPECT("time "); CHECK(moved && !repeating && movement == 1 && last == waits[i]); }
        else if (due) { EXPECT("time time "); CHECK(moved && repeating == 1 && movement == 3 && last == waits[i] + 0.0625); }
        else { EXPECT("time "); CHECK(!moved && repeating == held && movement == 3 && last == 0); }
    }
    for (int k = 0; k < 0x1E60; ++k) CHECK((k >= 0x1E48 && k < 0x1E51) || (k >= 0x1E54 && k < 0x1E58) || g_component[k] == 0x5A);
    CHECK(Here() == level);
    printf(g_fails ? "00494380_TEST FAIL\n" : "00494380_TEST PASS\n");
    return g_fails ? 1 : 0;
}
