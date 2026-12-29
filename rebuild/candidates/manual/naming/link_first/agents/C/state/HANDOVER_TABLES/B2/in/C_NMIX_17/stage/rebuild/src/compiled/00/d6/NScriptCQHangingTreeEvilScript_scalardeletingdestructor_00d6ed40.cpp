// NScript::CQ_HangingTreeEvilScript::`scalar deleting destructor'(unsigned int flags) -- the destructor (expanded), then free the object when bit 0 is set
// Leaf: ??_GCQ_HangingTreeEvilScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D6ED40, 30 bytes, thiscall, `ret 4`; calls 00d6ed60=NScript::CQ_HangingTreeEvilScript::~CQ_HangingTreeEvilScript ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Identity (naming wave 35, family sdd): outer script vtable 012d1f98 slot 0 (slot 1 RegisterMain pushes "Main" 0x012C2F94); enclosing 00d69480 (slot 2) registers 8 entity scripts whose PDB Alloc outer is CQ_HangingTreeEvilScript; PDB ??_G/??1CQ_HangingTreeEvilScript@NScript@@; refs=1; was CVtable_012d1f98::`scalar deleting destructor'.
//   ??_GCQ_HangingTreeEvilScript@NScript@@UAEPAXI@Z (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv); PDB: Ego_r.pdb / FableWin.pdb ??_ECQ_HangingTreeEvilScript@NScript@@UAEPAXI@Z; Ego_r.pdb / FableWin.pdb ??1CQ_HangingTreeEvilScript@NScript@@UAE@XZ.
//   Was:  (catalog stand-in CVtable_012d1f98, Leaf `vector_deleting_destructor').
// Classes: all from the shared headers. The deleting destructor is written with the class table, so the unit constructs an object.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CQ_HANGINGTREEEVIL_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HangingTreeEvilScript.h"

namespace {
// Fidelity: scaffolding, not retail: never called. Constructs an object through the header's scaffolding constructor, so that the unit emits the
// class table and with it the deleting destructor.
CScriptBase* EmitScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CQ_HangingTreeEvilScript(data, game, 0);
}
}
