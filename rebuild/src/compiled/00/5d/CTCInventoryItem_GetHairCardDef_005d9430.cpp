// CTCInventoryItem::GetHairCardDef() -- the owner thing's definition's CHairCardDef sub-definition as a counted pointer (null when the thing has no def or the sub-def is missing)
// Leaf: ?GetHairCardDef@CTCInventoryItem@@QBE?AV?$CDefPointer@$$CBVCHairCardDef@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D9430, 128 bytes, `ret 4` (hidden CDefPointer result). Callees:
// CDefClassBase::GetSubDef<CHairCardDef>(CDefPointer&) 0x005DA180 (landed; its type string is 'CHairCardDef'),
// the def's virtual slot 1 (+4, the destroy-on-zero release). Unreferenced in the image (recovered from a
// mis-cut catalog row); placed among the CTCInventoryItem def getters (0x005D9A10 is the same shape for
// a manager-fetched def), so `this` is a thing component with its owner CThing at +4 and the thing's def
// pointer at +0x70 (retail offset, see CThing::ConstructFromParams 0x004CA0F7).
// Shape: a CDefPointer copy of the thing's def (the copy constructor's null test is shared with `if (def)`),
// a null out-pointer local filled by GetSubDef, `return out` (the result copy's addref and the local's
// release fold into `inc edx ; mov eax,edx ; dec eax`), else `return CDefPointer()`; the def copy is released last.
// Name fix (PLAN6 P2_GSD_2): moved off the row-local CDefBase / CDefPointer / CDefClassBase / CThing / CTCInventoryItem stand-ins and the
// same-TU stand-in body ?GetSubDefHairCard@CDefClassBase@@QAE_NAAUCDefPointer@@@Z onto the shared headers (the 0x005D9A10 form): the callee
// is CDefClassBase::GetSubDef<CHairCardDef> with its template body (engine/CDefinitionManager.h FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY:
// the noinline body lets VC7.1 see that the out slot does not escape; declaration only reloads it after the call), its pick-any copy
// equal to the home 0x005DA180; engine/CDefPointer.h FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY makes the TU's
// CDefPointer<CDefClassBase> Release / destructor copies the size-mode homes' bodies (0x00485033 / 0x0048550C, 2026-12-18 coordinator
// ruling). The self takes its PDB spelling
// ?GetHairCardDef@CTCInventoryItem@@QBE?AV?$CDefPointer@$$CBVCHairCardDef@@@@XZ (Ego_r.pdb 0x0055A390 / FableWin.pdb 0x01E01970; Ego_r keeps
// the 0x80-byte step from GetTattooCardDef 0x0055A310, the landed twin 0x005D93B0), declared by engine/CTCInventoryItem.h
// FABLE_RETAIL_CTCINVENTORYITEM_INSTANCE_HAIRCARDDEF.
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
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CHAIRCARDDEF_TYPENAME
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_CTCINVENTORYITEM_INSTANCE_HAIRCARDDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHairCardDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCInventoryItem.h"

CDefPointer<const CHairCardDef> CTCInventoryItem::GetHairCardDef() const
{
    CDefPointer<const CThingBaseDef> def(ParentThing->GetPBaseDef());
    if (!def.IsNull()) {
        CDefPointer<const CHairCardDef> card_def;
        if (def->GetSubDef(&card_def))
            return card_def;
    }
    return CDefPointer<const CHairCardDef>();
}
