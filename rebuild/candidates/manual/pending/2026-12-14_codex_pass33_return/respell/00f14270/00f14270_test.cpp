#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <limits.h>
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_ARENA_ORIGINAL_GETTER_CHAIN_PASS25
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
// The gift lookup calls CDefString::GetString out of line.
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include <stdlib.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CRGBColour.h"
#include "engine/EMusicSetType.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_ArenaScript.h"

static int check(int index)
{
    typedef NScript::CQ_ArenaScript Script;
    static double storage[(sizeof(Script)+sizeof(double)-1)/sizeof(double)];
    Script* owner = reinterpret_cast<Script*>(storage);
    int expected = MUSIC_SET_ARENA_FANFARE_01;
    if (index >= 0 && index < 10) expected += index;
    return int(owner->GetFanfareMusic(index)) == expected;
}
int main()
{
    for (int i = -4096; i < 4096; ++i)
        if (!check(i)) return 1;
    if (!check(INT_MIN) || !check(INT_MAX)) return 2;
    puts("8194 arena fanfare cases\n00f14270_TEST PASS");
    return 0;
}
