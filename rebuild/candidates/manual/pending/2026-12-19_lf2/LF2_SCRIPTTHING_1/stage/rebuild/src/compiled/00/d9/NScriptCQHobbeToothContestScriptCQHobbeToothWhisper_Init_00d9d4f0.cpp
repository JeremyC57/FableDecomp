// CQ_HobbeToothContestScript::CQ_HobbeToothWhisper::Init() -- the Hobbe tooth contest's Whisper entity: spawn the parent quest's CheckToSeeIfWhisperHit thread on this Whisper, put her in the hero's faction, make her unkillable, set boss phase 2 and give her no information marker
// Leaf: ?Init@CQ_HobbeToothWhisper@CQ_HobbeToothContestScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9D4F0, length 351 bytes, plain `ret`.
// Link-first LF2 (2026-12-19): ported from the Codex pass 33 return unit onto the shared headers. The local CScriptThingRuntime / CScriptThingStored / CSpawnedFuncWhisper are gone.
//   The callback is the PDB member CQ_HobbeToothContestScript::CheckToSeeIfWhisperHit (0x00D9D650) taking a CScriptThing by value, the thread class is the PDB template
//   CSpawnedFunc1<parent, CScriptThing> (vtable 0x012D6BF0 (??_G 0x00D9DA90, SuspendableProcess 0x00D9D8F0)), and the spawn goes through CScriptBase::AddSpawnedFunction 0x00CB7E50.
// Callees: operator new 0x00BFEA1A (0x48 bytes), CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, operator+ 0x0099F570,
//   CSpawnedFuncBase ctor 0x00CDD450, CScriptThing copy 0x004ABE90 / dtor 0x004AA840.
// Device (precedent: landed 0x00E6AAC0 and 0x00F09640): inline_depth(0) around a forceinline explicit specialization of the CSpawnedFunc1
//   constructor, so the stored CScriptThing copy stays an out-of-line call while the by-value argument copy expands, as in retail.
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
#include "engine/CQ_HobbeToothContestScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_HobbeToothContestScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_HobbeToothContestScript* pclass,
    void (NScript::CQ_HobbeToothContestScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_HobbeToothContestScript::CQ_HobbeToothWhisper::Init()
{
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_HobbeToothContestScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("CheckToSeeIfWhisperHit"),
            0, &ParentClass, &CQ_HobbeToothContestScript::CheckToSeeIfWhisperHit, Me), CCharString(""));
    Game.EntitySetInFaction(Me, "FACTION_HERO");
    Game.EntitySetAsKillable(Me, false, true);
    Game.EntitySetBossPhase(Me, 2);
    Game.SetThingHasInformation(Me, false, true, false);
}
