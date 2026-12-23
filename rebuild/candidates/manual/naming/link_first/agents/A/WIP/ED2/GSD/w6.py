import os
exec(open(os.environ['L']+'/gsd/w1.py').read().split("put('00774100'")[0])
def home(a,T,defs,size):
    s=head(a); c=re.match(r'(?://[^\n]*\n|\n)+',s)[0]
    c=c.replace('//   FableWin.pdb member set of the template','//   FableWin.pdb member set of the template')
    b=c.rstrip('\n')+'\n// ED2 2026-12-23: on the shared headers; the template body is engine/CDefClassBase_GetSubDef.h, so this copy is a pick-any COMDAT as every\n//   other instance of it (it was a strong explicit specialization on local stand-ins). The unnamed-namespace helper only names it.\n'
    b+=D('CCHARSTRING','DEF_CLASS_BASE','CCLASS','BASE_OBJECT','CDEFSTRINGTABLE','CRESOURCELIST','CDEFINITIONMANAGER','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY',*defs)
    b+=I('fable_string.h','engine/CSubDefClassBase.h','engine/CDefPointer.h','engine/CDefClassBase.h','engine/CDefinitionManager.h','engine/CDefClassBase_GetSubDef.h','engine/%s.h'%T)
    b+='''namespace {
bool (CDefClassBase::* ReferenceGetSubDef%s())(CDefPointer<const %s>*) const
{
    return &CDefClassBase::GetSubDef<%s>;
}
}
'''%(T,T,T)
    if size: b+='// VC7.1 compiles the template instance with the optimize state at the end of the file.\n#pragma optimize("s", on)\n'
    open(g(a),'w').write(b)
home('005da240','CExpressionSubDef',('CEXPRESSIONSUBDEF','CEXPRESSIONSUBDEF_STATGETTYPENAME'),0)
home('0074f6a0','CContainerRewardHeroDef',('REWARD_PICKUP_PASS27','CCONTAINERREWARDHERODEF_STATGETTYPENAME_INLINE'),0)
home('00788e53','CTrapDef',('CTRAPDEF_STATGETTYPENAME','CDEFPOINTER_SETDYNAMICCAST_REREAD'),1)
