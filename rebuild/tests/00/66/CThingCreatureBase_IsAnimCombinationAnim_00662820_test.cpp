// Behaviour test of 0x00662820, CThingCreatureBase::IsAnimCombinationAnim(long) const, run on the row's own object.
// Expected from the code of Fable.exe: an id of 0 or less gives false without any call. A positive id goes to the mesh bank at +0x3C of the creature's world, and the answer of the
// animation that the bank returns is the result.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static char g_creature[4], g_bank[4], g_animation[4]; static void* g_world[16]; static long g_id; static bool g_answer; static char g_calls[8]; static int g_count, g_fails; static jmp_buf g_before, g_after;
static void Did(char what, bool good) { if (g_count < 7) g_calls[g_count++] = good ? what : '!'; g_calls[g_count] = 0; }
extern "C" void* __fastcall World(void* self) { Did('w', self == g_creature); return g_world; }
extern "C" void* __fastcall Animation(void* self, int, unsigned long id) { Did('a', self == g_bank && id == (unsigned long)g_id); return g_animation; }
extern "C" bool __fastcall Combination(void* self) { Did('c', self == g_animation); return g_answer; }
extern "C" bool __fastcall Function(void* self, int, long id);
#pragma comment(linker, "/alternatename:?PeekWorld@CThing@@IBEABVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z=@Animation@12")
#pragma comment(linker, "/alternatename:?IsCombinationAnimation@C3DAnimationInfo@@QBE_NXZ=@Combination@4")
#pragma comment(linker, "/alternatename:@Function@12=?IsAnimCombinationAnim@CThingCreatureBase@@QBE_NJ@Z")
int main()
{
    static const long ids[7] = { 1, 0, -1, 7, 0x7FFFFFFF, (long)0x80000000, 300 };
    for (int i = 0; i < 16; ++i) g_world[i] = g_creature; g_world[15] = g_bank;
    for (int run = 0; run < 14; ++run) {
        g_id = ids[run % 7]; g_answer = run >= 7; g_count = 0; g_calls[0] = 0; bool result;
        setjmp(g_before); result = Function(g_creature, 0, g_id); setjmp(g_after);
        if (result != (g_id > 0 && g_answer) || strcmp(g_calls, g_id > 0 ? "wac" : "") || memcmp(g_before, g_after, 20)) { ++g_fails; printf("id %ld: %d, calls %s\n", g_id, result, g_calls); }
    }
    printf(g_fails ? "00662820_TEST FAIL\n" : "00662820_TEST PASS\n"); return g_fails ? 1 : 0;
}
