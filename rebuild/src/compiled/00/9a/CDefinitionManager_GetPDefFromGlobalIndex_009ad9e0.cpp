// CDefinitionManager::GetPDefFromGlobalIndex (overload 'b') @ 0x009ada10 (44 bytes).
//
// Genuine thiscall member returning CDefPointer<CDefClassBase> BY VALUE.
// MSVC7.1 passes the hidden return-value pointer as the FIRST explicit stack
// argument (this stays in ecx; retptr at [esp+4]; index at [esp+8]), and the
// callee cleans both stack args on return (ret 8).
//
// Body: ensures the def at globalIndex is resident (LoadDef), then looks it
// up in the manager's global index->entry table (this+0xa4), pulls the
// CDefClassBase* out of the entry (entry+0xc), stores it into the returned
// CDefPointer (a raw pointer at offset 0), and if non-null bumps the def's
// refcount (def+0x4), matching CDefPointer's copy/attach semantics.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Attach-and-addref constructor: writes the pointer into the (hidden,
//   caller-supplied) return slot and bumps the def's refcount if non-null.
//   Written this way so MSVC7.1 builds the CDefPointer directly in the
//   caller's retval slot (NRVO) instead of through a named local, which is
//   what makes the retptr store land BETWEEN the two register pops, exactly
//   as retail does.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009ad9e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const
{
    LoadDef(index);
    return InstantiatedDefs[index]->PDef;
}
