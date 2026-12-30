// Behaviour test for 0x00770AC0 CTCWeaponTrail::~CTCWeaponTrail, linked with the row's object: the members go from the last to the first: projectile trail (+0x60), names (+0x54), trails (+0x48), inactive ticks, active flags, handles (+0x20), projectile handle (+0x18), then CTCBase.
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
static char g_trail[0x64];                                               // CTCWeaponTrail
static void Put(int at, const void* value) { memcpy(g_trail + at, &value, 4); }
static long At(int at) { long v; memcpy(&v, g_trail + at, 4); return v; }
struct SHandle { void** Table; void* Primitive; };
struct SCounted { void** Table; long Count; };
static void __fastcall DestroyHandle(SHandle* self, void*, int flag) { LOG('H', self, flag, 0); }
static void* g_handleTable[1] = { (void*)DestroyHandle };
static void __fastcall Delete(SCounted* self) { LOG('X', self, self->Count, 0); }
static void __fastcall OnlyHolder(SCounted* self, void*, void* handle) { LOG('O', self, handle, self->Count); }
static void __fastcall Unused(void*) { LOG('?', 0, 0, 0); }
static void* g_countedTable[4] = { (void*)Unused, (void*)Delete, (void*)Unused, (void*)OnlyHolder };
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall DestroyList(SList* self) { LOG('~', self, self->Node, 0); }
#pragma NAME("??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ", "@DestroyList@4")
extern "C" void __fastcall DestroyRange(void* first, void* last, const char&) { LOG('R', first, last, 0); }
#pragma NAME("??$__destroy_aux@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@0ABU__false_type@0@@Z", "@DestroyRange@12")
#pragma NAME("?__destroy_aux@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@1@0ABU__false_type@1@@Z", "@DestroyRange@12")
extern "C" void __fastcall DestroyNames(void* self) { LOG('N', self, 0, 0); }
#pragma NAME("??1?$vector@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAE@XZ", "@DestroyNames@4")
extern "C" void __fastcall DestroyBase(void* self) { LOG('P', self, 0, 0); }
#pragma NAME("??1CBaseClass@@UAE@XZ", "@DestroyBase@4")
extern "C" void __fastcall DestroyTC(void* self) { LOG('T', self, 0, 0); }
#pragma NAME("??1CTCBase@@UAE@XZ", "@DestroyTC@4")
extern "C" void HandleSlot() { }                                         // the entry of the handle's table, which the row only stores
#pragma NAME("??_ECEnginePrimitiveHandle@@UAEPAXI@Z", "_HandleSlot")
extern "C" void __fastcall Destroy(void* self);
#pragma NAME("@Destroy@4", "??1CTCWeaponTrail@@UAE@XZ")

int main()
{
    static SHandle handles[4]; static SCounted counted; static SNode head;
    for (int n = 0; n <= 3; ++n) for (int count = 0; count <= 2; ++count) for (int room = 0; room < 2; ++room) {
        g_case = n * 100 + count * 10 + room; g_calls = 0; memset(g_trail, 0x5a, sizeof g_trail); int i, k = 0;
        for (i = 0; i < 4; ++i) handles[i].Table = g_handleTable;
        char buffer[4][4]; for (i = 0; i < 4; ++i) buffer[i][0] = 0;
        Put(0x60, &head); Put(0x48, room ? buffer[0] : 0); Put(0x4c, buffer[0] + 1); Put(0x3c, room ? buffer[1] : 0); Put(0x30, room ? buffer[2] : 0);
        Put(0x20, n ? handles : 0); Put(0x24, n ? handles + n : 0); counted.Table = g_countedTable; counted.Count = count; Put(0x1c, count ? &counted : 0);
        Destroy(g_trail);
        CHECK(IS(k, '~', g_trail + 0x60, &head, 0)); ++k; CHECK(IS(k, 'N', g_trail + 0x54, 0, 0)); ++k; CHECK(IS(k, 'R', room ? buffer[0] : 0, buffer[0] + 1, 0)); ++k;
        if (room) for (i = 0; i < 3; ++i, ++k) CHECK(IS(k, 'F', buffer[i], 0, 0));
        for (i = 0; i < n; ++i, ++k) CHECK(IS(k, 'H', handles + i, 0, 0));
        if (n) { CHECK(IS(k, 'F', handles, 0, 0)); ++k; }
        if (count == 1) { CHECK(IS(k, 'O', &counted, g_trail + 0x18, 1)); ++k; CHECK(IS(k, 'X', &counted, 0, 0)); ++k; }    // the only holder: the primitive hears of it, then it goes
        if (count) CHECK(counted.Count == count - 1);
        CHECK(IS(k, 'P', g_trail + 0x18, 0, 0)); ++k; CHECK(IS(k, 'T', g_trail, 0, 0) && g_calls == k + 1);
        CHECK(At(0x1c) == 0 && At(0) == 0x5a5a5a5a);                    // the class table of the trail is not written
    }
    puts("00770ac0_TEST PASS");
    return 0;
}
