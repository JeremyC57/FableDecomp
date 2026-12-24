// NScript::CQ_UndeadRisingScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script factory: `new CQ_UndeadRisingScript(data, game)` with the constructor inlined (registered at 0x00CD79B0 as "S_QUR" / "Q_UndeadRising")
// Leaf: ?Alloc@CQ_UndeadRisingScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E0E760, 77 bytes, static __fastcall (data in ecx, game in edx). PDB:
//   ?Alloc@CQ_UndeadRisingScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
// Callees: operator new 0x00BFEA1A (0x78 bytes), CScriptBase::CScriptBase 0x00CB8110. Vtable 0x012DFD3C.
// Inline constructor: the two empty CScriptThing vectors (+0x60, +0x6C, six zero words from one zeroed register).
// Layout: PDB (Ego_r) offsets minus 0x14 (the retail script base is 0x14 bytes smaller), STLport vectors 12 bytes (PDB 16).
// Model: the landed quest-script Alloc (NScript::CQ_HeroSoulsArenaScript::Alloc 0x00D80BA0): CLevelScriptBase<T> is the
//   `__declspec(novtable)` argument-carrying base (Game +0x40, MasterScriptData +0x44, stored before the class's own vtable
//   store), the CGameScriptInterface model is the landed 88-slot one (RegisterTimer = slot 87, +0x15C).
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterface* g_pGameScriptInterface;    // 0x0143E8F8
// NF35: moved onto engine/CLevelScriptBase.h (+ engine/CScriptBase.h), as the landed sibling 0x00D68EA0 is; Alloc takes
//   CGameScriptInterfaceBase& (Ego_r + FableWin).
#include "engine/CLevelScriptBase.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
class CScriptThing;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_UndeadRisingScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    unsigned long number_of_zombie_tokens_in_right_area;   // +0x48
    unsigned long number_of_boss_kills_in_right_area;      // +0x4c
    bool HeroReachedCentre;                             // +0x50
    bool BossCutscenePlayed;
    bool MissionSucceeded;
    bool MissionFailed;                                 // +0x53
    bool LightsActivated[8];                            // +0x54
    long quest_status;                                  // +0x5c (an unnamed enum in the PDB)
    std::vector<CScriptThing> activation_points;             // +0x60
    std::vector<CScriptThing> boss_points;                   // +0x6c
    CQ_UndeadRisingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    static CScriptBase* __fastcall Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);
public:
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
};
CScriptBase* __fastcall CQ_UndeadRisingScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_UndeadRisingScript(data, game);
}
}