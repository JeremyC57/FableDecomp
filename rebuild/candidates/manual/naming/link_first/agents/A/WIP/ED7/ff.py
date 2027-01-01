"""ff.py : one text of CRenderManagerCore::FlushRender for all rows. A = the row keeps its own body, with the debug build's text; B = no own body, the shared header's switch with that text"""
import os,re,sys,glob,subprocess; _a=sys.argv; sys.argv=['x','x','x']; sys.path.insert(0,os.environ['KEEP']); import copies7 as Z7; from lib7 import *; sys.argv=_a
K=os.environ['L']+'/kit_LEFT/'; H='rebuild/include/engine/CRenderManagerCore.h'; OV=K+'ov/'; os.makedirs(OV+os.path.dirname(H),exist_ok=True); os.makedirs(K+'o',exist_ok=True)
h=open(W+H,encoding='latin1').read(); i=h.index('#ifdef FABLE_RETAIL_CRENDERMANAGERCORE_FLUSHRENDER_FORCEINLINE'); j=h.index('    FABLE_FORCEINLINE void FlushRender()',i)
OLD='        SelectVertexBuffer(0, 0);\n        PD3DDevice->SetIndices(0);\n'; NEW='        long hr;                                                         // HRESULT\n        hr = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n        hr = PD3DDevice->SetIndices(0);\n'
k=h.index(OLD,j); h2=h[:k]+NEW+h[k+len(OLD):]
def comp(f,t,tag,ov):
    o=K+'o/'+tag+'.obj'; c=K+'o/'+tag+'.cpp'; open(c,'w',encoding='latin1').write(t); os.path.exists(o) and os.remove(o); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1])
    if ov: open(OV+H,'w',encoding='latin1').write(ov); env['FABLE_HDR_OVERLAY']=OV+'rebuild/include'
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',c,o],cwd=W,env=env,capture_output=True,text=True); return o if os.path.exists(o) else [l[-160:] for l in (r.stdout+r.stderr).split('\n') if 'error' in l][:2]
def leaf(f): return re.search(r'//\s*Leaf:\s*(\S+)',open(f,encoding='latin1').read())[1]
def judge(f,a,o,h0):
    if isinstance(o,list): return 'no object '+str(o)
    n=leaf(f); F=funcs(o); G=funcs(h0); w=Z7.eq(F[n][1],F[n][2],int(a,16)) if n in F else 'missing'; z=[x[:50] for x in F if x in G and x!=n and F[x]!=G[x]]; return ('own EQ' if not w else 'own NEQ %s'%str(w)[:80])+' others changed %d %s gone %d new %d'%(len(z),z[:2],len(set(G)-set(F)),len(set(F)-set(G)))
for a in _a[1:]:
    f=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f,encoding='latin1').read(); h0=comp(f,t,a+'_0',None); print(a,'head',judge(f,a,h0,h0),flush=True)
    m=re.search(r'(?m)^FABLE_FORCEINLINE void CRenderManagerCore::FlushRender\(\)\n\{\n(.*?)^\}\n',t,re.S)
    if m:
        b=re.sub(r' *(?:SelectVertexBuffer\(0, 0\)|PD3DDevice->SetStreamSource\(0, 0, 0, 0\));\n *PD3DDevice->SetIndices\(0\);\n','    long hr;                                                             // HRESULT\n    hr = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    hr = PD3DDevice->SetIndices(0);\n',m[1]); print('   A',judge(f,a,comp(f,t[:m.start(1)]+b+t[m.end(1):],a+'_A',None),h0),flush=True)
        t=t[:m.start()]+t[m.end():]
    d='#define FABLE_RETAIL_CRENDERMANAGERCORE_FLUSHRENDER_FORCEINLINE\n'; l=re.search(r'(?m)^#(define|include)',t).start(); t2=t if d in t else t[:l]+d+t[l:]
    print('   B',judge(f,a,comp(f,t2,a+'_B',h2),h0),flush=True)
