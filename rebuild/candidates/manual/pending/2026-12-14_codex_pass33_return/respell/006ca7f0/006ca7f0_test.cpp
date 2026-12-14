#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CIEngine.h"


static unsigned long heroMorph[64], engineData[8];
static CIEngine* engine = reinterpret_cast<CIEngine*>(engineData);
static CTCAppearanceMorphBase* active = reinterpret_cast<CTCAppearanceMorphBase*>(heroMorph);
static unsigned long word(const void* p) { return reinterpret_cast<unsigned long>(p); }

bool g_bTextureMorphsEnabled;
static unsigned long morphs[6], heroTable[30], engineTable[85];
static unsigned stage;
static const std::set<long>* wantedSet;
static bool wantedFlag;
static float wantedFloat;
static void FABLE_FASTCALL refresh(CTCAppearanceMorphBase* self, void*)
{
    assert(self == active && stage == 0);
    ++stage;
}
static void* FABLE_FASTCALL current(const CTCAppearanceMorphBase* self, void*)
{
    assert(self == active && stage == 1);
    ++stage;
    return morphs;
}
static void FABLE_FASTCALL consume(CIEngine* self, void*, const void* source,
                                  bool force, float amount, const std::set<long>* entries)
{
    assert(self == engine && stage == 2);
    assert(source == morphs+3 && force == wantedFlag && entries == wantedSet && amount == wantedFloat);
    ++stage;
}
static void connect()
{
    heroTable[28] = reinterpret_cast<unsigned long>(&refresh);
    heroTable[29] = reinterpret_cast<unsigned long>(&current);
    engineTable[60] = reinterpret_cast<unsigned long>(&consume);
    heroMorph[0] = word(heroTable);
    engineData[0] = word(engineTable);
}

int main()
{
    connect();
    unsigned long entries[3] = {0};
    for (unsigned seed=0; seed<8192; ++seed) {
        stage = 0;
        wantedSet = seed&1 ? reinterpret_cast<const std::set<long>*>(entries) : 0;
        wantedFlag = (seed&2) != 0;
        wantedFloat = (int(seed)-4000)/64.0f;
        g_bTextureMorphsEnabled = (seed&4) != 0;
        active->UploadTextureMorphsToEngine(*engine, wantedSet, wantedFlag, wantedFloat);
        assert(stage == (g_bTextureMorphsEnabled ? 3u : 0u));
    }
    puts("006ca7f0_TEST PASS 8192 enabled and disabled virtual updates, set, force and amount cases");
    return 0;
}
