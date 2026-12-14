// CQ_BanditCampScript::CheckAnyBanditsKilled() -- wait for the camp path to load, then each frame count the hero's bandit kills; the first kill fails the "kill no bandits" boast and reaching the def's quota completes "kill many bandits"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D032F0, length 645 bytes (padded to 656).
// Callees: IsActiveThreadTerminating 0x00CB7940; CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0;
// _ftol 0x00BFEA70; _STLP_alloc_proxy<unsigned long*> ctor 0x004502EB; vector<unsigned long>::erase(first, last) 0x0046496F;
// ~vector<unsigned long> 0x0045151C; CScriptThing::MsgGetThingsKilled (CScriptThing vtable 0x01238C8C slot 55, +0xdc);
// CGameScriptInterface slots 7 NewScriptFrame, 12 IsRegionLoaded, 70 GetHero, 327 AddQuestInfoCounter, 335 UpdateQuestInfoCounter.
// Layout: script = Ego_r.pdb - 0x14 (BoastBegun +0x4a); Data = CQ_SunnyvaleMasterData (no shift: BanditCampKillNoBandits
// +0x115, BanditCampKillManyBandits +0x11a); pGlobalScriptDef (0x0143E90C) BAC_BoastBanditKill is PDB 0xf38, retail +0xe88.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00d032f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CheckAnyBanditsKilled@CQ_BanditCampScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
// Inline-budget: depth 2 expands the vector constructor but calls its storage proxy.
// The whole translation unit is this caller. VC7.1 applies the final depth to
// deferred template instantiations. Resetting before EOF expands the proxy too.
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
// Inline-budget: callers expand the public destruction of the elements.
// At +251 and +279 the storage release itself remains a call to the base.
// The out-of-line public and base bodies both retain the null test and free.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
template<> inline std::vector<unsigned long>::~vector()
{
    _Destroy(this->_M_start, this->_M_finish);
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#ifdef _MSC_VER
#pragma inline_depth(2)
#endif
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
            killed.erase(killed.begin(), killed.end());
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
