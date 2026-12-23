# ed5.py: CCodaListener.h opt-in (run once)
import os
f=os.environ['W']+'/rebuild/include/engine/CCodaListener.h'; t=open(f,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
assert 'CCODALISTENER_LIFETIME' not in t
a=' void Commit();'+nl; assert t.count(a)==1
t=t.replace(a,('''#ifdef FABLE_RETAIL_CCODALISTENER_LIFETIME
 // Retail opt-in (rows 0x00C3DCD0, 0x00C3D660, 0x00C40410; default off): SDK 2.10 members of CodaListener.obj / CodaContext.obj. The constructor and
 // Release are in-class bodies there; the game's class table has the destructor only, so Release is not virtual here.
 CCodaListener():m_ffUpdate(0x80000000){}
 bool Create();
 void Release(){m_ffUpdate=0x80000000;}
#endif
''').replace('\n',nl)+a)
open(f,'w',encoding='utf-8',newline='').write(t)
