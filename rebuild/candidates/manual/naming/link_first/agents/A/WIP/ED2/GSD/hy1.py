import os; exec(open(os.environ['L']+'/gsd/base.py').read())
s=head('005bf654'); 
s=re.sub(r'void ReleaseDef_s7\(.*\n','',s)
i=s.index('static FABLE_FORCEINLINE bool DecRefToZero'); j=s.index('class CThing { public:'); s=s[:i]+s[j:]
s=s.replace('CDefPointer<CDefClassBase>','CDefPointer<const CDefClassBase>')
k=s.index('#include "fable_compiler.h"\n')
s=s[:k]+D(*'CCHARSTRING CWIDESTRING DEF_CLASS_BASE CCLASS CDEFSTRINGTABLE CRESOURCELIST CDEFINITIONMANAGER CHEROTITLEDEF CHEROTITLEDEF_TYPENAME'.split())+I('fable_string.h','engine/CDefPointer.h','engine/CDefClassBase.h','engine/CHeroTitleDef.h','engine/CDefClassBase_GetSubDef.h')+s[k:]
s=re.sub(r'(?s)namespace std \{ +// STL.*?\n\}\n|namespace std \{\n(?=template <unsigned int _Nb>).*?\n\}\n','',s) if 0 else s
open(g('005bf654'),'w').write(s)
