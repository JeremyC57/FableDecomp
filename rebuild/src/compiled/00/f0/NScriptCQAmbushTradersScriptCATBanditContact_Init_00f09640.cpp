// NScript::CQ_AmbushTradersScript::CAT_BanditContact::Init() -- register the parent script's WatchForHeroAttackOnContact and WatchForContactDeath
// Leaf: ?Init@CAT_BanditContact@CQ_AmbushTradersScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F09640, length 494 bytes.
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Link-first LF2 (2026-12-19): ported from the Codex pass 33 return unit onto the shared headers. The CScriptThingRuntime /
//   CScriptThingStored stand-ins are gone: the callbacks are the PDB members CQ_AmbushTradersScript::WatchForHeroAttackOnContact
//   (0x00F09950) and WatchForContactDeath (0x00F09830) taking a CScriptThing by value, and the thread class is the PDB template
//   CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing> (vtable 0x012F7EBC: ??_G 0x00F09C70, SuspendableProcess 0x00F06370).
// Callees: operator new @ 0x00BFEA1A (0x48), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
//          operator+(const CCharString&, const CCharString&) @ 0x0099F570, CSpawnedFuncBase ctor @ 0x00CDD450,
//          CScriptThing copy @ 0x004ABE90 / dtor @ 0x004AA840, CScriptBase::AddSpawnedFunction @ 0x00CB7E50.
//          Strings "ParentClass." 0x012C9934, "WatchForHeroAttackOnContact" 0x012F815C, "WatchForContactDeath" 0x012F8144,
//          "" 0x0122D70E.
// Shape: two nested new-expressions (callback-name temporaries live through AddSpawnedFunction, flag bits 1/2/4 then
//        8/0x10/0x20 in ebx).
// Device (precedent: landed 0x00E6AAC0): inline_depth(0) around a forceinline explicit specialization of the CSpawnedFunc1
//   constructor, so the stored CScriptThing copy stays an out-of-line call while the by-value argument copy expands, as in retail.
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_DEATH_WATCH_PASS32
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITCONTACT
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYMEMBER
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
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_AmbushTradersScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_AmbushTradersScript* pclass,
    void (NScript::CQ_AmbushTradersScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_AmbushTradersScript::CAT_BanditContact::Init()
{
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForHeroAttackOnContact"),
            0, &ParentClass, &CQ_AmbushTradersScript::WatchForHeroAttackOnContact, Me), CCharString(""));
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForContactDeath"),
            0, &ParentClass, &CQ_AmbushTradersScript::WatchForContactDeath, Me), CCharString(""));
}
