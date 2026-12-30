// Behaviour test for 0x00770D60 std::vector<std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::resize, linked with the row's object: an empty list is made for the time of the call; fewer elements: erase of the end, else _M_fill_insert at the end with the missing count and the empty list.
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
typedef SList E;
struct SVector { E* Start; E* Finish; E* End; };
static const E* g_value;
extern "C" void __fastcall DestroyList(SList* self) { LOG('~', self, self->Node, 0); }
#pragma NAME("??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ", "@DestroyList@4")
extern "C" E* __fastcall Erase(SVector* self, void*, E* first, E* last) { LOG('E', first, last, 0); return self ? first : 0; }
#pragma NAME("?erase@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@QAEPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@PAV32@0@Z", "@Erase@16")
extern "C" void __fastcall FillInsert(SVector* self, void*, E* place, unsigned int n, const E& value) { LOG('I', place, n, value.Node); g_value = self ? &value : 0; }
#pragma NAME("?_M_fill_insert@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@QAEXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@IABV32@@Z", "@FillInsert@20")
extern "C" void __fastcall Resize(SVector* self, void*, unsigned int n);
#pragma NAME("@Resize@12", "?resize@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@QAEXI@Z")

int main()
{
    static E a[8]; SVector v;
    for (int n = 0; n <= 7; ++n) for (int to = 0; to <= 9; ++to) {
        g_case = n * 10 + to; g_calls = 0; v.Start = a; v.Finish = a + n; v.End = a + 8; g_value = 0; Resize(&v, 0, to);
        CHECK(g_calls == 2 && v.Start == a && v.Finish == a + n && v.End == a + 8 && g_call[1].What == '~' && _msize((void*)g_call[1].B) == sizeof(SNode));
        SNode* node = (SNode*)g_call[1].B; CHECK(node->Next == node && node->Prev == node);
        if (to < n) CHECK(IS(0, 'E', a + to, a + n, 0)); else CHECK(IS(0, 'I', a + n, to - n, node) && g_call[1].A == (long)g_value);
    }
    puts("00770d60_TEST PASS");
    return 0;
}
