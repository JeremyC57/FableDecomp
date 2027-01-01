"""trial8.py : neighbours of 0075e4c0 whose Transfer copies differ from the homes"""
import sys,os,glob,re; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
ST=L7+'w/used/t8/'; D='#define FABLE_RETAIL_'; SZ='#include "engine/CPersistContext_TransferC3DVectorSize.h"\n'
def src(a): p=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; return p,open(p).read()
def put(a,t): p,_=src(a); q=ST+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w').write(t)
def rep(t,o,n): assert t.count(o)==1,(t.count(o),o[:60]); return t.replace(o,n)
p,t=src('00b0d360'); put('00b0d360',rep(t,'#include "engine/CPSCUpdateNormal.h"\n',SZ+'#include "engine/CPSCUpdateNormal.h"\n'))
p,t=src('00b1a870'); put('00b1a870',rep(t,'#include "engine/CPSCLight.h"\n',SZ+'#include "engine/CPSCLight.h"\n'))
p,t=src('00b17030'); put('00b17030',rep(t,D+'CPERSISTCONTEXT_TRANSFER_BODY\n',D+'CPERSISTCONTEXT_TRANSFER_BODY\n'+D+'CPERSISTTRAITS_BINARYIN_BODY\n'))
X=[]; p,t=src('004b05c0'); a=t.index('template<class T> inline void CPersistContext::Transfer('); b=t.index('CCharString __fastcall GFIntToCharString('); t=t[:a]+t[b:]
t,k=re.subn(r'#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION[^\n]*\n',lambda m:(X.append(m.group(0)),'')[1],t); assert k==1
for s in('CDATAINPUTSTREAM','CMEMORYDATAINPUTSTREAM','CDATAOUTPUTSTREAM'): t=rep(t,D+s+'\n','')
t=rep(t,D+'CPERSISTCONTEXT\n',D+'CPERSISTCONTEXT\n'+''.join(D+x+'\n' for x in('CPERSISTCONTEXT_NAMED_DEFAULTS','CPERSISTCONTEXT_GETDEFAULTVAL_BODY','CPERSISTCONTEXT_TRANSFER_BODY','CPERSISTTRAITS_BINARYIN_BODY','CMEMORYDATAINPUTSTREAM','CDATAINPUTSTREAM','CDATAOUTPUTSTREAM','PASS22_CPSCLIGHT_DATABASE_SERIALISE'))+X[0]); put('004b05c0',t)
p,t=src('00684610'); put('00684610',rep(t,'template <> void CPersistContext::Transfer<long>(','template <> inline void CPersistContext::Transfer<long>('))
p,t=src('00761c00'); put('00761c00',rep(t,'__declspec(noinline) void CPersistContext::Transfer<float>(','__declspec(noinline) inline void CPersistContext::Transfer<float>('))
R='00b0d360 00b1a870 00b17030 004b05c0 00684610 00761c00'.split(); 
for a,m in comp(ST,R,L7+'w/used/t8obj'): print(a,[x[-230:] for x in re.findall(r'[^\n]*error [^\n]*',m)][:5])
comp(None,R,L7+'w/used/obj')
