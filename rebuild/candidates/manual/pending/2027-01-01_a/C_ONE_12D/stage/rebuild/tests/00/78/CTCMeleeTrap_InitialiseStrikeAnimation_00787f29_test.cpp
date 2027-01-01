// Behaviour test for 0x00787F29 CTCMeleeTrap::InitialiseStrikeAnimation: links the row's object. The flag at +0x61 is set when one event name of the animation begins with the start identifier or is one of the two old begin names; end names do not clear it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??1?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ=@NamesGone@4")
#pragma comment(linker, "/alternatename:?GetEventNames@CManager@NAnimationEvents@@QBEXKAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z=@Names@16")
#pragma comment(linker, "/alternatename:?GetGameEventManager@NAnimationEvents@@YIAAVCManager@1@XZ=@Events@0")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nul")
#pragma comment(linker, "/alternatename:?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z=@Animation@12")
#pragma comment(linker, "/alternatename:?SECONDARY_STRIKE_EVENT_BEGIN_LEGACY@@3VCCharString@@B=_g_oldbegin2")
#pragma comment(linker, "/alternatename:?SECONDARY_STRIKE_EVENT_END_LEGACY@@3VCCharString@@B=_g_oldend2")
#pragma comment(linker, "/alternatename:?STRIKE_EVENT_BEGIN_LEGACY@@3VCCharString@@B=_g_oldbegin")
#pragma comment(linker, "/alternatename:?STRIKE_EVENT_END_IDENTIFIER@@3VCCharString@@B=_g_end")
#pragma comment(linker, "/alternatename:?STRIKE_EVENT_END_LEGACY@@3VCCharString@@B=_g_oldend")
#pragma comment(linker, "/alternatename:?STRIKE_EVENT_START_IDENTIFIER@@3VCCharString@@B=_g_start")
#pragma comment(linker, "/alternatename:@StrikeRow@12=?InitialiseStrikeAnimation@CTCMeleeTrap@@AAEXABVCAnimationEntry@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Text { const char* data; long length; }; struct Names { Text** first; Text** last; Text** room; };
extern "C" void __fastcall StrikeRow(unsigned char* self, int, const long* entry);
static Text g_t[6] = { { "STRIKE_START", 12 }, { "STRIKE_END", 10 }, { "Hit", 3 }, { "HitEnd", 6 }, { "Hit2", 4 }, { "HitEnd2", 7 } };
static unsigned char g_self[0x80]; static long g_entry[4] = { 77, 1, 2, 3 }; static Text** g_names; static int g_count, g_gone; static char g_manager, g_bank; static void* g_world[0x40];
extern "C" {
extern const char g_nul[1] = { 0 }; Text* g_start = &g_t[0]; Text* g_end = &g_t[1]; Text* g_oldbegin = &g_t[2]; Text* g_oldend = &g_t[3]; Text* g_oldbegin2 = &g_t[4]; Text* g_oldend2 = &g_t[5];
void* __fastcall Events() { return &g_manager; }
void __fastcall Names(void* m, int, unsigned long animation, struct Names* out) { WANT(m == &g_manager && animation == 77 && out->first == 0 && out->last == 0 && out->room == 0); out->first = g_names; out->last = out->room = g_names + g_count; }
void* __fastcall World(void* self) { WANT(self == g_self && g_self[0x61] == 0); return g_world; }
const void* __fastcall Animation(void* bank, int, unsigned long index) { WANT(bank == &g_bank && index == 77); return 0; }
void __fastcall NamesGone(struct Names* names) { WANT(names->first == g_names && names->last == g_names + g_count); ++g_gone; }
}
static int Run(const char* a, const char* b = 0)
{
    Text t[2] = { { a, a ? (long)strlen(a) : 0 }, { b, b ? (long)strlen(b) : 0 } }; Text* list[2] = { a ? &t[0] : 0, &t[1] }; g_names = list; g_count = b ? 2 : 1; g_gone = 0;
    memset(g_self, 0xee, sizeof g_self); StrikeRow(g_self, 0, g_entry); WANT(g_gone == 1 && g_self[0x60] == 0xee && g_self[0x62] == 0xee); return g_self[0x61];
}
int main()
{
    g_world[0x3c / 4] = &g_bank;
    WANT(Run("STRIKE_START") == 1); WANT(Run("STRIKE_START_LEFT") == 1); WANT(Run("STRIKE_STAR") == 0); WANT(Run("Hit") == 1); WANT(Run("Hit2") == 1); WANT(Run("Hit3") == 0); WANT(Run("HitEnd") == 0);
    WANT(Run("STRIKE_END") == 0); WANT(Run("HitEnd2") == 0); WANT(Run(0) == 0); WANT(Run("Hit", "HitEnd") == 1); WANT(Run("Step", "Hit2") == 1); WANT(Run("STRIKE_START", "STRIKE_END_LEFT") == 1);
    g_names = 0; g_count = 0; g_gone = 0; g_self[0x61] = 1; StrikeRow(g_self, 0, g_entry); WANT(g_self[0x61] == 0 && g_gone == 1);
    printf(g_bad ? "00787f29_TEST FAIL\n" : "00787f29_TEST PASS\n");
    return g_bad ? 1 : 0;
}
