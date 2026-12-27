// NScript::CQS_ScytheInfoScript::CQS_ScytheInfoScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- base record set, the two arguments stored, then two empty STLport maps (header node allocated and self-linked)
// Leaf: ??0CQS_ScytheInfoScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E299F0, length 113 bytes (padded to 128).
// Label correction: the catalog "CParticleMorphs_HeroMorphDef::CHeroMorphDef" is propagated and wrong. The base ctor 0x00CB8110
// stores vtable 0x012C1648 (its destructor is 0x00CBD510 in this chunk), this ctor stores 0x012E22C8, and the only caller is the
// `__fastcall` factory 0x00E2AB00 (`new` of 0x64 bytes, its ecx/edx arguments forwarded as (a, b)). No RTTI row for either
// vtable, so both classes are named by address.
// Callees: the base ctor @ 0x00CB8110, malloc @ 0x00BFEA0E (each map's 0x18 / 0x24-byte header node).
// Shape: the two argument words stored after the base call and BEFORE the derived vtable store belong to an inline
// `__declspec(novtable)` intermediate base's initialiser list (as the derived class's own initialisers they land after the
// vtable store); each map is STLport's _Rb_tree: the base part nulls and allocates the header, the derived part zeroes the
// count, then _M_empty_initialize colours it red, nulls the root and self-links leftmost/rightmost (re-reading the header).
// Naming wave 35: identity level-script ctor: called by the Alloc 00e2ab00 on the new block, stores script vtable 012e22c8; PDB ??0CQS_ScytheInfoScript@NScript@@QAE@PAVCScriptDataBase@@...; outer CQS_ScytheInfoScript proven by its Main 00e29b20 entity registrations; was CScriptRecordSet_00e299f0::CScriptRecordSet_00e299f0 (wave3/labels_alloc.tsv); PDB ??0CQS_ScytheInfoScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z in Ego_r.pdb / FableWin.pdb.
//   Was `??0CScriptRecordSet_00e299f0@@QAE@JJ@Z`; the class is renamed into NScript and takes the PDB parameter types, handed to the row's
//   argument-carrying base model unchanged (data = the first argument, stored at +0x44; the interface at +0x40); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CUTSCENE_ACTOR_CLEAR_SIZE_PASS31
#define FABLE_RETAIL_SCYTHE_INFO_PASS30
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CQS_ScytheInfoScript.h"

NScript::CQS_ScytheInfoScript::CQS_ScytheInfoScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
