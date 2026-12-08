// NScript::CExpression_FishScript::Alloc(CScriptDataBase*,CGameScriptInterfaceBase&) -- allocate the original script with its game interface.
// Leaf: ?Alloc@CExpression_FishScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Re-port (agent BEH67, run uNM; BEH66 DEBT): the row-local CLevelScriptNoMasterBase and CExpression_FishScript are replaced by the shared
//   engine/CExpression_FishScript.h under its add-only opt-in FABLE_RETAIL_CEXPRESSION_FISHSCRIPT_NOMASTERBASE (the PDB base CLevelScriptNoMasterBase,
//   the in-class ctor, Init, Alloc) on engine/CLevelScriptNoMasterBase.h FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (R57-2).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Identity: proven; own RegisterAllScripts registration00cd9b7c literalExpression_Fish ->factory00ee9f00 ->ownvtable012f54e4. Exact PDB Alloc/data pointer/Game reference and public constructor(Game&) namesets. Data argument ignored.
// Model amendment: original protected CBaseClassNonCopyable ctor/dtor; genuine protected _List_base/rebound-node proxy and _Vector_base/end-storage proxy. Existing active vector APIs/bodies preserved verbatim; unused map/tree definitions removed.
// Layout: original typed CScriptBase64 (Threads list, EntityScripts/Bindings maps, runtime persist map) ->CLevelScriptNoMasterBase68 (Game+64), original own fields and PCsize72. No MasterScriptData here. Accepted main N228 shared typed prefix reused read-only; available handle headers aliased. Counted-pointer special members explicitly non-POD, original base ctor00cb8110/dtor00cbd510 external declarations. No fake flat vptr, extra callbacks or invented owner arguments.
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#define FABLE_RETAIL_CEXPRESSION_FISHSCRIPT_NOMASTERBASE
#include "engine/CExpression_FishScript.h"
CScriptBase* FABLE_FASTCALL NScript::CExpression_FishScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{
    return new CExpression_FishScript(game);
}
