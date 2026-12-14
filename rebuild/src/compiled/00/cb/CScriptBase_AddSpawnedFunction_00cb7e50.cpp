// CScriptBase::AddSpawnedFunction(CGuiVar* var, const CCharString& name) -- name the GUI variable and append a counted pointer to it to the struct's variable list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB7E50, length 135 bytes.
// Callees: CCharString::operator= @ 0x0099EFB0, operator new @ 0x00BFEA1A (the 12-byte count block),
// malloc @ 0x00BFEA0E (the 16-byte list node), operator delete @ 0x00BFE9BC; the block's destroy function is
// DeleteData @ 0x00CB8D10 (`__fastcall`, `if (p) p->Destroy(1)`).
// Shape: the prev link read into a local before the stores (else the lane re-reads head->prev). The counted pointer is {object, block}; its block is {count, destroy function, object} built only
// for a non-null object (`new`'s own null test), the list push_back is inlined (the head read before the node
// malloc, the value placement-copied with its null test and add-ref, then linked before the head), and the
// temporary's release calls the destroy function with the block's object in ecx before deleting the block.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00e93eb0/respell/00cb7e50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
// AssociatedRegionName is the string at +24. Threads starts at +4.
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CScriptBase.h"

#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"

void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* function, const CCharString& region)
{
    function->AssociatedRegionName = region;
    Threads.push_back(CCountedPointer<CSpawnedFuncBase>(function));
}
