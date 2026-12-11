// Original NScript arena round-to-fanfare mapping at 0x00F14270.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/EMusicSetType.h"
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
