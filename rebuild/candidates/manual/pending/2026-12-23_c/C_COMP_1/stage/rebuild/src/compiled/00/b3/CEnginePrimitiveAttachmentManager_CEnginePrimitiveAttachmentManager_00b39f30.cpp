// CEnginePrimitiveAttachmentManager::CEnginePrimitiveAttachmentManager() -- the two base constructors (0x0099A2F0 on this, 0x00B59710 CEngineComponent at +4), both vtables, then the AttachedPrimitives list built with its malloc'd sentinel node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B39F30, length 61 bytes (64 with padding).
// Leaf: ??0CEnginePrimitiveAttachmentManager@@QAE@XZ
// The chunk label (CSpecialAbilitiesSummonSpellDef) is propagated: the vtables stored here, 0x012A1AB0 at +0
// and 0x012A1A78 at +4, are CEnginePrimitiveAttachmentManager's (rtti-vtables.tsv).
// Callees: 0x0099A2F0 (the primary base constructor, a vptr-only root), 0x00B59710 (CEngineComponent: vptr,
// a dword, two flags; 12 bytes), 0x00BFEA0E (malloc).
// The PDB (Ego_r, 28 bytes) puts AttachedPrimitives, a list<CEngineInternalAttachedPrimitiveInfo>, at +0x10;
// the retail list is the 4-byte STLport one (a single sentinel pointer, cf. GOTCHAS 24h), so the class is
// 0x14 bytes. Shape: both base constructors, the two vtable stores, then the inlined STLport `_List_base`
// constructor: the sentinel pointer cleared (`mov dword ptr [esi+10h],0`), a 0x14-byte node malloc'd
// (next, prev, 12-byte value), its next/prev pointed at itself and only then published -- the node is
// built in a local and the member assigned last.
#include "fable_compiler.h"
#define FABLE_RETAIL_PERSONAL_SCRIPT_LIST_DTOR_PASS26        // ~list with its clear and free expanded, as in the deleting destructor 0x00B3ADC0
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST                 // and no second body in ~_List_base
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEATTACHMENTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_LIST
#define FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_DTOR_INLINE
#include "engine/CEnginePrimitiveAttachmentManager.h"

CEnginePrimitiveAttachmentManager::CEnginePrimitiveAttachmentManager()
{
}
