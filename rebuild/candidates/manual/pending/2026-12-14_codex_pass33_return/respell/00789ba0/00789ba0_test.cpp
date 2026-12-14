#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_GETSHOTBUILDUPTIME_OUT_OF_LINE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CHeroCombatDef.h"
#include <stdio.h>
#include <string.h>
int main()
{
    unsigned long state[(sizeof(CTCHeroRangedAttacks)+3)/4], def[(sizeof(CHeroCombatDef)+3)/4];
    for (int i=0;i<512;++i) {
        memset(state,255-(i&255),sizeof(state));
        memset(def,i&255,sizeof(def));
        state[4]=reinterpret_cast<unsigned long>(def);
        bool expected=i>=256;
        reinterpret_cast<unsigned char*>(def)[0x136]=expected;
        const CTCHeroRangedAttacks* subject=reinterpret_cast<const CTCHeroRangedAttacks*>(state);
        if (subject->IsUsingProjectileTargetingAnalogueZoom()!=expected) return 1;
    }
    puts("512 profile images");
    puts("00789ba0_TEST PASS");
    return 0;
}
