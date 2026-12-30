// Behaviour test of 0x00C354A0, run on the object of the row: the semaphore is waited for, then a sleep of 20 ms, then the thread handle is closed and cleared, then the semaphore destroyed
#define ROW "00c354a0"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
#include "libpk/PKCSemaphore.h"
struct PKCThreadManager { ~PKCThreadManager(); };
extern "C" { __declspec(dllimport) void __stdcall Sleep(unsigned long); __declspec(dllimport) int __stdcall CloseHandle(void*); __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static long g_raw[3]; static unsigned long g_ms; static void* g_handle;
static void __stdcall FSleep(unsigned long ms) { g_ms = ms; Step("s"); } static int __stdcall FClose(void* h) { g_handle = h; CHECK(g_raw[1] == 0x1234); Step("c"); return 1; }
void PKCSemaphore::Wait() { CHECK((long*)this == g_raw + 2 && g_raw[1] == 0x1234); Step("w"); } PKCSemaphore::~PKCSemaphore() { CHECK((long*)this == g_raw + 2 && !g_raw[1]); Step("x"); }
static int Redirect(void* from, void* to)   // the entries of this program's import table that lead to `from` lead to `to`
{
    char* base = (char*)GetModuleHandleA(0); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (unsigned long* d = (unsigned long*)(base + *(unsigned long*)(pe + 0x80)); d[3]; d += 5) for (void** p = (void**)(base + d[4]); *p; ++p) if (*p == from) { unsigned long old; VirtualProtect(p, 4, 4, &old); *p = to; ++n; }
    return n;
}
int main()
{
    CHECK(Redirect((void*)Sleep, (void*)FSleep) > 0 && Redirect((void*)CloseHandle, (void*)FClose) > 0); g_raw[0] = 5; g_raw[1] = 0x1234; g_raw[2] = 7;
    ((PKCThreadManager*)g_raw)->~PKCThreadManager(); ORDER("wscx"); CHECK(g_ms == 20 && g_handle == (void*)0x1234); CHECK(g_raw[0] == 5 && g_raw[1] == 0 && g_raw[2] == 7);
    if (g_bad) { printf("00c354a0_TEST FAIL\n"); return 1; }
    printf("00c354a0_TEST PASS\n");
    return 0;
}
