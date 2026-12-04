#define FABLE_RETAIL_CMAINGAMECOMPONENT_SERVERFRAME_OUTOFLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#include "engine/EGameAction.h"
#define FABLE_RETAIL_BETTING_PROCESS_INPUT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINPUTPROCESSGAMEBASE_ISEVENTBUTTON
#define FABLE_RETAIL_INPUTPROCESS_GAMEACTIONS
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CPROCESSEDINPUT
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CINPUTEVENT
#define FABLE_RETAIL_KEYBOARD_MAINTAINED_TIME_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CURRENT_SERVER_FRAME
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_GETMONEY
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKPLAYER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CBETTINGDEF
#define FABLE_RETAIL_CTCBETTING
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#include "fable_string.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroStats.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCBetting.h"
#include "engine/CBettingDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CDefinitionManager.h"
#include "engine/CInputProcessBetting.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CPlayerGui.h"
#include "engine/C2DVector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long main_data[(sizeof(CMainGameComponent) + 3) / 4];
static unsigned long player_manager_data[(sizeof(CPlayerManager) + 3) / 4];
static unsigned long player_data[(sizeof(CPlayer) + 3) / 4];
static unsigned long creature_data[(sizeof(CThingPlayerCreature) + 3) / 4];
static unsigned long stats_data[(sizeof(CTCHeroStats) + 3) / 4];
static unsigned long component_data[(sizeof(CTCBetting) + 3) / 4];
static unsigned long base_data[(sizeof(CThingBaseDef) + 3) / 4];
static unsigned long def_data[(sizeof(CBettingDef) + 3) / 4];
static unsigned long manager_data[(sizeof(CDefinitionManager) + 3) / 4];
static unsigned long gui_data[(sizeof(CPlayerGui) + 3) / 4];
static unsigned long event_data[(sizeof(CInputEvent) + 3) / 4];
static unsigned long processed_data[(sizeof(CProcessedInput) + 3) / 4];
static unsigned long input_data[(sizeof(CInputProcessBetting) + 3) / 4];
static unsigned long def_vtable[25], creature_entry[2];
static CDefClassBase::CSubDefInfo subdef_info;
static long frame;
static bool has_def;
static EGameAction answer;
static C2DVector movement;
static unsigned queries, processed, cleared, played, player_calls;
static const char* text;
bool CTCAIScratchpad::BettingActive;
bool CTCAIScratchpad::BettingAccept;
long CTCAIScratchpad::BettingAmount;
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(main_data);
static CCountedPointer<CPlayerGui> gui_pointer()
{
    CCountedPointer<CPlayerGui> pointer;
    pointer.Data = reinterpret_cast<CPlayerGui*>(gui_data);
    return pointer;
}
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = gui_pointer();

static void require(bool ok) { if (!ok) abort(); }
template<typename T> static void store(void* dest, unsigned offset, T value)
{
    memcpy(static_cast<char*>(dest) + offset, &value, sizeof(value));
}

const CPlayer& CPlayerManager::GetMainPlayer() const
{
    require(this == reinterpret_cast<const CPlayerManager*>(player_manager_data));
    ++player_calls;
    return *reinterpret_cast<const CPlayer*>(player_data);
}

CThingPlayerCreature* CPlayer::GetPControlledCreature() const
{
    require(this == reinterpret_cast<const CPlayer*>(player_data));
    return reinterpret_cast<CThingPlayerCreature*>(creature_data);
}

long CMainGameComponent::GetCurrentServerFrame() const { return frame; }
EInputEventType CInputEvent::GetType() const { return IE_KEY_HELD; }

bool CInputProcessGameBase::GetControlMovementFromGameActionEvent(EGameAction type,const CInputEvent&,C2DVector& out) const
{
    require(type == GAME_ACTION_BETTING);
    out = movement;
    return true;
}
bool CInputProcessGameBase::IsEventButtonPressed(const CInputEvent&) const { return answer != GAME_ACTION_NULL; }
bool CInputProcessGameBase::IsEventGameAction(EGameAction event,const CInputEvent&) const { return answer == event; }
void CProcessedInput::SetAsPerformedEvent() { ++processed; }
void CSubtitleRenderer::Clear(bool) { ++cleared; }
CCharString::CCharString(const char* value,long length)
{
    require(length == -1);
    text = value;
}
CCharString::~CCharString() { text = 0; }
unsigned long CTCBetting::PlaySoundW(const CCharString&)
{
    require(text && (strcmp(text,"TAVERN_GAME_BET_INCREMENT") == 0 || strcmp(text,"TAVERN_GAME_BET_DECREMENT") == 0));
    return ++played;
}

