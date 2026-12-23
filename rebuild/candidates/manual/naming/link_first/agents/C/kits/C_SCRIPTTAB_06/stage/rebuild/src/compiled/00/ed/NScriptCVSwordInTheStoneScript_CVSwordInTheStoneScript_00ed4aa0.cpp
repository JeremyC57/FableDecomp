// NScript::CV_SwordInTheStoneScript::CV_SwordInTheStoneScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, data/interface pair, own vtable, two empty CScriptThing members (CrowdMemberPullingCurrent/Null) and the CrowdSwordTimer registered with the global script interface
// Leaf: ??0CV_SwordInTheStoneScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Naming wave 16 (c671): the PDB parameter pair (CScriptDataBase*, CGameScriptInterfaceBase&) replaces the landed (void*, CGameScriptInterface*) and global-namespace class;
//   name-only (both are one pushed pointer: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ED4AA0, length 101 bytes (padded to 112), `ret 8`.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CBase::CBase @ 0x0099A2D0 (each CScriptThing's base, x2),
// pDSTGame (0x0143E8F8) slot 87 (+0x15c, RegisterTimer) for the CTimer member.
// Vtable 0x012F301C. Layout (retail = PDB - 0x14): SwordRemovalAttemptCount +0x48, the bools +0x4c..+0x53,
// HeroStrength* +0x54..+0x5c, StatsInitialised +0x60, AttackedByHero +0x61, CrowdMemberPullingCurrent +0x64,
// CrowdMemberPullingNull +0x70 (CScriptThing, vtable 0x01238C8C, 12 bytes), CrowdSwordTimer +0x7c.
// Shape (landed 0x00E1A800 model): argument words before the vtable store from the inline `__declspec(novtable)`
// intermediate base; the CScriptThing pimpl words are zeroed from one `xor ebx,ebx` by an embedded member object.
#define GSI_V10(p) virtual void v##p##0(); virtual void v##p##1(); virtual void v##p##2(); virtual void v##p##3(); virtual void v##p##4(); virtual void v##p##5(); virtual void v##p##6(); virtual void v##p##7(); virtual void v##p##8(); virtual void v##p##9();
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
struct __declspec(novtable) CQuestScriptObject : CScriptBase {
    CGameScriptInterfaceBase* Game;                // +0x40 (second argument; Ego_r CLevelScriptBase<T>::Game)
    CScriptDataBase*          Data;                // +0x44 (first argument)
    CQuestScriptObject(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CScriptBase(), Game(&game), Data(data) { }
};
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
inline CScriptThing::~CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
namespace NScript {
class CV_SwordInTheStoneScript : public CQuestScriptObject {   // vtable 0x012F301C
public:
    virtual ~CV_SwordInTheStoneScript();
    long         SwordRemovalAttemptCount;         // +0x48
    bool         SwordCutscene;                    // +0x4c
    bool         CrowdAttemptingToPullSword;       // +0x4d
    bool         CrowdSwordPullActive;             // +0x4e
    bool         HeroHasBeenToldSwordLegend;       // +0x4f
    bool         HeroCongratulated;                // +0x50
    bool         CrowdDisperse;                    // +0x51
    bool         HeroHasTakenSword;                // +0x52
    bool         SwordInTheStoneIntroComplete;     // +0x53
    long         HeroStrengthPhysique;             // +0x54
    long         HeroStrengthToughness;            // +0x58
    long         HeroStrengthHealth;               // +0x5c
    bool         StatsInitialised;                 // +0x60
    bool         AttackedByHero;                   // +0x61
    CScriptThing CrowdMemberPullingCurrent;        // +0x64
    CScriptThing CrowdMemberPullingNull;           // +0x70
    CTimer       CrowdSwordTimer;                  // +0x7c
    CV_SwordInTheStoneScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
public:
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
};
} // namespace NScript
NScript::CV_SwordInTheStoneScript::CV_SwordInTheStoneScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CQuestScriptObject(data, game)
{
}