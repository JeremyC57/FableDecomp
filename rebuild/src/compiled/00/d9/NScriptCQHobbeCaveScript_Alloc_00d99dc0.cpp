// NScript::CQ_HobbeCaveScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script factory: new CQ_HobbeCaveScript(data, game) with the constructor inlined (CScriptBase, Game / MasterScriptData, the own vtable, the BanditComment timer)
// Leaf: ?Alloc@CQ_HobbeCaveScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D99DC0, 71 bytes (+ int3 padding to 80), static `__fastcall` (data in ecx, game in edx), plain `ret`.
// Identity (proven): NScript::CQ_HobbeCaveScript::Alloc; evidence: the inlined constructor stores the RTTI-less vtable 0x012D5540, whose Main (slot 2, 0x00D8DD10) registers the entity scripts HobbeSpawn, HobbeTorrent, HobbeRoaming, HobbeLeader ..., all nested in Ego_r.pdb NScript::CQ_HobbeCaveScript (?Alloc@C<name>@CQ_HobbeCaveScript@NScript@@); its OnPersist (slot 4, 0x00D8DCC0) transfers QuestStartScreened / SavedBeforeCaves, members of only CQ_HobbeCaveScript; the timer lands at +0x54 = Ego_r CQ_HobbeCaveScript::BanditComment (CTimer, +0x68) - 0x14 and `new` asks 0x78 = sizeof Ego_r CQ_HobbeCaveScript (0x8C) - 0x14; this factory is stored at 0x00CD6BF5 (CScriptInfoManager registration 0x00CD52D0); the Ego_r/FableWin.pdb name sets hold ?Alloc@CQ_HobbeCaveScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Label: the manifest's "Alloc" is generic (family J034: six one-timer quest-script factories).
// Callees: operator new 0x00BFEA1A (0x78 bytes), CScriptBase::CScriptBase 0x00CB8110 (??0CScriptBase@@QAE@XZ), the script
//   interface's RegisterTimer (slot 87, +0x15C; ?RegisterTimer@CGameScriptInterface@@UAEJXZ) through the global interface pointer
//   0x0143E8F8 (no PDB data name; the catalog spelling ?pDSTGame@@3PAVCGameScriptInterface@@A, reused).
// Layout: Ego_r.pdb CQ_HobbeCaveScript (0x8C; retail 0x78 = Ego_r - 0x14, the script-base difference): CLevelScriptBase<T>
//   {CGameScriptInterfaceBase* Game, T* MasterScriptData} at retail +0x40 / +0x44, BanditComment (CTimer) Ego_r +0x68 -> retail +0x54.
// Model: agent952 H037 (the out-of-line constructor of the same classes); local classes -- Review at landing.
#define FABLE_RETAIL_CLEVELSCRIPTBASE
class CScriptDataBase;
class CGameScriptInterfaceBase;
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
// CScriptBase / CLevelScriptBase<T>: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40; CLevelScriptBase<T> Game +0x40, MasterScriptData +0x44).
#include "engine/CLevelScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HobbeCaveScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_HobbeCaveScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
        : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    static CScriptBase* __fastcall Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);
    unsigned char _members[0x54 - 0x48];          // POD members up to the timer
    CTimer        BanditComment;                            // +0x54
    unsigned char _tail[0x20];                           // members after the timer
public:
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
};
CScriptBase* __fastcall CQ_HobbeCaveScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_HobbeCaveScript(data, game);
}
}