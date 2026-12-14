// Leaf: ?Main@CV_HauntedHouseScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3 /d2inlT73
// Inline-budget: use the explicit 00cd1fb1 instantiation and bind the
// final Return through its typed member pointer (00e95380 at +139f).
// Controller and owner trials are described in PROBES.md.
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
