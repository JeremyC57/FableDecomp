// NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttacker::OnPredicateFail() -- a zombie near the centre died: the next lamp lights up, in a thread of the script
// Leaf: ?OnPredicateFail@CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_UndeadRisingScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E0DE90, 428 bytes (432 with padding), plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, operator+(const CCharString&,
//   const CCharString&) 0x0099F570 (`__fastcall`), operator new 0x00BFEA1A, CSpawnedFuncBase 0x00CDD450 (CSpawnedFunc
//   vtable 0x012DFD50), CScriptBase::AddSpawnedFunction 0x00CB7E50, CQ_UndeadRisingScript::ActivateNextLamp 0x00E0E040,
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC; CScriptThing slots 6 GetPos and 77 IsNull (inline bodies for the
//   local, virtual on Me); through the interface (+4) GetThingWithScriptName (slot 72, hidden result). The zero vector
//   0x0143E8E0, 36.0f 0x0126007C.
// Strings: "UndeadRisingCentre" 0x012DFE6C, "ParentClass." 0x012C9934, "ActivateNextLamp" 0x012E00B4, "" 0x0122D70E.
// Layout: the entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14 (Ego_r.pdb).
// Shape: the spawned name is two explicit temporaries joined by operator+ and the region an explicit CCharString(""),
//   built after the new-expression; the distance test is the inline (a - b).MagSquared() against 36.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
inline CScriptThing::~CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
inline bool CScriptThing::IsNull() const { const CScriptThing* imp = PImp.Data; return imp == 0 || imp->IsNull(); }
#include "engine/CQ_UndeadRisingScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"

void NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttacker::OnPredicateFail()
{
    CScriptThing centre = Game->GetThingWithScriptName("UndeadRisingCentre");
    if (!centre.IsNull() && (Me.GetPos() - centre.GetPos()).GetSquaredMagnitude() < 36.0f)
        ParentClass.AddSpawnedFunction(new CSpawnedFunc<CQ_UndeadRisingScript>(CCharString("ParentClass.") + CCharString("ActivateNextLamp"), 0, &ParentClass, &CQ_UndeadRisingScript::ActivateNextLamp), CCharString(""));
}
