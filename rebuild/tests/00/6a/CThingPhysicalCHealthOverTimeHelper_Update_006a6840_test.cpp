#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_INTERNALMODIFYHEALTH
#define FABLE_RETAIL_HEALTH_HELPER_UPDATE_PASS33
#include "fable_string.h"
#include "engine/CThingPhysical.h"
FABLE_STATIC_ASSERT_AT(14, sizeof(CThingPhysical::CHealthOverTimeHelper) == 8);

typedef CThingPhysical::CHealthOverTimeHelper Effect;
static Effect* active;
static CThingPhysical* recipient;
static float applied;
static bool flag;
static int calls;
static Effect observed;

inline void CThingPhysical::InternalModifyHealth(float change, bool allowDeath)
{
    ++calls;
    recipient = this;
    applied = change;
    flag = allowDeath;
    observed = *active;
}

typedef void (CThingPhysical::*Modify)(float,bool);
static Modify observe;
template<Modify fn> struct Access {
    struct Init { Init() { observe=fn; } };
    static Init init;
};
template<Modify fn> typename Access<fn>::Init Access<fn>::init;
template struct Access<&CThingPhysical::InternalModifyHealth>;

int main()
{
    union Storage { double aligned; unsigned char data[sizeof(CThingPhysical)]; } storage;
    CThingPhysical& actor = *reinterpret_cast<CThingPhysical*>(storage.data);
    Effect effect;
    active = &effect;
    effect.HealthLeftToAdd=3; effect.FramesLeftForAddingHealth=2;
    if (!observe) return 4;
    (actor.*observe)(-1.5f,false);
    if (calls!=1 || recipient!=&actor || flag || applied!=-1.5f || observed.FramesLeftForAddingHealth!=2) return 5;
    for (int i = -64; i <= 64; ++i) {
        for (long frames = 1; frames <= 64; ++frames) {
            const float amount = i * 3.125f;
            effect.HealthLeftToAdd = amount;
            effect.FramesLeftForAddingHealth = frames;
            float part = amount / frames;
            float left = amount - part;
            calls = 0;
            flag = false;
            effect.Update(actor);
            if (calls != 1 || recipient != &actor || !flag || applied != part) return 1;
            if (observed.HealthLeftToAdd != amount || observed.FramesLeftForAddingHealth != frames) return 2;
            if (effect.FramesLeftForAddingHealth != frames - 1 || effect.HealthLeftToAdd != left) return 3;
        }
    }
    puts("006a6840_TEST PASS");
    return 0;
}
