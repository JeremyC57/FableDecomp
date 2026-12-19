// CSpawnedFunc1<NScript::CQ_HobbeCaveScript,CScriptThing>::SuspendableProcess() -- the spawned script thread: call the bound `void (T::*)(CScriptThing)` member on the stored object
//   with a copy of the stored argument Par1, then set StopRunning
// Leaf: ?SuspendableProcess@?$CSpawnedFunc1@VCQ_HobbeCaveScript@NScript@@VCScriptThing@@@@UAEXXZ
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D97360, 50 bytes.
// Respell (NAME_FIXES of kit MCH_JAMES_1, the LF2_SCRIPTTHING_1 form of the landed 0x00D9D8F0 / 0x00F06370): slot 4 of vtable 0x012D613C (no RTTI),
//   the CSpawnedFunc1<NScript::CQ_HobbeCaveScript,CScriptThing> vtable that CJames::Main 0x00D95910 stores; FableWin.pdb 0x03B15CF0
//   ?SuspendableProcess@?$CSpawnedFunc1@VCQ_HobbeCaveScript@NScript@@VCScriptThing@@@@UAEXXZ. The vtable dword is the only reference to 0x00D97360.
//   Was an address-named placeholder (member Fire, on a local event / dispatcher model). FableWin.pdb only (one PDB name set).
// Shape: engine/CSpawnedFunc1.h's in-class slot 4 body, emitted out of line by an explicit instantiation of the member; T is
//   complete with single inheritance, so Func is the 4-byte member pointer (`mov ecx,PClass ; call Func`).
// Model: the parent class from its shared header, with the include set and the inline CScriptThing copy / destructor of its Init row.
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
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/CSpawnedFunc1.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

template void CSpawnedFunc1<NScript::CQ_HobbeCaveScript, CScriptThing>::SuspendableProcess();
