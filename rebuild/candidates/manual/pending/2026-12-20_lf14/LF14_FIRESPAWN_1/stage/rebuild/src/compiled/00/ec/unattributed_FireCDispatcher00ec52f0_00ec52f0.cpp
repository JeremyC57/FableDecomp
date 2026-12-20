// CSpawnedFunc1<NScript::CV_RockTrollFirstEncounterScript,CScriptThing>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)(CScriptThing)` member
//   (CV_RockTrollFirstEncounterScript::WatchForRockTrollKilled) on the stored object with a copy of the stored argument Par1, then set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc1@VCV_RockTrollFirstEncounterScript@NScript@@VCScriptThing@@@@UAEXXZ
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EC52F0, 50 bytes.
// Name: FableWin.pdb ?SuspendableProcess@?$CSpawnedFunc1@VCV_RockTrollFirstEncounterScript@NScript@@VCScriptThing@@@@UAEXXZ (one PDB name set, used as proven). Slot 4 of the no-RTTI vtable 0x012F17A8, whose slot 0 0x00EC5330 is
//   CSpawnedFunc1<NScript::CV_RockTrollFirstEncounterScript,CScriptThing>::`scalar deleting destructor' (manifest); the vtable dword is the only reference to 0x00EC52F0. The
//   spawn site 0x00EC4A89 stores the vtable and then Func = 0x00EC5010 (CV_RockTrollFirstEncounterScript::WatchForRockTrollKilled, its own row).
// Link-first (kit LF14_FIRESPAWN_1, the LF2_SCRIPTTHING_1 form of the landed 0x00D9D8F0 / 0x00F06370): was a placeholder Fire member of a
//   row-local CDispatcher with a row-local `struct CEventBase` / CEvent model, which bound ??_7CEventBase@@6B@ to CBaseClass's vtable
//   0x01231710 and a made-up ??_7CEvent_<addr>@@6B@ to CScriptThing's 0x01238C8C: the 12-byte "event" is the inline CScriptThing copy of Par1.
// Shape: engine/CSpawnedFunc1.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is complete with
//   single inheritance, so Func is the 4-byte member pointer.
// Model: the parent class from its shared header, with the include set and the inline CScriptThing copy / destructor of the precedent.
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/C3DVector.h"
#include "engine/CV_RockTrollFirstEncounterScript.h"
#include "engine/CSpawnedFunc1.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

template void CSpawnedFunc1<NScript::CV_RockTrollFirstEncounterScript, CScriptThing>::SuspendableProcess();
