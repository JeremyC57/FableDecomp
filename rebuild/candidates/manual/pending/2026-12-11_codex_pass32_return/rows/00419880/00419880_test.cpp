#include <cstdio>
#include <cstring>
#include <cstdlib>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_GLOBALCONSOLE_ABILITY_PASS32
#include "fable_string.h"
#include "engine/NGlobalConsole.h"

long CCharString::NoStrings = 0;
const char CCharString::NullChar = 0;
struct Counter : CCharString { static long value() {return NoStrings;} };
static const char* const enumerators[] = {
    "HERO_ABILITY_NULL", "HERO_ABILITY_FORCE_PUSH","HERO_ABILITY_TIME_SPELL",
    "HERO_ABILITY_ENFLAME_SPELL","HERO_ABILITY_PHYSICAL_SHIELD_SPELL","HERO_ABILITY_TURNCOAT_SPELL",
    "HERO_ABILITY_DRAIN_LIFE_SPELL","HERO_ABILITY_RAISE_DEAD_SPELL","HERO_ABILITY_BERSERK",
    "HERO_ABILITY_DOUBLE_STRIKE","HERO_ABILITY_SUMMON_SPELL","HERO_ABILITY_LIGHTNING_SPELL",
    "HERO_ABILITY_BATTLE_CHARGE","HERO_ABILITY_ASSASSIN_RUSH","HERO_ABILITY_HEAL_LIFE_SPELL",
    "HERO_ABILITY_GHOST_SWORD_SPELL","HERO_ABILITY_FIREBALL_SPELL","HERO_ABILITY_MULTI_ARROW",
    "HERO_ABILITY_DIVINE_WRATH_SPELL","HERO_ABILITY_UNHOLY_POWER_SPELL"
};
static unsigned cases=0, hits=0;
static void check(const char* supplied,long limit=-1) {
    CCharString input(supplied,limit);
    char bounded[96]={0};
    if(supplied) {
        unsigned n=unsigned(std::strlen(supplied));
        if(limit>=0 && unsigned(limit)<n) n=unsigned(limit);
        std::memcpy(bounded,supplied,n);
    }
    int expected=0;
    for(int id=1;id<=17;++id)
        if(id!=7 && std::strcmp(enumerators[id],bounded)==0) expected=id;
    if (int(NGlobalConsole::GetAbilityEnumFromString(input))!=expected || Counter::value()!=1) {
        std::printf("ability failure, length %ld input %s expected %d\n",limit,bounded,expected); std::exit(1);
    }
    ++cases;
    if (expected) ++hits;
}
int main() {
    check(0);check("");check("HERO_ABILITY");check("?");
    for(unsigned id=0;id<sizeof(enumerators)/sizeof(*enumerators);++id) {
        const char* text=enumerators[id];
        const unsigned n=unsigned(std::strlen(text));
        check(text);
        char buf[96];
        for(unsigned i=0;i<=n;++i) {
            check(text,long(i));
            std::strcpy(buf,text);
            buf[i]='x';buf[n+1]=0; check(buf);
            if(i<n) {
                buf[i]=char(0xff); check(buf);
                buf[i]=0;check(buf);
            }
        }
        std::strcpy(buf,text); std::strcat(buf,"suffix"); check(buf,n);
    }
    if(Counter::value()!=0) return 2;
    std::printf("%u console ability lookups, %u recognized\n00419880_TEST PASS\n",cases,hits);
    return 0;
}
