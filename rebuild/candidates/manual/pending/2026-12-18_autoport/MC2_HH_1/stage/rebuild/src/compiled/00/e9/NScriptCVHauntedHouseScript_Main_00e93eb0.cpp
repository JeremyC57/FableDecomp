// NScript::CV_HauntedHouseScript::Main() -- the Haunted House level script: the cellar barrier effects, candles and door set-up while the region is loaded, then the four entity bindings once Q_TraderEscort completes
// Inline-budget: /d2inlT73 (the FableWin register_scripts threshold); the last candle loop calls the explicit 0x00CD1FB1 vector<CScriptThing>::operator[] instantiation (extern template below), the first three use Candles.begin()[i]; the final termination path keeps the empty TRetVoid::Return 0x00E95380 call (+0x139F).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E93EB0, 5321 bytes. Script vtable 0x012ECB94 slot 2.
// Identity: Ego_r.pdb register_scripts.obj 0x00EFA350 ?Main@CV_HauntedHouseScript@NScript@@UAEXXZ + FableWin.pdb 0x03A1DB10 (fInlSpec: the body is the
// class-inline Main of engine/CV_HauntedHouseScript.h, opt-in FABLE_RETAIL_HAUNTED_MAIN_PASS33, landed with the Codex pass 33 header patch).
// Source: the Codex pass 33 owner-check haunt63 selected/00e93eb0.cpp (2026-12-14), unchanged below this header.
// Leaf: ?Main@CV_HauntedHouseScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3 /d2inlT73
#define FABLE_RETAIL_CV_HAUNTEDHOUSE_DECLS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#ifdef _MSC_VER
namespace NScript { class __single_inheritance CV_HauntedHouseScript; }
#else
namespace NScript { class CV_HauntedHouseScript; }
#endif
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/TRetVoid.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    CBaseClass::operator=(other);
    PImp = other.PImp;
    return *this;
}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
inline const C3DVector& CScriptThing::GetPos() const
{
    if (PImp.IsNull()) return NullCoord;
    return PImp->GetPos();
}
template <> CSpawnedFunc<NScript::CV_HauntedHouseScript>::CSpawnedFunc(const CCharString&, unsigned long, NScript::CV_HauntedHouseScript*, void (NScript::CV_HauntedHouseScript::*)());   // 0x00E95F10
template <> CEntityScriptBinding<NScript::CV_HauntedHouseScript>::CEntityScriptBinding(const CCharString&, NScript::CV_HauntedHouseScript*, TAllocFunc, unsigned long);   // 0x00E95390 (ICF: one body for every T)

#ifdef _MSC_VER
extern template CScriptThing& std::vector<CScriptThing>::operator[](unsigned int);
#endif
#define FABLE_RETAIL_HAUNTED_MAIN_PASS33
#include "engine/CV_HauntedHouseScript.h"

namespace {
// Fidelity: scaffolding, not retail. Emit the inline virtual member.
void ReferenceHauntedMain(NScript::CV_HauntedHouseScript& script)
{
    script.CV_HauntedHouseScript::Main();
}
}
