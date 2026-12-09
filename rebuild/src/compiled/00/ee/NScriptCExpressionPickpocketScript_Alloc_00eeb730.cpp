// NScript::CExpression_PickpocketScript::Alloc(CScriptDataBase*,CGameScriptInterfaceBase&) -- allocate the original script with its game interface.
// Leaf: ?Alloc@CExpression_PickpocketScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Re-port (agent BEH67, run uNM; BEH66 DEBT): the row-local CLevelScriptNoMasterBase (an inline ctor of its own) is replaced by the shared
//   engine/CLevelScriptNoMasterBase.h with its add-only opt-in FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (the constructor in the class, as each
//   derived Alloc inlines it; R57-2: its out-of-line copy 0x00CDD2F0 is pick-any). The derived class stays row-local (no engine header models it).
//   Name fix: HEAD declared an OnPersist override; retail vtable 0x012F56A0 slot 4 is CScriptBase::OnPersist 0x00CBD4E0 and neither PDB has
//   ?OnPersist@CExpression_PickpocketScript (RegisterMain 0x00EEB670 / Main 0x00EEAEF0 / Init 0x00EEAEE0 are its overrides), so it is dropped.
//   The row-local preamble (CCharString, CVectorMap, CRuntimeScriptedEntityPersist, ... stand-ins for the old local base) is dropped: the shared
//   headers carry CScriptBase, so the row is the 0x00EE9450 form.
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Identity: proven; own RegisterAllScripts registration00cd9de0 literalExpression_Pickpocket ->factory00eeb730 ->ownvtable012f56a0. Exact PDB Alloc/data pointer/Game reference and public constructor(Game&) namesets. Data argument ignored.
// Model amendment: original protected CBaseClassNonCopyable ctor/dtor; genuine protected _List_base/rebound-node proxy and _Vector_base/end-storage proxy. Existing active vector APIs/bodies preserved verbatim; unused map/tree definitions removed.
// Layout: original typed CScriptBase64 (Threads list, EntityScripts/Bindings maps, runtime persist map) ->CLevelScriptNoMasterBase68 (Game+64), original own fields and PCsize68. No MasterScriptData here. Accepted main N228 shared typed prefix reused read-only; available handle headers aliased. Counted-pointer special members explicitly non-POD, original base ctor00cb8110/dtor00cbd510 external declarations. No fake flat vptr, extra callbacks or invented owner arguments.
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
// Port (agent BEH70, run scripts; PRIORITY beh69 headers): the row-local NScript::CExpression_PickpocketScript -> the shared
//   engine/CExpression_PickpocketScript.h, add-only opt-in FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE (base CLevelScriptNoMasterBase in
//   Ego_r.pdb and FableWin.pdb, the constructor in the class). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#include "engine/CLevelScriptNoMasterBase.h"
#define FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE
#include "engine/CExpression_PickpocketScript.h"
namespace NScript {
CScriptBase* FABLE_FASTCALL CExpression_PickpocketScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{
    return new CExpression_PickpocketScript(game);
}
}
