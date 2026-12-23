import os
f=os.environ['W']+'/rebuild/include/engine/CCodaContext.h'; t=open(f,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
assert 'CCODACONTEXT_GETUPDATE' not in t
a='    unsigned int GetHFReference()const{return m_uiHFReference;}'+nl; assert t.count(a)==1
t=t.replace(a,a+('#ifdef FABLE_RETAIL_CCODACONTEXT_GETUPDATE\n    // Retail opt-in (row 0x00C43A10; default off): SDK 2.10 ?GetUpdate@CCodaContext@@QBEIXZ (an in-class body).\n    unsigned int GetUpdate()const{return m_ffUpdate;}\n#endif\n').replace('\n',nl))
open(f,'w',encoding='utf-8',newline='').write(t)
