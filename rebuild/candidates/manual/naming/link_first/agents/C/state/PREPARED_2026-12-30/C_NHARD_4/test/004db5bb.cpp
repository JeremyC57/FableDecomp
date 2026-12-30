// Behaviour test for 0x004DB5BB std::_List_base<CWeaponTrailEntry>::~_List_base, linked with the row's object: clear, then the head node is freed; without a head nothing is freed.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SNode { SNode* Next; SNode* Prev; float Data[7]; };                // 0x24 bytes: a trail entry between its two links
struct SList { SNode* Node; };
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall ClearList(SList* self) { LOG('C', self, self->Node, 0); }
#pragma NAME("?clear@?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAEXXZ", "@ClearList@4")
extern "C" void __fastcall DestroyList(SList* self);
#pragma NAME("@DestroyList@4", "??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ")

int main()
{
    static SNode head; SList list = { &head }; g_calls = 0;
    DestroyList(&list); CHECK(g_calls == 2 && IS(0, 'C', &list, &head, 0) && IS(1, 'F', &head, 0, 0));
    g_calls = 0; list.Node = 0; DestroyList(&list); CHECK(g_calls == 1 && IS(0, 'C', &list, 0, 0));
    puts("004db5bb_TEST PASS");
    return 0;
}
