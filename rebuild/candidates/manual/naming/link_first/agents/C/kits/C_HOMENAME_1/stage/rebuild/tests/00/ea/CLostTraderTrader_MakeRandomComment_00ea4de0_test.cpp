// Behaviour test for 0x00EA4DE0: CLostTraderTrader::MakeRandomComment() -- the trader says the next line, after the sixth one of the first five by chance
// Each number from 0 to 9 and the largest one, with the thread ending or not. The random number is the one of the same C library, taken before with the same seed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* trader);
#pragma comment(linker, "/alternatename:@Function@4=?MakeRandomComment@CLostTraderTrader@CV_LostTraderScript@NScript@@AAEXXZ")

static int g_strings, g_terminating, g_asked;
extern "C" void* __fastcall String(const char** string, void*, const char* text, long length) { ++g_strings; CHECK(length == -1); string[0] = text; return string; }
extern "C" void __fastcall StringGone(const char** string) { --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@String@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@4")
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }

static char g_trader[0x40], g_hero[4]; static void* g_gameTable[0x5C0 / 4]; static void* g_game[1]; static const char* g_line; static long g_conversation;
extern "C" bool __fastcall IsActiveThreadTerminating(void* trader) { Log("ending?"); CHECK(trader == g_trader && At<unsigned long>(g_trader, 0x28) != 6); ++g_asked; return g_terminating != 0; }
static long __fastcall AddNewConversation(void* game, void*, void* thing, bool a, bool b) { Log("conversation"); CHECK(game == g_game && thing == g_trader + 8 && !a && !b); return g_conversation; }
static void* __fastcall GetHero(void* game) { Log("hero"); CHECK(game == g_game); return g_hero; }
static void __fastcall AddPersonToConversation(void* game, void*, long conversation, void* person) { Log("person"); CHECK(game == g_game && conversation == g_conversation && person == g_hero); }
static void __fastcall AddLineToConversation(void* game, void*, long conversation, const char** text, bool a, void* from, void* to) { Log("line"); CHECK(game == g_game && conversation == g_conversation && !a && from == g_trader + 8 && to == g_hero && g_strings == 1); g_line = text[0]; }
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@IsActiveThreadTerminating@4")
int main()
{
    static const char* lines[] = { "QUICK", "FOLLOW", "SCARY", "STUPID", "BROTHER", "BANTER" }; int i; for (i = 0; i < 0x5C0 / 4; ++i) g_gameTable[i] = (void*)Wrong; g_game[0] = g_gameTable;
    g_gameTable[0x5B0 / 4] = (void*)AddNewConversation; g_gameTable[0x118 / 4] = (void*)GetHero; g_gameTable[0x5B4 / 4] = (void*)AddPersonToConversation; g_gameTable[0x5B8 / 4] = (void*)AddLineToConversation;
    for (int n = 0; n < 12; ++n) for (g_terminating = 0; g_terminating < 2; ++g_terminating) for (int seed = 1; seed < 30; ++seed) {
        unsigned long comment = n == 11 ? 0xFFFFFFF0ul : n; char want[sizeof g_trader], text[80]; memset(g_trader, 0x5A, sizeof g_trader); At<void*>(g_trader, 4) = g_game; At<unsigned long>(g_trader, 0x28) = comment; memcpy(want, g_trader, sizeof want);
        srand(seed); int chance = rand() % 5; srand(seed); g_line = 0; g_asked = 0; g_conversation = 700 + n; bool random = comment > 5, stop = random && g_terminating;
        Function(g_trader); EXPECT(stop ? "ending? " : random ? "ending? conversation hero person hero line " : "conversation hero person hero line ");
        sprintf(text, "TEXT_QST_042_LOSTTRADER_%s", lines[random ? chance : comment]); CHECK(stop ? !g_line : g_line && !strcmp(g_line, text)); At<unsigned long>(want, 0x28) = random && !stop ? 6 : comment + 1; CHECK(g_strings == 0 && !memcmp(want, g_trader, sizeof want));
    }
    printf(g_fails ? "00ea4de0_TEST FAIL\n" : "00ea4de0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
