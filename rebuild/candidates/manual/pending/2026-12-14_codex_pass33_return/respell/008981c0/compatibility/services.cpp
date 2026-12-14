#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#define FABLE_RETAIL_HERO_ACTIVATE_PASS33
#define FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS
#define FABLE_TEST_NATIVE_TATTOO
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_SCRIPT_HERO_TATTOO_PASS33
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CSymbolMap.h"

static unsigned long component[48], display[24], engineData[8], heroMorph[64];
static CIEngine* engine = reinterpret_cast<CIEngine*>(engineData);
static CTCHeroMorph* active = reinterpret_cast<CTCHeroMorph*>(heroMorph);
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(component);
static unsigned long word(const void* p) { return reinterpret_cast<unsigned long>(p); }

static void scene()
{
    component[10] = word(display);
    display[11] = word(engine);
}

static unsigned long game[56], players[64], player[256], actor[160], spawned[160];
static unsigned long physics[8], physicsTable[97];
static CGameDefinitionManager* defs = reinterpret_cast<CGameDefinitionManager*>(game);
static CThingPlayerCreature* controlled;
static CThingObject* nextTattoo;
static C3DVector facing(1,0,0), position(0,0,0);
static const CCharString* requested;
static long indexExpected, playerExpected;
static unsigned queries, playerQueries, turned, posReads, spawnCalls, attached, killed, scripts;
static bool loseComponent, die;

template<> void CBasicString<char>::SetString(const char* text,unsigned long n)
{
    PData = const_cast<char*>(text);
    StringLength = n;
    DataLength = n+1;
}
CCharString::CCharString(const char* text,long length)
    : PStringData(new CCharStringData(text,strlen(text)))
{
    assert(length==-1);
    if (!*text) ++scripts;
}
CCharString::~CCharString() { delete PStringData; }
const char CCharString::NullChar=0;

#ifndef FABLE_TEST_NATIVE_TATTOO
const CGameDefinitionManager& CMainGameComponent::PeekDefinitionManager() const
{
    assert(word(this) == word(component));
    return *defs;
}
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const
{
    assert(this == defs && &name == requested);
    ++queries;
    return indexExpected;
}
#endif
CPlayer& CPlayerManager::GetMainPlayer()
{
    assert(word(this)==word(players));
    ++playerQueries;
    return *reinterpret_cast<CPlayer*>(player);
}
CThingPlayerCreature* CPlayer::GetPControlledCreature() const
{
    assert(word(this)==word(player));
    return controlled;
}
static C3DVector* FABLE_FASTCALL direction(const CTCPhysicsBase* self, void*, C3DVector* result)
{
    assert(word(self)==word(physics) && !turned);
    ++turned;
    *result = facing;
    return result;
}
const C3DVector& CThing::GetPos() const
{
    assert(this == controlled && turned==1);
    ++posReads;
    return position;
}
CThingObject* FABLE_FASTCALL CThingObject::Create(long index, const C3DVector& pos, long owner,
                        const CRightHandedSet* orientation, unsigned long flags, const CCharString& script)
{
    assert(index==indexExpected && owner==playerExpected && !orientation && !flags);
    assert(!*script.GetAsCharArray() && posReads==1 && scripts==1);
    assert(pos.X == position.X+2*facing.X && pos.Y == position.Y+2*facing.Y && pos.Z == position.Z+2*facing.Z);
    ++spawnCalls;
    return nextTattoo;
}
void CTCHeroMorph::AddTattoo(const CThing& object)
{
    assert(this==active && &object==nextTattoo && !attached);
    ++attached;
    if (die) reinterpret_cast<unsigned char*>(actor)[0x91] |= 1;
    if (loseComponent) actor[8] &= ~8ul;
}
void CThing::Kill(bool immediate)
{
    assert(this==nextTattoo && !immediate);
    ++killed;
}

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

