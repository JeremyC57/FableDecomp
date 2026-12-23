// CRegion::GetPRegionDef() const -- a counted copy of the region's definition pointer
// Leaf: ?GetPRegionDef@CRegion@@QBE?AV?$CDefPointer@$$CBVCRegionDef@@@@XZ
// Retail: Fable.exe @ 0x00419650, 19 bytes, `ret 4` (hidden result pointer). Catalog label CThing::GetPBaseDef is wrong
// (CThing's PBaseDef is far deeper, Ego_r.pdb +0x80). Evidence: its caller CWorld::UpdateRegionLoad 0x004A5297 passes
// the same local it hands to CRegion::GetDisplayName 0x006BBF20; Ego_r.pdb ?GetPRegionDef@CRegion@@QBE?AV?$CDefPointer@$$CBVCRegionDef@@@@XZ.
// Unit: an inline member of engine/CRegion.h (retail also expands it in place, 0x0069ADEE and 0x00930170), so its out-of-line copy is a pick-any COMDAT.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#include "engine/CRegion.h"

namespace {
// Fidelity: scaffolding, not retail. It takes the member's address so that the compiler emits the inline body as a
// COMDAT. Internal to this TU (hashed name), never called.
CDefPointer<const CRegionDef> (CRegion::* ReferenceGetPRegionDef())() const
{
    return &CRegion::GetPRegionDef;
}
}
