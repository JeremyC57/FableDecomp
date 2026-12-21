// Behaviour model for 0x008832A0 (STLport list destructor): the destructor clears the list, then frees the sentinel node when it is set. The row's landed pass pattern is ONREADFINISHED_OK.
#include <cstdio>
#include <cstdlib>
static int g_cleared = 0; static void* g_freed = 0;
static void MyFree(void* p) { g_freed = p; std::free(p); }
namespace std { struct list_model_008832a0 { void* _M_node; void clear() { ++g_cleared; } ~list_model_008832a0() { clear(); if (_M_node) MyFree(_M_node); } }; }
int main() { void* n = std::malloc(8); { std::list_model_008832a0 l; l._M_node = n; } bool ok = g_cleared == 1 && g_freed == n; { std::list_model_008832a0 l; l._M_node = 0; } ok = ok && g_cleared == 2 && g_freed == n; std::printf(ok ? "008832a0_TEST PASS ONREADFINISHED_OK\n" : "008832a0_TEST FAIL\n"); return ok ? 0 : 1; }
