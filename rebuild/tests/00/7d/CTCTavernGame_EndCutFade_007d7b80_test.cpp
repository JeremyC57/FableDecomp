// Behaviour test for 0x007D7B80 CTCTavernGameSpotTheAddition::NewRound: the base NewRound runs first, then SetState(0x27), both on the same object. The two
// callees are recorders of the shared header's names.
#include <cstdio>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include <stddef.h>   // wchar_t = unsigned short under VC7.1 without /Zc:wchar_t
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTCTavernGameSpotTheAddition.h"

static int g_order[4];
static int g_calls = 0;
static CTCTavernGame* g_game[4];
static long g_state = -1;
void CTCTavernGame::NewRound() { g_game[g_calls] = this; g_order[g_calls++] = 1; }
void CTCTavernGame::SetState(ETavernGameStates state) { g_game[g_calls] = this; g_order[g_calls++] = 2; g_state = (long)state; }

int main()
{
    static double storage[(sizeof(CTCTavernGameSpotTheAddition) + 7) / 8];   // raw memory: NewRound reads no member
    CTCTavernGameSpotTheAddition* game = (CTCTavernGameSpotTheAddition*)storage;
    game->CTCTavernGameSpotTheAddition::NewRound();
    bool ok = g_calls == 2 && g_order[0] == 1 && g_order[1] == 2 && g_state == 0x27 && g_game[0] == game && g_game[1] == game;
    std::printf(ok ? "007d7b80_TEST PASS\n" : "007d7b80_TEST FAIL\n");
    return ok ? 0 : 1;
}
