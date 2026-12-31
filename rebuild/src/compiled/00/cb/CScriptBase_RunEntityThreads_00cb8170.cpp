// CScriptBase::RunEntityThreads() -- give every active entity script one script frame (over a snapshot of the map) and drop the ones that finished from the live map
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB8170, 173 bytes (`ret`, thiscall).
// Identity: Ego_r.pdb `?RunEntityThreads@CScriptBase@@...`; tail-called from CScriptBase::RunSubThreads 0x00CB8220 (after
//   RunSpawnedFunctions 0x00CB7C40). The manifest label "ScriptEntity_UpdateSpawnedFunctions" is descriptive.
// Callees: vector copy constructor 0x00CBB020 (out of line, its body visible: FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE), CScriptBase::UpdateSpawnedFunction 0x00CB7950,
//   CVectorMap LowerBound 0x00CB9840 / UpperBound 0x00CB98A0, __copy 0x00CBB120, __destroy_aux 0x00CBB1B0, free 0x00BFEA14.
// Shape: the snapshot is a whole CVectorMap copy (16 bytes: that gives retail's 0x18 frame; its dead Dirty copy is
//   dropped), iterated while finished scripts are erased from the live map (CVectorMap::EraseFromKey).
//   The visible vector copy-constructor body keeps the snapshot's start pointer in edi across the final _Destroy.
//   The inlined erase is STLport 4.6's `__copy_ptrs(last, _M_finish, first, _TrivialAss())`; the counted copy
//   0x00CBB120 stands out of line with its body visible (FABLE_RETAIL_STLP_COPY_NOINLINE): it never reads its tag, so VC7.1 homes the
//   random_access_iterator_tag temporary on the shared tag byte [esp+17h] with the two __false_type tags (declared only, it took [esp+16h]).
// Leaf: ?RunEntityThreads@CScriptBase@@IAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_ERASEFROMKEY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_VECTOR_ERASE_CONST_SOURCE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CASuspendableProcess.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CActiveEntityScriptBase.h"
#include "engine/CVectorMap.h"
#include "engine/CScriptBase.h"

void CScriptBase::RunEntityThreads()
{
    CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > scripts(EntityScripts);
    for (CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::iterator it = scripts.begin(); it != scripts.end(); ++it)
        if (UpdateSpawnedFunction(it->second.Data))
            EntityScripts.EraseFromKey(it->first);
}
