// Behaviour test for 0x0066FA50 CTCCoopSpirit::SetMasterPlayer: the player's address goes to Master (+0x24), nothing else changes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#define FABLE_RETAIL_CTCCOOPSPIRIT_SETMASTERPLAYER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCCoopSpirit.h"
#include <stdio.h>
#include <string.h>

static int Check(int condition, const char* message)
{
    if (!condition)
        printf("FAIL: %s\n", message);
    return condition;
}

int main()
{
    unsigned long words[sizeof(CTCCoopSpirit) / 4 + 1];
    unsigned long first = 1, second = 2;
    memset(words, 0x5a, sizeof(words));
    CTCCoopSpirit* spirit = reinterpret_cast<CTCCoopSpirit*>(words);
    int ok = 1;

    spirit->SetMasterPlayer(reinterpret_cast<const CPlayer&>(first));
    ok &= Check(words[9] == reinterpret_cast<unsigned long>(&first), "the setter must store the player at offset 0x24");
    spirit->SetMasterPlayer(reinterpret_cast<const CPlayer&>(second));
    ok &= Check(words[9] == reinterpret_cast<unsigned long>(&second), "the setter must replace an existing player");
    for (unsigned long i = 0; i < sizeof(words) / 4; ++i)
        if (i != 9)
            ok &= Check(words[i] == 0x5a5a5a5a, "the setter must keep the other members");

    if (!ok)
        return 1;
    // the pass line of build_candidates.ps1, which keeps the row's first name
    puts("PASS CObservable::AddExclusiveObserver 0x0066FA50");
    return 0;
}
