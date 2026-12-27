// NScript::CQ_UndeadRisingScript::CQ_UndeadRisingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- two-argument constructor of a script-module
// Leaf: ??0CQ_UndeadRisingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// class whose vtable 0x012dfd3c has no RTTI locator (the script module), so it is named by its vtable address.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E0AFE0, length 54 bytes.
// Manifest label "CAIStateGroup_HoverHornetQueen" is propagated. Callee: CScriptBase::CScriptBase @ 0x00CB8110
// (the script root constructor, see GOTCHAS: "0x00CB8110 is the CScriptBase ctor, not CHeroMorphDef").
//
// Shape: a cousin of the __fastcall factories landed as Alloc_CVtable_* (0x00D67740 ...): root base ctor,
// the second argument stored at +0x40 and the first at +0x44 by an inlined abstract (`__declspec(novtable)`)
// intermediate base constructor -- both stores precede this class's vtable store, which a plain initialiser
// list cannot reproduce (it interleaves the vtable store between them) -- then six dwords at +60.. zeroed from one register by the inline constructor of an embedded
// state block (that is what keeps those stores BELOW the vtable store). `ret 8`: two stack arguments.
// Member names are descriptive.
// Naming wave 35: identity out-of-line copy of the ctor the Alloc 00e0e760 inlines: base CScriptBase ctor 0x00CB8110 on ecx, stores script vtable 012dfd3c, ret 8 (two args); PDB ??0CQ_UndeadRisingScript@NScript@@QAE@PAVCScriptDataBase@@...; outer CQ_UndeadRisingScript proven by its Main 00e0b160 entity registrations; was CVtable_012dfd3c::CVtable_012dfd3c (wave3/labels_alloc.tsv); PDB ??0CQ_UndeadRisingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z in FableWin.pdb.
//   Was `??0CVtable_12dfd3c@@QAE@PAVCScriptBase@@J@Z`; the class is renamed into NScript and takes the PDB parameter types, handed to the row's
//   argument-carrying base model unchanged (data = the first argument, stored at +0x44; the interface at +0x40); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CQ_UndeadRisingScript.h"

NScript::CQ_UndeadRisingScript::CQ_UndeadRisingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}

CScriptBase* FABLE_FASTCALL NScript::CQ_UndeadRisingScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_UndeadRisingScript(data, game);
}
