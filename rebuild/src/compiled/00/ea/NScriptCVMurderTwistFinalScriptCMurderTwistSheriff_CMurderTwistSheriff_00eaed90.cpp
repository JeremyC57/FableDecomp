// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::CMurderTwistSheriff(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me) -- the sheriff's entity script in the murder-twist quest: entity-script base over the quest's interface and Me, then the scripted-thing handle, the attract timer, and the master data last
// Leaf: ??0CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EAED90, length 97 bytes (ret 0Ch; factory 0x00EAED10 registered as
// "MurderTwistSheriff", vtable 0x012EFA0C).
// Label correction: the manifest's "CBriarRose::CBriarRose" is propagated; the factory name and Ego_r.pdb's
// CMurderTwistSheriff layout (MyEntityHandle +0x1c, AttractTimer +0x2c) identify the class.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, CBaseObject::CBaseObject @ 0x0099A380 (the
// handle's base), the timer service's virtual slot 87 (+0x15c) through the global 0x0143E8F8.
// Layout = Ego_r.pdb CMurderTwistSheriff (56 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
// PMasterData +0x18, MyEntityHandle +0x1c, AttractTimer +0x2c, NextLine +0x30 and four flags +0x34.. (left
// uninitialised by this constructor).
// Shape: as the landed CVtable_012efee8 constructor (0x00EB2000): Game and ParentClass are plain initialisers stored
// before their vtables, the handle's zero words follow its vtable through eax, the timer's constructor calls the
// service, PMasterData is a body assignment stored last.
// Naming wave 35: identity reg 00eaea6a "MurderTwistSheriff" in 00eaea20; Alloc 00eaed10; vtable 012efa0c; called by the Alloc after operator new; PDB ??0CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@; refs(call)=Alloc; Anniversary RTTI agrees (confirmed); was under-qualified CMurderTwistSheriff::CMurderTwistSheriff (wave3/labels_alloc.tsv); PDB ??0CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z in FableWin.pdb.
//   Was `??0CMurderTwistSheriff@@QAE@PAUCScriptOwner@@PAXABVCScriptThing@@@Z`: the parent stand-in CScriptOwner is the PDB outer NScript::CV_MurderTwistFinalScript and the class is nested in it with the PDB
//   parameter types (the parent by reference, as the PDB spells it; same pointer ABI); same bytes.
// Model: the interface, the script base and the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTSHERIFF_ALLOC_INCLASS   // the declaration of the constructor
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_MurderTwistFinalScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }

NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::CMurderTwistSheriff(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