static unsigned initial;
void CTCHeroMorph::InitialiseCustomTattoos() const
{
    assert(this == active && !initial);
    assert(reinterpret_cast<const unsigned char*>(this)[0x3d] == 1);
    ++initial;
}
extern const unsigned long CRC32TAB[256] = {
  0x0UL, 0x77073096UL, 0xee0e612cUL, 0x990951baUL, 0x76dc419UL, 0x706af48fUL, 0xe963a535UL, 0x9e6495a3UL,
  0xedb8832UL, 0x79dcb8a4UL, 0xe0d5e91eUL, 0x97d2d988UL, 0x9b64c2bUL, 0x7eb17cbdUL, 0xe7b82d07UL, 0x90bf1d91UL,
  0x1db71064UL, 0x6ab020f2UL, 0xf3b97148UL, 0x84be41deUL, 0x1adad47dUL, 0x6ddde4ebUL, 0xf4d4b551UL, 0x83d385c7UL,
  0x136c9856UL, 0x646ba8c0UL, 0xfd62f97aUL, 0x8a65c9ecUL, 0x14015c4fUL, 0x63066cd9UL, 0xfa0f3d63UL, 0x8d080df5UL,
  0x3b6e20c8UL, 0x4c69105eUL, 0xd56041e4UL, 0xa2677172UL, 0x3c03e4d1UL, 0x4b04d447UL, 0xd20d85fdUL, 0xa50ab56bUL,
  0x35b5a8faUL, 0x42b2986cUL, 0xdbbbc9d6UL, 0xacbcf940UL, 0x32d86ce3UL, 0x45df5c75UL, 0xdcd60dcfUL, 0xabd13d59UL,
  0x26d930acUL, 0x51de003aUL, 0xc8d75180UL, 0xbfd06116UL, 0x21b4f4b5UL, 0x56b3c423UL, 0xcfba9599UL, 0xb8bda50fUL,
  0x2802b89eUL, 0x5f058808UL, 0xc60cd9b2UL, 0xb10be924UL, 0x2f6f7c87UL, 0x58684c11UL, 0xc1611dabUL, 0xb6662d3dUL,
  0x76dc4190UL, 0x1db7106UL, 0x98d220bcUL, 0xefd5102aUL, 0x71b18589UL, 0x6b6b51fUL, 0x9fbfe4a5UL, 0xe8b8d433UL,
  0x7807c9a2UL, 0xf00f934UL, 0x9609a88eUL, 0xe10e9818UL, 0x7f6a0dbbUL, 0x86d3d2dUL, 0x91646c97UL, 0xe6635c01UL,
  0x6b6b51f4UL, 0x1c6c6162UL, 0x856530d8UL, 0xf262004eUL, 0x6c0695edUL, 0x1b01a57bUL, 0x8208f4c1UL, 0xf50fc457UL,
  0x65b0d9c6UL, 0x12b7e950UL, 0x8bbeb8eaUL, 0xfcb9887cUL, 0x62dd1ddfUL, 0x15da2d49UL, 0x8cd37cf3UL, 0xfbd44c65UL,
  0x4db26158UL, 0x3ab551ceUL, 0xa3bc0074UL, 0xd4bb30e2UL, 0x4adfa541UL, 0x3dd895d7UL, 0xa4d1c46dUL, 0xd3d6f4fbUL,
  0x4369e96aUL, 0x346ed9fcUL, 0xad678846UL, 0xda60b8d0UL, 0x44042d73UL, 0x33031de5UL, 0xaa0a4c5fUL, 0xdd0d7cc9UL,
  0x5005713cUL, 0x270241aaUL, 0xbe0b1010UL, 0xc90c2086UL, 0x5768b525UL, 0x206f85b3UL, 0xb966d409UL, 0xce61e49fUL,
  0x5edef90eUL, 0x29d9c998UL, 0xb0d09822UL, 0xc7d7a8b4UL, 0x59b33d17UL, 0x2eb40d81UL, 0xb7bd5c3bUL, 0xc0ba6cadUL,
  0xedb88320UL, 0x9abfb3b6UL, 0x3b6e20cUL, 0x74b1d29aUL, 0xead54739UL, 0x9dd277afUL, 0x4db2615UL, 0x73dc1683UL,
  0xe3630b12UL, 0x94643b84UL, 0xd6d6a3eUL, 0x7a6a5aa8UL, 0xe40ecf0bUL, 0x9309ff9dUL, 0xa00ae27UL, 0x7d079eb1UL,
  0xf00f9344UL, 0x8708a3d2UL, 0x1e01f268UL, 0x6906c2feUL, 0xf762575dUL, 0x806567cbUL, 0x196c3671UL, 0x6e6b06e7UL,
  0xfed41b76UL, 0x89d32be0UL, 0x10da7a5aUL, 0x67dd4accUL, 0xf9b9df6fUL, 0x8ebeeff9UL, 0x17b7be43UL, 0x60b08ed5UL,
  0xd6d6a3e8UL, 0xa1d1937eUL, 0x38d8c2c4UL, 0x4fdff252UL, 0xd1bb67f1UL, 0xa6bc5767UL, 0x3fb506ddUL, 0x48b2364bUL,
  0xd80d2bdaUL, 0xaf0a1b4cUL, 0x36034af6UL, 0x41047a60UL, 0xdf60efc3UL, 0xa867df55UL, 0x316e8eefUL, 0x4669be79UL,
  0xcb61b38cUL, 0xbc66831aUL, 0x256fd2a0UL, 0x5268e236UL, 0xcc0c7795UL, 0xbb0b4703UL, 0x220216b9UL, 0x5505262fUL,
  0xc5ba3bbeUL, 0xb2bd0b28UL, 0x2bb45a92UL, 0x5cb36a04UL, 0xc2d7ffa7UL, 0xb5d0cf31UL, 0x2cd99e8bUL, 0x5bdeae1dUL,
  0x9b64c2b0UL, 0xec63f226UL, 0x756aa39cUL, 0x26d930aUL, 0x9c0906a9UL, 0xeb0e363fUL, 0x72076785UL, 0x5005713UL,
  0x95bf4a82UL, 0xe2b87a14UL, 0x7bb12baeUL, 0xcb61b38UL, 0x92d28e9bUL, 0xe5d5be0dUL, 0x7cdcefb7UL, 0xbdbdf21UL,
  0x86d3d2d4UL, 0xf1d4e242UL, 0x68ddb3f8UL, 0x1fda836eUL, 0x81be16cdUL, 0xf6b9265bUL, 0x6fb077e1UL, 0x18b74777UL,
  0x88085ae6UL, 0xff0f6a70UL, 0x66063bcaUL, 0x11010b5cUL, 0x8f659effUL, 0xf862ae69UL, 0x616bffd3UL, 0x166ccf45UL,
  0xa00ae278UL, 0xd70dd2eeUL, 0x4e048354UL, 0x3903b3c2UL, 0xa7672661UL, 0xd06016f7UL, 0x4969474dUL, 0x3e6e77dbUL,
  0xaed16a4aUL, 0xd9d65adcUL, 0x40df0b66UL, 0x37d83bf0UL, 0xa9bcae53UL, 0xdebb9ec5UL, 0x47b2cf7fUL, 0x30b5ffe9UL,
  0xbdbdf21cUL, 0xcabac28aUL, 0x53b39330UL, 0x24b4a3a6UL, 0xbad03605UL, 0xcdd70693UL, 0x54de5729UL, 0x23d967bfUL,
  0xb3667a2eUL, 0xc4614ab8UL, 0x5d681b02UL, 0x2a6f2b94UL, 0xb40bbe37UL, 0xc30c8ea1UL, 0x5a05df1bUL, 0x2d02ef8dUL,
};


