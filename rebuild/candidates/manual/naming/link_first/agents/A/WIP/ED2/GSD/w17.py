import os; exec(open(os.environ['L']+'/gsd/base.py').read())
s=head('005af64e'); s,n=re.subn(r'template <> bool CDefClassBase::GetSubDef<CHeroTitleDef>.*?\n}\n','',s,flags=re.S); assert n==1
s=s.replace('#define FABLE_RETAIL_CHEROTITLEDEF\n',D('CHEROTITLEDEF','CHEROTITLEDEF_TYPENAME','CDEFCLASSBASE_GETSUBDEF_CHEROTITLEDEF_SIZE_BODY'),1)
s=s.replace('#pragma auto_inline(off)\n','// GetSubDef<CHeroTitleDef> 0x005B1E5A: the shared size body; its block ends with optimize("", on), so the row\'s two settings follow again.\n#include "engine/CDefClassBase_GetSubDef.h"\n#pragma optimize("y", off)\n#pragma optimize("s", on)\n#pragma auto_inline(off)\n',1)
open(g('005af64e'),'w').write(s)
