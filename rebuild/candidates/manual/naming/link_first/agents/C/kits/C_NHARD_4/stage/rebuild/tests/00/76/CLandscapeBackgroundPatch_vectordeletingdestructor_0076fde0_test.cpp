// Behaviour test for 0x0076FDE0 std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> scalar deleting destructor, linked with the row's object: the list goes by ~_List_base, the object itself only when bit 0 of the flag is set; it is returned.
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
void __cdecl operator delete(void* p) { LOG('d', p, 0, 0); }
extern "C" void __fastcall DestroyList(SList* self) { LOG('~', self, self->Node, 0); }
#pragma NAME("??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ", "@DestroyList@4")
extern "C" void* __fastcall DeletingDestructor(void* self, void*, unsigned int flag);
#pragma NAME("@DeletingDestructor@12", "??_G?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAEPAXI@Z")

int main()
{
    static SNode head; SList object = { &head };
    for (int flag = 0; flag < 4; ++flag) {
        g_case = flag; g_calls = 0; void* r = DeletingDestructor(&object, 0, flag);
        CHECK(r == &object && g_calls == 1 + (flag & 1) && IS(0, '~', &object, &head, 0) && (!(flag & 1) || IS(1, 'd', &object, 0, 0)));
    }
    puts("PASS_0076fde0");
    return 0;
}
