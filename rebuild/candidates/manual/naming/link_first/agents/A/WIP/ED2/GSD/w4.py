import os
exec(open(os.environ['L']+'/gsd/w1.py').read().split("put('00774100'")[0])
put('007eefe0',D('CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY','CDEFCLASSBASE_EXPRESSION_SPEED_INSTANCE_PASS26','CEXPRESSIONSUBDEF','CEXPRESSIONSUBDEF_STATGETTYPENAME','CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY','CDEFINITIONMANAGER_GETDEF_CEXPRESSIONDEF_SIZE_BODY','CDEFPOINTER_SETDYNAMICCAST_REREAD')+B.replace('#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE\n','').replace('#define FABLE_RETAIL_CTCSHOP\n','')+D('CTCEXPRESSION_ONCREATE_DECL')+I('stlport/fable_containers.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CExpressionDef.h','engine/CExpressionSubDef.h','engine/CGameDefinitionManager.h','engine/CTCExpression.h','engine/CDefClassBase_GetSubDef.h')+'''
void CTCExpression::OnCreate()
{
    if (PDef.IsNull()) {
        CDefPointer<const CExpressionSubDef> expression_sub_def;
        if (ParentThing->GetPBaseDef()->GetSubDef(&expression_sub_def) && expression_sub_def->ExpressionDef > 0)
            GetDefinitionManager().GetDef(expression_sub_def->ExpressionDef, &PDef);
    }
}
''')
