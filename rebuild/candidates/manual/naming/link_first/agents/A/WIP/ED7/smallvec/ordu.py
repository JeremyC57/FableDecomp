"""ordu.py : the order in which VC7.1 writes Clear, ~CSmallVector and clear of the three vectors: explicit instantiation in two orders and plain use in three forms (sections of the object, in file order),
with the destructor that calls Clear (switch CLEAR_CALLS, as in FableWin.exe) and with the one that has the body itself (the header without the switch)"""
import os,sys,subprocess; import mk; from mk import *
def forms(V,c):
    I={'~':'template %s::~CSmallVector();\n'%V,'Clear':'template void %s::Clear();\n'%V,'clear':'template void %s::clear();\n'%V if c else ''}; u='v->clear();' if c else 'v->resize(0, *v->begin());'
    return {'explicit Clear ~ clear':I['Clear']+I['~']+I['clear'],'explicit ~ clear Clear':I['~']+I['clear']+I['Clear'],'used: a local, then a call':'void F() { %s w, *v = &w; %s }\n'%(V,u),'used: call, then ~':'void F(%s* v) { %s }\nvoid G(%s* v) { v->~CSmallVector(); }\n'%(V,u,V),'used: ~, then call':'void G(%s* v) { v->~CSmallVector(); }\nvoid F(%s* v) { %s }\n'%(V,V,u)}
for (t,m,ob),N in ((NV,8),(E8,8),(EV,32)):
  for c in (1,0):
   print('== CSmallVector<%s, %d>, the destructor %s'%(t,N,'calls Clear' if c else 'has the body itself'))
   for n,b in forms('CSmallVector<%s, %d>'%(t,N),c).items():
    f=K+'u/ord.cpp'; o=K+'u/ord.obj'; open(f,'w').write(NEED[t]+(SW if c else SW.split('\n')[0]+'\n')+INC[t]+b); os.path.exists(o) and os.remove(o)
    subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'st/rebuild/include'),capture_output=True)
    if not os.path.exists(o): print('  %-26s does not compile'%n); continue
    import struct; d=open(o,'rb').read(); ns,_,sp,cnt,oh=struct.unpack_from('<HIIIH',d,2); st=sp+18*cnt; S2={}; i=0
    while i<cnt:
        r=d[sp+18*i:sp+18*i+18]; nm=r[:8].rstrip(b'\0') if r[:4]!=b'\0'*4 else d[st+struct.unpack('<I',r[4:8])[0]:].split(b'\0')[0]; sec=struct.unpack_from('<h',r,12)[0]
        if sec>0 and struct.unpack_from('<H',r,14)[0]==0x20 : S2[sec]=nm.decode()
        i+=1+r[17]
    print('  %-26s %s'%(n,' | '.join({LF['Clear']%m:'Clear',LF['~']%m:'~CSmallVector',LF['clear']%m:'clear'}[S2[s]] for s in sorted(S2) if S2[s] in (LF['Clear']%m,LF['~']%m,LF['clear']%m))))