static unsigned long symbols[10];
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get() { return *defs; }
bool CSymbolMap::FindSymbol(const CCharString& name,long& result) const
{
    assert(word(this)==word(symbols) && &name==requested);
    ++queries;
    result = indexExpected;
    return true;
}

int main()
{
    scene();
    unsigned long state[64] = {0};
    state[5] = word(players);
    const CGameScriptInterface* script = reinterpret_cast<const CGameScriptInterface*>(state);
    physicsTable[70] = reinterpret_cast<unsigned long>(&direction);
    physics[0] = word(physicsTable);
    actor[0x60/4] = word(physics);
    unsigned long pairs[6] = {1,0,3,word(active),5,0};
    CCharString name("OBJECT_FAMILY_TATTOO");
    requested = &name;

    game[0x60/4] = word(symbols);
    connect();

    for (unsigned seed=0; seed<8192; ++seed) {
        queries = playerQueries = turned = posReads = spawnCalls = attached = killed = scripts = 0;
        indexExpected = seed%5 < 2 ? long(seed%5)-1 : long(seed)+1;
        playerExpected = long(seed%256)-128;
        bool noPlayer = (seed & 1) != 0;
        bool deadPlayer = (seed & 2) != 0;
        bool noTattoo = (seed & 4) != 0;
        bool deadTattoo = (seed & 8) != 0;
        bool hasMorph = (seed & 16) != 0;
        die = (seed & 32) != 0;
        loseComponent = (seed & 64) != 0;
        controlled = noPlayer ? 0 : reinterpret_cast<CThingPlayerCreature*>(actor);
        nextTattoo = noTattoo ? 0 : reinterpret_cast<CThingObject*>(spawned);
        reinterpret_cast<signed char*>(actor)[0x90]=static_cast<signed char>(playerExpected);
        reinterpret_cast<unsigned char*>(actor)[0x91]=static_cast<unsigned char>(0x80 | (deadPlayer ? 1 : 0));
        reinterpret_cast<unsigned char*>(spawned)[0x91]=static_cast<unsigned char>(0x40 | (deadTattoo ? 1 : 0));
        actor[8] = hasMorph ? 0x28 : 0x20;
        actor[17] = word(pairs+((seed&128)?2:0));
        actor[18] = word(pairs+((seed&256)?4:6));
        actor[19] = word(pairs+6);
        position = C3DVector(seed/8.0f,42.0f,-10.25f);
        facing = C3DVector(-0.25f,(int(seed)-3000)/16.0f,2.5f);

        initial = stage = 0;
        g_bTextureMorphsEnabled = (seed & 512) != 0;
        reinterpret_cast<unsigned char*>(heroMorph)[0x3d] = 0;
        active->CTCHeroMorph::OnInitialActivate();
        assert(initial == 1 && stage == (g_bTextureMorphsEnabled ? 3u : 0u));
        stage = 0;

        script->CGameScriptInterface::AddTattooToHero(name);
        bool liveHero = indexExpected>0 && !noPlayer && !deadPlayer;
        bool liveTattoo = liveHero && !noTattoo && !deadTattoo;
        bool attach = liveTattoo && hasMorph;
        bool apply = attach && !die && !loseComponent;
        assert(queries==1 && playerQueries==unsigned(indexExpected>0));
        assert(turned==unsigned(liveHero) && posReads==turned && spawnCalls==turned && scripts==turned);
        assert(killed==unsigned(liveTattoo) && attached==unsigned(attach));

        assert(stage == (apply && g_bTextureMorphsEnabled ? 3u : 0u));

    }
    puts("008981c0_TEST PASS 8192 definition, hero, spawn, projection, component and cleanup cases");
    return 0;
}
