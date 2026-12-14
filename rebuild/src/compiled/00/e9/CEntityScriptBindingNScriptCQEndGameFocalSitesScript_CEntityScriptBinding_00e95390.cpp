// CEntityScriptBinding<NScript::CQ_EndGameFocalSitesScript>::CEntityScriptBinding(const CCharString& name, CQ_EndGameFocalSitesScript* parentScript, ClassAllocFunc allocFunc, unsigned long flags) -- the class-allocator binding constructor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E95390, length 53 bytes (64 with int3 padding).
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30. Vtable 0x012ECC98.
// Layout from the PDB (CEntityScriptBinding<NScript::CQ_EndGameFocalSitesScript>, 28 bytes): base
// CEntityScriptBindingBase (vptr only) +0, EntityScriptName +4, PParentScript +8, Func (member-function
// pointer) +0xc, ClassAllocFunc +0x10, ClassAllocValid +0x14, Flags +0x18 -- the same offsets the landed
// CreateActiveEntityScript bodies (0x00D82210 and siblings) read. Four arguments (`ret 0x10`), matching the
// manifest's parameter list; this is the overload that binds a class allocator, so Func is left untouched
// and ClassAllocValid is set to true.
// Shape: the derived vtable store sits between the name push and the copy-constructor call (the base has no
// constructor of its own, so only one vtable store is emitted); the three dword members are stored after the
// call in the scheduler's order (+0x18, +8, +0x10) and the bool last.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The script class is single-inheritance, so its member-function pointer (Func) is one dword (PDB: Func +0xc,
//   ClassAllocFunc +0x10); an incomplete forward declaration would give the 16-byte general form.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00e93eb0/respell/00e95390 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$CEntityScriptBinding@VCV_HauntedHouseScript@NScript@@@@QAE@ABVCCharString@@PAVCV_HauntedHouseScript@NScript@@P6I?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@ZK@Z
// Flags: /O2 /Oy /W3
// The four factories supply a __fastcall parent reference callback.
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
#include "engine/CV_HauntedHouseScript.h"
#include "engine/CEntityScriptBinding.h"

typedef NScript::CV_HauntedHouseScript Haunted;
template CEntityScriptBinding<Haunted>::CEntityScriptBinding(
    const CCharString&, Haunted*, CEntityScriptBinding<Haunted>::TAllocFunc, unsigned long);
