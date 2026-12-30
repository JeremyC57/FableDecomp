// Behaviour test of 0x00C4BE80, run on the object of the row: capacity, room for that many words, number and write index 0; the words are left as they are
#include "libpk/PKCStaticQueue.h"
#define ROW "00c4be80"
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
#include <new>
template<> unsigned long PKCStaticQueue<unsigned long>::Pop() { Step("0"); return 77; } template<> long PKCStaticQueue<unsigned long>::Push(const unsigned long*) { Step("1"); return 0; } template<> unsigned long PKCStaticQueue<unsigned long>::GetCount() { Step("2"); return 0; } template<> long PKCStaticQueue<unsigned long>::IsFull() { Step("3"); return 0; }
static void Fill() { char room[0x400]; memset(room, 0x5a, sizeof room); }
static unsigned long g_ids[6]; static unsigned g_size; static int g_fail, g_news; void* __cdecl operator new(unsigned int size) { g_size = size; ++g_news; Step("n"); return g_fail ? 0 : g_ids; } void __cdecl operator delete(void*) { Step("!"); }
int main()
{
    long raw[7]; memset(raw, 0x5a, sizeof raw); memset(g_ids, 0x77, sizeof g_ids); Fill(); PKCStaticQueue<unsigned long>* q = new (raw) PKCStaticQueue<unsigned long>(5); ORDER("n"); CHECK((void*)q == raw && g_size == 20 && g_news == 1); CHECK(raw[1] == 5 && raw[2] == (long)g_ids && raw[3] == 0 && raw[4] == 0 && raw[5] == 0x5a5a5a5a && raw[6] == 0x5a5a5a5a); for (int k = 0; k < 6; ++k) CHECK(g_ids[k] == 0x77777777);
    PKCQueue<unsigned long>* i = q; CHECK(i->Pop() == 77); i->Push(0); i->GetCount(); i->IsFull(); ORDER("0123"); memset(raw, 0x5a, sizeof raw); g_fail = 1; Fill(); new (raw) PKCStaticQueue<unsigned long>(9); ORDER("n"); CHECK(g_size == 36 && g_news == 2 && raw[1] == 9 && raw[2] == 0 && raw[3] == 0 && raw[4] == 0);
    if (g_bad) { printf("00c4be80_TEST FAIL\n"); return 1; }
    printf("00c4be80_TEST PASS\n");
    return 0;
}
