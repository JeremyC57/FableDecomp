import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from i3 import *
PR={'none':'',
 'loc':'void ZProbe() { %s h; }\n'%H,
 'loc2':'void ZProbe() { %s h; h.Release(); }\nvoid ZProbe2() { %s h; h.Release(); }\n'%(H,H),
 'del':'void ZProbe(%s* h) { delete h; }\n'%H,
 'exp':'void ZProbe(%s* h) { h->%s::~%s(); }\n'%(H,H,H),
 'ptr':'void ZProbe(CCountedPointer<%s>* h) { h->~CCountedPointer(); }\n'%H,
 'inl':'inline void ZIn() { %s h; }\nvoid (*ZProbe())() { return &ZIn; }\n'%H}
if __name__=='__main__':
    J=[]
    for kp in ('','orch'):
        h,e=hd(kp,'')
        for n,x in PR.items():
            for pr in (('','',''),('','0','0')):
                if kp and n not in('loc','inl','exp'): continue
                m=main(*pr,ret='return')
                J.append(('i5%s_%s_%s'%(kp[:1],n,'00' if pr[1] else 'np'),whole(x+m,head=h),F0))
                if n in('loc','inl') and not kp: J.append(('i5z%s_%s_%s'%(kp[:1],n,'00' if pr[1] else 'np'),whole(m,head=h)+x,F0))
    rep(J)
