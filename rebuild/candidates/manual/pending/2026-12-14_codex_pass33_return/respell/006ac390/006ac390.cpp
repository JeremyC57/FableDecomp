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
