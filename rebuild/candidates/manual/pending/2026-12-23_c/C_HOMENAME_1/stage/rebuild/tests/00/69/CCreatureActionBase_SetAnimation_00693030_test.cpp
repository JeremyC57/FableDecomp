// Behaviour test for 0x00693030: CCreatureActionBase::SetAnimation(animation, duration, action fraction) -- a copy of the entry, and the times of the action from it
// Every call in its order, the times in frames (from the duration, or from the animation when the duration is negative), the delay added to both, the two lower limits, and the bytes that stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* action, void* edx, const long* animation, float duration, float fraction);
#pragma comment(linker, "/alternatename:@Function@20=?SetAnimation@CCreatureActionBase@@IAEXABVCAnimationEntry@@MM@Z")
static char g_action[0x100], g_creature[8], g_world[0x80], g_bank[4], g_info[4]; static long g_block[4]; static long g_delay, g_entryDelay; static float g_duration; extern "C" { long g_fps; }
static struct { void* Table; long Count; } g_shared;
void* operator new(unsigned int size) { Log("new"); CHECK(size == 16); return g_block; }
void operator delete(void*) { CHECK(false); }
extern "C" void __fastcall Reset(void* pointer, void*, void* entry) { Log("reset"); CHECK(pointer == g_action + 0x74 && entry == g_block); At<void*>(pointer, 0) = entry; }
extern "C" long __fastcall GetDelayTime(void* entry) { Log("entrydelay"); CHECK(entry == g_block); return g_entryDelay; }
extern "C" void* __fastcall GetPItem(void* pointer) { Log("item"); CHECK(pointer == g_action + 8); return g_creature; }
extern "C" float __fastcall GetAnimDuration(void* creature, void*, long index) { Log("duration"); CHECK(creature == g_creature && index == 501); return g_duration; }
extern "C" void* __fastcall PeekWorld(void* thing) { Log("world"); CHECK(thing == g_creature); return g_world; }
extern "C" void* __fastcall PeekAnimation(void* bank, void*, unsigned long index) { Log("animation"); CHECK(bank == g_bank && index == 501); return g_info; }
extern "C" void __fastcall BeginLoading(void* info, void*, bool wait) { Log("load"); CHECK(info == g_info && !wait); }
static long __fastcall GetAnimDelayTime(void* action) { Log("delay"); CHECK(action == g_action); return g_delay; }
static void __fastcall Wrong(void*) { CHECK(false); }
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCAnimationEntry@@@@QAEXPAVCAnimationEntry@@@Z=@Reset@12")
#pragma comment(linker, "/alternatename:?GetDelayTime@CAnimationEntry@@QBEJXZ=@GetDelayTime@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?GetAnimDuration@CThingCreatureBase@@QBEMJ@Z=@GetAnimDuration@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CThing@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z=@PeekAnimation@12")
#pragma comment(linker, "/alternatename:?BeginLoading@C3DAnimationInfo@@QBEX_N@Z=@BeginLoading@12")
int main()
{
    static const float durations[] = { -1.0f, 0.0f, 0.01f, 2.5f, 40.0f }, fractions[] = { 0.0f, 0.25f, 0.5f, 1.0f, -0.5f }; static const long delays[] = { 0, 7, -3, -200 };
    void* table[12]; for (int i = 0; i < 12; ++i) table[i] = (void*)Wrong; table[6] = (void*)GetAnimDelayTime; At<void*>(g_world, 0x3C) = g_bank;
    for (int d = 0; d < 5; ++d) for (int f = 0; f < 5; ++f) for (int y = 0; y < 4; ++y) for (int fps = 25; fps <= 30; fps += 5) for (int own = 0; own < 2; ++own) {
        long animation[4] = { 501, 502, 503, own ? (long)&g_shared : 0 }; g_shared.Count = 3; g_fps = fps; g_delay = delays[y]; g_entryDelay = 900 + y; g_duration = 1.75f; char want[sizeof g_action];
        memset(g_action, 0x5A, sizeof g_action); At<void*>(g_action, 0) = table; memcpy(want, g_action, sizeof want); memset(g_block, 0xCD, sizeof g_block);
        Function(g_action, 0, animation, durations[d], fractions[f]);
        EXPECT(durations[d] < 0 ? "new reset entrydelay item duration delay delay item world animation load " : "new reset entrydelay delay delay item world animation load ");
        long total = (long)((double)(durations[d] < 0 ? g_duration : durations[d]) * fps), action = (long)((double)total * fractions[f]); total += g_delay; action += g_delay; if (total < 1) total = 1; if (action < 0) action = 0;
        At<long>(want, 0x10) = total; At<long>(want, 0x14) = action; At<long>(want, 0x18) = g_entryDelay; At<void*>(want, 0x74) = g_block; CHECK(!memcmp(want, g_action, sizeof want));
        CHECK(!memcmp(g_block, animation, sizeof animation) && g_shared.Count == 3 + own);                                                      // the copy, and one owner more of what it shares
    }
    printf(g_fails ? "00693030_TEST FAIL\n" : "00693030_TEST PASS\n");
    return g_fails ? 1 : 0;
}
