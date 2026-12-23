import os,re
exec(open(os.environ['L']+'/gsd/w1.py').read().split("put('00774100'")[0])
def sub(a,T,defs,extra=()):
    s=head(a); m=re.search(r'(?:#pragma auto_inline\(off\)\n)?template <> bool CDefClassBase::GetSubDef<%s>.*?\n}\n(?:#pragma auto_inline\(on\)\n)?'%T,s,re.S); keepoff='' if m[0].endswith('(on)\n') or not m[0].startswith('#pragma') else '#pragma auto_inline(off)\n'
    s=s[:m.start()]+keepoff+s[m.end():]; k=s.index('#pragma optimize("s", on)   // the TU'); s=s[:k]+'#include "engine/CDefClassBase_GetSubDef.h"\n'+s[k:]
    i=re.search(r'^#define',s,re.M).start(); s=s[:i]+D(*defs)+s[i:]; open(g(a),'w').write(s)
sub('005b0aac','CHeroTitleDef',('CDEFCLASSBASE_GETSUBDEF_CHEROTITLEDEF_SIZE_BODY','CHEROTITLEDEF_TYPENAME'))
sub('005f4c8f','CExpressionSubDef',('CDEFCLASSBASE_EXPRESSION_SPEED_INSTANCE_PASS26','CEXPRESSIONSUBDEF_STATGETTYPENAME'))
