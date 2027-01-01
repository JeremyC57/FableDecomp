// CScriptBase::OnRegionUnloaded(const CCharString& region) -- pauses every spawned thread associated with the region that has just unloaded
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB7B60, length 87 bytes.
// Leaf: ?OnRegionUnloaded@CScriptBase@@QAEXABVCCharString@@@Z
// Retail bytes: as 0x00CB7B00 with `push 1`
// Callees: CCharString equality inlined around Compare(const char*, const char*) @ 0x00411570 (`__fastcall`), CSpawnedFuncBase::SetFuncAsPaused(bool) @ 0x00F359F0.
// Identity: the PDB names ?KillSpawnedFunction@CScriptBase@@QAEXABVCCharString@@K@Z, ?OnRegionLoaded@ / ?OnRegionUnloaded@CScriptBase@@QAEXABVCCharString@@@Z;
// CQuestManager::OnRegionLoaded / OnRegionUnloaded (0x004AFC00 / 0x004AFC30) call 0x00CB7B00 / 0x00CB7B60 on every active quest's
// script. Threads is the STLport list at +4 (PDB CScriptBase), each node holding a CCountedPointer<CSpawnedFuncBase> (object
// at node + 8); CSpawnedFuncBase has ID +0x14, Name +0x20, AssociatedRegionName +0x24 and FuncPaused +0x28 (PDB, engine
// header), the byte at +5 belongs to its script-thread base.
// Shape: the walk starts from the cached head (`mov eax,[ebx+4] ; mov edi,[eax] ; cmp edi,eax`) and re-reads the head at
// the loop end (the body writes memory); the argument's string block is re-read every iteration for the same reason.
// The manifest labels this body "CScriptBase::KillSpawnedFunction" (propagated from 0x00CB7AA0).
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFuncBase.h"

void CScriptBase::OnRegionUnloaded(const CCharString& region)
{
    for (std::list<CCountedPointer<CSpawnedFuncBase> >::iterator it = Threads.begin(); it != Threads.end(); ++it) {
        CSpawnedFuncBase* thread = it->Data;
        if (thread->AssociatedRegionName == region)
            thread->SetFuncAsPaused(true);
    }
}
