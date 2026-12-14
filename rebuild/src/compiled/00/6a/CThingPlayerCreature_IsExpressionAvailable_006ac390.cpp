// CThingPlayerCreature::IsExpressionAvailable(const CCharString& expressionName) -- true when the named CExpressionDef exists, the creature has an inventory (interface 0x11) and the inventory holds at least one of the expression's DummyObject item
// Grade: RELOCATION_MATCH -- same-TU noinline body of the by-reference LowerBound 0x004365B0, the map Find as ONE ternary pick, and the count call made through a free __forceinline wrapper CountOfType(inventory, defIndex) fed by that pick: the component lands in ecx before the def argument is loaded (the 0072af30 lever)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AC390, length 160 bytes (`ret 4`).
// Callees: CThing::PeekDefinitionManager @ 0x004C7990 (`[0x013B8A1C]+0x20`, `this` passed through), CDefinitionManager::
// GetDef<CExpressionDef>(const CCharString&, CDefPointer<const CExpressionDef>*) @ 0x00593666 (manifest label
// GetDef<CHeroPostcardGeneratorDef> is a byte-twin propagation), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// @ 0x004365B0, CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long) @ 0x005BDF08.
// Layout (retail): CThing presence bitset +0x20 (interface 0x11 = bit 17 of word 0), component map +0x44
// (as the landed 0x0074E460); CExpressionDef::DummyObject +0x70 [PDB +0x74]; the def's ref count +0x04 and
// its deleting release at virtual slot 1.
// Shape: GetDef fills a plain out slot (zero store between the pushes); retail loads the def from it once
// (edi) for every read and the release, so `out.Object` is copied into a small holder whose dtor releases it;
// the found flag, the presence test and the inventory count form one `&&` chain; on the success path the def
// has been dereferenced, so VC drops the dtor's null test there (`dec [edi+4] ; jne`), the fail path keeps it.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006ac390 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsExpressionAvailable@CThingPlayerCreature@@QBE_NABVCCharString@@@Z
// Flags: /O2 /Oy /W3
// Retain the const component map lookup at 004365B0, shared with PeekTC.
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_INLINE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_EXPRESSIONS
#define FABLE_RETAIL_CEXPRESSIONDEF_DEFINDEX
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORY
#include "stlport/fable_containers.h"
#include "engine/fable_nscript_forward.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CExpressionDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CTCInventory.h"

bool CThingPlayerCreature::IsExpressionAvailable(const CCharString& expressionName) const
{
    CDefPointer<const CExpressionDef> expression;
    const CTCInventory* inventory;
    if (PeekDefinitionManager().GetDef(expressionName, &expression) && PeekTC(TCI_INVENTORY, &inventory)) {
        if (inventory->GetNumberOfItemsOfTypeInInventory(expression->DummyObject) > 0)
            return true;
    }
    return false;
}
// Fidelity: scaffolding, not retail. Use the actual 00593666 size and frame settings
// for the out-of-line GetDef template instantiated after the caller.
#if defined(_MSC_VER)
#pragma optimize("s",on)
#pragma optimize("y",off)
#endif
