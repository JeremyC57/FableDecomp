// CTCInventoryItem::GetTattooCardDef() const -- the owner thing's definition's CTattooDef sub-definition as a counted pointer (null when the thing has no def or the sub-def is missing)
// Leaf: ?GetTattooCardDef@CTCInventoryItem@@QBE?AV?$CDefPointer@$$CBVCTattooDef@@@@XZ
// Name: Ego_r.pdb / FableWin.pdb have exactly two CTCInventoryItem::GetTattooCardDef overloads -- this instance getter
//   (`QBE`, CDefPointer<const CTattooDef>(void) const) and the static (long) one, which is the landed neighbour 0x005D9AA0
//   with the same shape for a manager-fetched def; neither PDB has the earlier descriptive name (FINDINGS chunk 379).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D93B0, 128 bytes, `ret 4` (hidden CDefPointer result). Callees:
// CDefClassBase::GetSubDef<CTattooDef>(CDefPointer&) 0x005B1EFC (landed; its type string is 'CTattooDef'),
// the def's virtual slot 1 (+4, the destroy-on-zero release). Unreferenced in the image (recovered from a
// mis-cut catalog row); placed among the CTCInventoryItem def getters (0x005D9A10 is the same shape for
// a manager-fetched def), so `this` is a thing component with its owner CThing at +4 and the thing's def
// pointer at +0x70 (retail offset, see CThing::ConstructFromParams 0x004CA0F7).
// Shape: a CDefPointer copy of the thing's def (the copy constructor's null test is shared with `if (def)`),
// a null out-pointer local filled by GetSubDef, `return out` (the result copy's addref and the local's
// release fold into `inc edx ; mov eax,edx ; dec eax`), else `return CDefPointer()`; the def copy is released last.
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x005B1EFC is called with its real body.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_CTCINVENTORYITEM_INSTANCE_TATTOOCARDDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCInventoryItem.h"

CDefPointer<const CTattooDef> CTCInventoryItem::GetTattooCardDef() const
{
    CDefPointer<const CThingBaseDef> def(ParentThing->GetPBaseDef());
    if (!def.IsNull()) {
        CDefPointer<const CTattooDef> card_def;
        if (def->GetSubDef(&card_def))
            return card_def;
    }
    return CDefPointer<const CTattooDef>();
}
