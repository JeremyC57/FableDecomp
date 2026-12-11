// Leaf: ?CheckAnyBanditsKilled@CQ_BanditCampScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_BanditCampScript.h"
#include "engine/fable_script_def_global.h"
template<> std::_STLP_alloc_proxy<unsigned long*, unsigned long, std::allocator<unsigned long> >::_STLP_alloc_proxy(const std::allocator<unsigned long>&,unsigned long*);
template<> std::_Vector_base<unsigned long,std::allocator<unsigned long> >::~_Vector_base();
void NScript::CQ_BanditCampScript::CheckAnyBanditsKilled()
{
    long killedCount = 0;
    if (!BoastBegun) {
        if (IsActiveThreadTerminating()) return;
        while (!Game.IsRegionLoaded("BanditCampPathEntrance")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
    }
    BoastBegun = true;
    long counter = -1;
    if (MasterScriptData.BanditCampKillManyBandits) {
        if (IsActiveThreadTerminating()) return;
        counter = Game.AddQuestInfoCounter("HUD_QUEST_ICON_BANDIT", (long)pGlobalScriptDef->BAC_BoastBanditKill, 1.0f);
    }
    if (IsActiveThreadTerminating()) return;
    do {
        {
        std::vector<unsigned long> killed;
        if (Game.GetHero().MsgGetThingsKilled(killed)) {
            if (IsActiveThreadTerminating()) return;
            for (unsigned int i = 0; i < killed.size(); ++i) {
                if (killed[i] & 4) {
                    if (IsActiveThreadTerminating()) return;
                    ++killedCount;
                }
            }
            killed.clear();
        }
        if (MasterScriptData.BanditCampKillNoBandits && killedCount != 0) {
            if (IsActiveThreadTerminating()) return;
            MasterScriptData.BanditCampKillNoBandits = false;
        }
        if (!MasterScriptData.BanditCampKillManyBandits) {
            float killedF = (float)killedCount;
            if (killedF >= pGlobalScriptDef->BAC_BoastBanditKill) {
                if (IsActiveThreadTerminating()) return;
                MasterScriptData.BanditCampKillManyBandits = true;
                Game.UpdateQuestInfoCounter(counter, (long)(pGlobalScriptDef->BAC_BoastBanditKill - killedF), -1);
            }
        }
        }
        Game.NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}