#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingObject.h"
#include "engine/ThingAlive.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CTCHeroReceiveItems.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long interface_data[(sizeof(CGameScriptInterface) + 3) / 4];
static unsigned long player_manager_data[(sizeof(CPlayerManager) + 3) / 4];
static unsigned long player_data[(sizeof(CPlayer) + 3) / 4];
static unsigned long hero_data[(sizeof(CThingPlayerCreature) + 3) / 4];
static unsigned long script_data[(sizeof(CScriptThing) + 3) / 4];
static unsigned long item_data[(sizeof(CThingObject) + 3) / 4];
static unsigned long receive_data[(sizeof(CTCHeroReceiveItems) + 3) / 4];
static unsigned long script_vtable[79];
static unsigned long entry[2];
static bool item_alive, hero_present;
static unsigned checked_alive, requested_player, requested_creature, read_item, gave_item;

static void require(bool ok) { if (!ok) abort(); }

template<typename T>
static void store(void* data, unsigned int offset, T value)
{
    memcpy(static_cast<char*>(data) + offset, &value, sizeof(value));
}

// Fidelity: scaffolding, not retail. The fixture populates only the two invoked script vtable slots.
struct ScriptThingFixture {
    bool IsAlive() const
    {
        require(this == reinterpret_cast<const ScriptThingFixture*>(script_data));
        ++checked_alive;
        return item_alive;
    }
    CThing* GetPThing() const
    {
        require(this == reinterpret_cast<const ScriptThingFixture*>(script_data));
        ++read_item;
        return reinterpret_cast<CThingObject*>(item_data);
    }
};

CPlayer& CPlayerManager::GetMainPlayer()
{
    require(this == reinterpret_cast<CPlayerManager*>(player_manager_data));
    ++requested_player;
    return *reinterpret_cast<CPlayer*>(player_data);
}

CThingPlayerCreature* CPlayer::GetPControlledCreature() const
{
    require(this == reinterpret_cast<const CPlayer*>(player_data));
    ++requested_creature;
    return hero_present ? reinterpret_cast<CThingPlayerCreature*>(hero_data) : 0;
}

void CTCHeroReceiveItems::GiveItem(CThingObject& item, bool notify)
{
    require(this == reinterpret_cast<CTCHeroReceiveItems*>(receive_data));
    require(&item == reinterpret_cast<CThingObject*>(item_data));
    require(!notify);
    ++gave_item;
}

int main()
{
    typedef bool (ScriptThingFixture::*AliveMethod)() const;
    typedef CThing* (ScriptThingFixture::*ThingMethod)() const;
    AliveMethod alive_slot = &ScriptThingFixture::IsAlive;
    ThingMethod thing_slot = &ScriptThingFixture::GetPThing;
    memcpy(&script_vtable[75], &alive_slot, sizeof(alive_slot));
    memcpy(&script_vtable[11], &thing_slot, sizeof(thing_slot));
    store(script_data, 0, script_vtable);
    store(interface_data, 0x14, player_manager_data);
    entry[0] = CTCHeroReceiveItems::StatGetInterfaceType();
    entry[1] = reinterpret_cast<unsigned long>(receive_data);
    store(hero_data, 0x38, 1u << (entry[0] & 31u));
    store(hero_data, 0x44, entry);
    store(hero_data, 0x48, entry + 2);
    store(hero_data, 0x4c, entry + 2);

    for (unsigned seed = 0; seed < 64; ++seed) {
        for (unsigned flags = 0; flags < 8; ++flags) {
            item_alive = (flags & 1) != 0;
            hero_present = (flags & 2) != 0;
            const bool dead = (flags & 4) != 0;
            store(hero_data, 0x91, static_cast<unsigned char>(dead));
            checked_alive = requested_player = requested_creature = read_item = gave_item = 0;
            const CGameScriptInterface* api = reinterpret_cast<const CGameScriptInterface*>(interface_data);
            api->CGameScriptInterface::GiveHeroItem(*reinterpret_cast<const CScriptThing*>(script_data));
            const bool give = item_alive && hero_present && !dead;
            require(checked_alive == 1 && requested_player == static_cast<unsigned>(item_alive));
            require(requested_creature == requested_player && read_item == static_cast<unsigned>(give));
            require(gave_item == read_item);
        }
    }
    puts("FSE2_00898bb0_TEST PASS 512 native scripted hero delivery cases");
    return 0;
}