// CTCExpression::OnCreate() -- when no expression def is set yet, take the parent def's expression sub-def and, if it names an expression, fetch that expression def into PDef
// Leaf: ?OnCreate@CTCExpression@@UAEXXZ
//
// Retail 0x007EEFE0, 130 bytes (plain `ret`; vtable 0x012401F4 slot 4, Ego_r.pdb
// `?OnCreate@CTCExpression@@UAEXXZ`; the catalog "CTCExpression::vfunc_4" is the slot name). Callees:
// CDefClassBase::GetSubDef<CExpressionSubDef> @ 0x005DA240 (pushes "CExpressionSubDef"), CTCBase::
// GetDefinitionManager() const @ 0x006869D0, CDefinitionManager::GetDef<CExpressionDef>(long, CDefPointer<const T>*) const
// @ 0x005F81BE (byte-twin template; the instantiation follows PDef's type, Ego_r CDefPointer<const CExpressionDef>); the defs'
// virtual slot 1 when a def pointer drops its last reference.
// Layout = Ego_r.pdb CTCExpression (0x10): PDef +0xc; retail CThing's def pointer object at +0x70; the
// sub-def's expression def index (CExpressionSubDef::ExpressionDef) at +0x28.
// Shared headers (ED2 2026-12-23): GetSubDef<T> is the shared body of engine/CDefClassBase_GetSubDef.h, called out of line; GetDef<CExpressionDef>
// is the shared size-mode body (home 0x005F81BE).
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_EXPRESSION_SPEED_INSTANCE_PASS26
#define FABLE_RETAIL_CEXPRESSIONSUBDEF
#define FABLE_RETAIL_CEXPRESSIONSUBDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTCEXPRESSION_ONCREATE_DECL
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CExpressionDef.h"
#include "engine/CExpressionSubDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCExpression.h"
#include "engine/CDefClassBase_GetSubDef.h"

void CTCExpression::OnCreate()
{
    if (PDef.IsNull()) {
        CDefPointer<const CExpressionSubDef> expression_sub_def;
        if (ParentThing->GetPBaseDef()->GetSubDef(&expression_sub_def) && expression_sub_def->ExpressionDef > 0)
            GetDefinitionManager().GetDef(expression_sub_def->ExpressionDef, &PDef);
    }
}
