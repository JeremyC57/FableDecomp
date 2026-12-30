// Behaviour test of 0x00C4BB00, run on the object of the row: the class table is stored, the array is freed as one block without a count word, nothing else changes
#include "libpk/PKCStaticQueue.h"
#define ROW "00c4bb00"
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
template<> unsigned long PKCStaticQueue<unsigned long>::Pop() { Step("0"); return 77; } template<> long PKCStaticQueue<unsigned long>::Push(const unsigned long*) { Step("1"); return 0; } template<> unsigned long PKCStaticQueue<unsigned long>::GetCount() { Step("2"); return 0; } template<> long PKCStaticQueue<unsigned long>::IsFull() { Step("3"); return 0; }
static void Fill() { char room[0x400]; memset(room, 0x5a, sizeof room); }
static void* g_f; static int g_frees; void __cdecl operator delete(void* p) { g_f = p; ++g_frees; Step("d"); }
int main()
{
    long raw[7]; memset(raw, 0x5a, sizeof raw); static unsigned long ids[3] = { 5, 6, 7 }; raw[1] = 3; raw[2] = (long)ids; raw[3] = 2; raw[4] = 1; PKCStaticQueue<unsigned long>* q = (PKCStaticQueue<unsigned long>*)raw; Fill(); q->~PKCStaticQueue<unsigned long>(); ORDER("d"); CHECK(g_f == ids && g_frees == 1); CHECK(ids[0] == 5 && ids[1] == 6 && ids[2] == 7);
    CHECK(raw[1] == 3 && raw[2] == (long)ids && raw[3] == 2 && raw[4] == 1 && raw[5] == 0x5a5a5a5a && raw[6] == 0x5a5a5a5a); PKCQueue<unsigned long>* i = q; CHECK(i->Pop() == 77); i->Push(0); i->GetCount(); i->IsFull(); ORDER("0123");
    raw[0] = 0; raw[2] = 0; Fill(); q->~PKCStaticQueue<unsigned long>(); ORDER("d"); CHECK(!g_f && g_frees == 2 && raw[0] != 0);
    if (g_bad) { printf("00c4bb00_TEST FAIL\n"); return 1; }
    printf("00c4bb00_TEST PASS\n");
    return 0;
}
