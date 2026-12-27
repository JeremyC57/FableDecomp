// NScript::CQ_TraderEscortScript::CDarkwoodTrader::CDarkwoodTrader(CQ_TraderEscortScript& parent, CScriptDataBase* data, const CScriptThing& me) -- the trader's entity script in the Darkwood escort quest: entity-script base over the quest's interface and Me, the parent pointer, three script timers, and the master data last
// Leaf: ??0CDarkwoodTrader@CQ_TraderEscortScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E01670, length 107 bytes (ret 0Ch; vtable 0x012DF424).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, the timer service's virtual slot 87 (+0x15c) through
// the global 0x0143E8F8 (three times, one per CTimer).
// Layout = Ego_r.pdb CDarkwoodTrader (64 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData
// +0x18, Infected/BrainState/CurrentAIState/PreviousAIState +0x1c..+0x28, IncubationTime +0x2c, TraderHealthID +0x30, three
// flags +0x34.., RegulateFollowStateComment +0x38, RegulateBanterComment +0x3c (the plain scalars are left uninitialised).
// Shape: the landed CMurderTwistSheriff constructor (0x00EAED90): Game (the parent's interface at +0x40) is a plain
// initialiser stored before the base vtable 0x012C3224, the CScriptThing copy follows it, the derived vtable precedes
// ParentClass, each CTimer's inline constructor asks the service for a timer, PMasterData is a body assignment stored last.
// Naming wave 35: identity reg 00e00dfc "DarkwoodTrader" in 00e00db0; Alloc 00e015f0; vtable 012df424; called by the Alloc after operator new; PDB ??0CDarkwoodTrader@CQ_TraderEscortScript@NScript@@; refs(call)=Alloc; Anniversary RTTI agrees (confirmed); was under-qualified CDarkwoodTrader::CDarkwoodTrader (wave3/labels_alloc.tsv); PDB ??0CDarkwoodTrader@CQ_TraderEscortScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z in Ego_r.pdb / FableWin.pdb.
//   Was `??0CDarkwoodTrader@@QAE@PAUCScriptOwner@@PAXABVCScriptThing@@@Z`: the parent stand-in CScriptOwner is the PDB outer NScript::CQ_TraderEscortScript and the class is nested in it with the PDB
//   parameter types (the parent by reference, as the PDB spells it; same pointer ABI); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CQ_TraderEscortScript.h"
extern CGameScriptInterfaceBase* pDSTGame;               // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }

NScript::CQ_TraderEscortScript::CDarkwoodTrader::CDarkwoodTrader(CQ_TraderEscortScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
