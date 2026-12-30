// Behaviour test for 0x004E366B std::__destroy_aux<CFlash*>, linked with the row's object: the list of every element of the range goes by ~_List_base, from the first to the last.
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
extern "C" void __fastcall DestroyList(SList* self) { LOG('~', self, self->Node, 0); }
#pragma NAME("??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ", "@DestroyList@4")
extern "C" void __fastcall DestroyRange(void* first, void* last, const char*);
#pragma NAME("@DestroyRange@12", "??$__destroy_aux@PAVCFlash@NCreatureHitNotification@@@std@@YIXPAVCFlash@NCreatureHitNotification@@0ABU__false_type@0@@Z")

int main()
{
    static SNode head[8]; static struct { SList Geometry; long Frame; } a[8]; for (int k = 0; k < 8; ++k) { a[k].Geometry.Node = head + k; a[k].Frame = k; }
    for (int first = 0; first <= 7; ++first) for (int last = first; last <= 7; ++last) {
        g_case = first * 10 + last; g_calls = 0; DestroyRange(a + first, a + last, 0);
        CHECK(g_calls == last - first); for (int i = first; i < last; ++i) CHECK(IS(i - first, '~', a + i, head + i, 0));
        for (int j = 0; j < 8; ++j) CHECK(a[j].Geometry.Node == head + j && a[j].Frame == j);
    }
    puts("DESTROY_RANGE_OK");
    return 0;
}