// Fidelity: scaffolding, not retail. Only the typed subdefinition lookup runs through this fixture vtable.
struct SubDefFixture {
    const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&) const
    {
        require(this == reinterpret_cast<const SubDefFixture*>(base_data));
        require(text && strcmp(text,"CBettingDef") == 0);
        ++queries;
        return has_def ? &subdef_info : 0;
    }
};
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{
    require(this == reinterpret_cast<CDefinitionManager*>(manager_data) && index == 25);
    ++def_data[1];
    CDefPointer<CDefClassBase> result;
    store(&result, 0, def_data);
    return result;
}

int main()
{
    typedef const CDefClassBase::CSubDefInfo* (SubDefFixture::*GetInfo)(const CCharString&) const;
    GetInfo slot = &SubDefFixture::GetPSubDefInfo;
    memcpy(&def_vtable[14], &slot, sizeof(slot));
    store(main_data, 0x1c, player_manager_data);
    store(base_data, 0, def_vtable);
    store(base_data, 0x1c, manager_data);
    subdef_info.DefIndex = 25;
    creature_entry[0] = CTCHeroStats::StatGetInterfaceType();
    creature_entry[1] = reinterpret_cast<unsigned long>(stats_data);
    store(creature_data, 0x20 + 4 * (creature_entry[0] / 32), 1u << (creature_entry[0] & 31u));
    store(creature_data, 0x44, creature_entry);
    store(creature_data, 0x48, creature_entry + 2);
    store(creature_data, 0x4c, creature_entry + 2);
    store(component_data, 4, creature_data);
    const CThingBaseDef* def = reinterpret_cast<const CThingBaseDef*>(base_data);
    store(creature_data, 0x70, def);
    store(stats_data, 0x3c, 100L);
    store(def_data, 4, 1L);
    CBettingDef* cfg = reinterpret_cast<CBettingDef*>(def_data);
    cfg->MinBet = 3;
    cfg->MaxBet = 100;
    cfg->BetIncrement = 2;
    CTCBetting* tc = reinterpret_cast<CTCBetting*>(component_data);
    for (unsigned trial = 0; trial < 32; ++trial) {
        for (unsigned flags = 0; flags < 32; ++flags) {
            const bool active = (flags & 1) != 0;
            has_def = (flags & 2) != 0;
            movement = C2DVector(0.0f, (flags & 4) ? -1.0f : 1.0f);
            answer = (flags & 8) ? ((flags & 16) ? GAME_ACTION_ANSWER_QUESTION_NO : GAME_ACTION_ANSWER_QUESTION_YES) : GAME_ACTION_NULL;
            frame = trial + 10;
            store(component_data, 0x28, 0L);
            CTCAIScratchpad::BettingActive = active;
            CTCAIScratchpad::BettingAccept = false;
            CTCAIScratchpad::BettingAmount = 9;
            queries = processed = cleared = played = player_calls = 0;
            tc->CTCBetting::ProcessInput(*reinterpret_cast<CInputEvent*>(event_data), *reinterpret_cast<CProcessedInput*>(processed_data), reinterpret_cast<CInputProcessBetting*>(input_data));
            require(player_calls == 1 && queries == static_cast<unsigned>(active));
            const bool applies = active && has_def;
            const bool submitted = applies && answer != GAME_ACTION_NULL;
            require(played == static_cast<unsigned>(applies));
            require(processed == static_cast<unsigned>(applies) + static_cast<unsigned>(submitted));
            require(cleared == static_cast<unsigned>(submitted));
            require(CTCAIScratchpad::BettingActive == (active && !submitted));
            require(CTCAIScratchpad::BettingAccept == (submitted && answer == GAME_ACTION_ANSWER_QUESTION_YES));
            require(CTCAIScratchpad::BettingAmount == (applies ? ((flags & 4) ? 7 : 11) : 9));
        }
    }
    puts("007e5230_TEST PASS 007e5820_TEST PASS 1024 native betting input cases");
    return 0;
}