"""trial2.py VARIANT : 0075e4c0 with the shared Transfer<T> body of engine/CPersistContext.h (no local body)"""
import sys,os,glob,re; V=sys.argv[1]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
p=glob.glob(W+'rebuild/src/compiled/*/*/*_0075e4c0.cpp')[0]; t=open(p).read()
a=t.index('template <> void CPersistContext::Transfer<float>('); b=t.index('extern template void std::vector<CCharString>::_M_insert_overflow('); t=t[:a]+t[b:]
d='#define FABLE_RETAIL_CPERSISTTRAITS\n'; n=d+'#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY\n#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY\n#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM\n#define FABLE_RETAIL_CDATAINPUTSTREAM\n'
n+={'d':'#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE\n#define FABLE_RETAIL_SPLINE_TRAITS_SIZE_PASS29\n','a':'#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE\n#define FABLE_RETAIL_SPLINE_TRAITS_SIZE_PASS29\n','b':'#define FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR_BINARYIN\n','c':'#define FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR_BINARYIN\n'}[V[0]]
n+={'e':'#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27\n','f':'#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27\n','f0':'','fgh':'#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27\n','fghi':'#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27\n','fg':'#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27\n'}.get(V[1:],'')
assert t.count(d)==1; t=t.replace(d,n)
if V[0] in 'cd': t=t.replace('#include "engine/CPersistContext_TransferableComponent.h"\n','#include "engine/CPersistContext_TransferableComponent.h"\n#include "engine/CPersistContext_TransferC3DVectorSize.h"\n')
if 'g' in V:
    import re as _r; t,k=_r.subn(r'template <> inline [^\n]*GetDefaultVal<[^\n]*\n','',t); assert k==3; t=t.replace('#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS\n','#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS\n#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY\n')
if 'h' in V:
    z='extern template void std::vector<CCharString>::_M_insert_overflow('; assert z in t
    t=t.replace(z,''.join('extern template void CPersistContext::Transfer<%s>(const char*, %s&, const %s&);   // %s, called, not copied here\n'%(k,k,k,a) for k,a in (('float','0x00410620'),('long','0x00410BE0'),('CCharString','0x004109A0'),('C3DVector','0x004859AD')))+('extern template void CPersistContext::Transfer<C3DVector>(const char*, C3DVector&);   // 0x00485B44, called, not copied here\n' if 'i' in V else '')+z,1)
    t=t.replace('#include "engine/CPersistContext_TransferC3DVectorSize.h"\n','')
ST=L7+'w/used/trial_%s/'%V; q=ST+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w').write(t); [print(m[:1500]) for a,m in comp(ST,['0075e4c0'],L7+'w/used/trialobj_%s'%V)]
