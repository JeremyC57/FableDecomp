// CV_ChickenKickingScript::CV_ChickenKickingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, interface/data pair, vtable 0x012E7318, the empty cut-scene argument map and the Chicken/ChickenMaster entity handles
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ??0CV_ChickenKickingScript@NScript@@QAE@PAXPAVCGameScriptInterface@@@Z -> ??0CV_ChickenKickingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r + FableWin)
//   inline helper (no address, map only): ??0CQuestScriptObject@@QAE@PAXPAVCGameScriptInterface@@@Z -> ??0CQuestScriptObject@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Leaf: ??0CV_ChickenKickingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E62830, length 126 bytes (padded to 128), `ret 8`.
// Catalog label "CV_BanditCampPathScript" is wrong: the factory 0x00E68E60 (`push 90h`, this ctor) is registered at
// 0x00CD8700 under "S_VCK" / "V_ChickenKicking", and the PDB CV_ChickenKickingScript layout fits the stores.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, malloc @ 0x00BFEA0E (the map's 0x18-byte header),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x0099A380 (x2).
// Layout (retail = PDB -0x14, then -0x18 after the 12-byte STLport map): ChickenLanded +0x48 .. InfoDisplayed +0x60
// (not initialised), csargs +0x64, seh_Chicken +0x70, seh_ChickenMaster +0x80 (vtable 0x0127094C); size 0x90.
// Shape: the landed CQ_HeroSoulsBriarScript (0x00D80C30) model.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
class CScriptDataBase;
class CGameScriptInterfaceBase;
struct __declspec(novtable) CQuestScriptObject : CScriptBase {   // the argument-carrying intermediate base
    CGameScriptInterfaceBase* Game;                    // +0x40 (second argument)
    CScriptDataBase*       Data;                    // +0x44 (first argument, the script data)
    CQuestScriptObject(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CScriptBase(), Game(&game), Data(data) { }
};
#include "engine/CCountedPointer.h"
void operator delete(void* p);                         // 0x00BFE9BC (MSVCR71)
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace NScript {
class CV_ChickenKickingScript : public CQuestScriptObject {
public:   // vtable 0x012E7318
    bool ChickenLanded;                            // +0x48
    long FinalSector;                              // +0x4c
    long DistanceBand;                             // +0x50
    bool KnowGhostHasGone;                         // +0x54
    bool SpectatorsCreated;                        // +0x55
    bool RanOff;                                   // +0x56
    bool TalkedTo;                                 // +0x57
    bool SpectatorsUnderAttack;                    // +0x58
    unsigned long PrizesWon;                       // +0x5c
    bool InfoDisplayed;                            // +0x60
    std::map<CCharString, CCharString> csargs;                       // +0x64
    CScriptGameResourceObjectScriptedThingBase seh_Chicken;         // +0x70
    CScriptGameResourceObjectScriptedThingBase seh_ChickenMaster;   // +0x80
    
    CV_ChickenKickingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
public:
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
};
} // namespace NScript
using NScript::CV_ChickenKickingScript;
NScript::CV_ChickenKickingScript::CV_ChickenKickingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CQuestScriptObject(data, game)
{
}