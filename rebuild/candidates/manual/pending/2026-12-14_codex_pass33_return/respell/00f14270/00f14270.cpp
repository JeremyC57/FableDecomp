// Leaf: ?GetFanfareMusic@CQ_ArenaScript@NScript@@QAE?AW4EMusicSetType@@H@Z
// Flags: /O2 /Oy /W3
// FableWin 0364EE40 and Ego_r 00CE5F30. Same signature as caller 00F0FB70.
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

EMusicSetType NScript::CQ_ArenaScript::GetFanfareMusic(int round)
{
    switch (round) {
    case 0: return MUSIC_SET_ARENA_FANFARE_01;
    case 1: return MUSIC_SET_ARENA_FANFARE_02;
    case 2: return MUSIC_SET_ARENA_FANFARE_03;
    case 3: return MUSIC_SET_ARENA_FANFARE_04;
    case 4: return MUSIC_SET_ARENA_FANFARE_05;
    case 5: return MUSIC_SET_ARENA_FANFARE_06;
    case 6: return MUSIC_SET_ARENA_FANFARE_07;
    case 7: return MUSIC_SET_ARENA_FANFARE_08;
    case 8: return MUSIC_SET_ARENA_FANFARE_09;
    case 9: return MUSIC_SET_ARENA_FANFARE_10;
    }
    return MUSIC_SET_ARENA_FANFARE_01;
}
