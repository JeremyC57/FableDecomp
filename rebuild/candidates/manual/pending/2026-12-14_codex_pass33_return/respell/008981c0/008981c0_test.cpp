#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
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

static unsigned uploads;
void CTCAppearanceMorphBase::UploadTextureMorphsToEngine(CIEngine& out,
        const std::set<long>* entries, bool force, float value)
{
    assert(this == active && &out == engine && !entries && !force && value == 0);
    assert(attached == 1 && !uploads);
    ++uploads;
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
        uploads = 0;

        script->CGameScriptInterface::AddTattooToHero(name);
        bool liveHero = indexExpected>0 && !noPlayer && !deadPlayer;
        bool liveTattoo = liveHero && !noTattoo && !deadTattoo;
        bool attach = liveTattoo && hasMorph;
        bool apply = attach && !die && !loseComponent;
        assert(queries==1 && playerQueries==unsigned(indexExpected>0));
        assert(turned==unsigned(liveHero) && posReads==turned && spawnCalls==turned && scripts==turned);
        assert(killed==unsigned(liveTattoo) && attached==unsigned(attach));
        assert(uploads==unsigned(apply));

    }
    puts("008981c0_TEST PASS 8192 definition, hero, spawn, projection, component and cleanup cases");
    return 0;
}
