"""final8.py : the eight cures (account C's prepared texts of 2026-12-28 for seven, 0x007D2260 own text) compiled at the worktree's head: own function, the wrong copy, every other copy that is new or changed against its home, undefined names without an address"""
import os,sys,pickle,glob; sys.path.insert(0,os.environ['KEEP']+'/used2'); from trial import *
def own(a): return H(S1.get(a) or next((l for l in re.findall(r'^// Leaf: ([?@_]\S+)',R(a),re.M)),''))
def obj2(a,t):
    p=Q+os.path.basename(src(a)); open(p,'w').write(t); f=re.search(r"CompilerFlags = '([^']+)'",CAT[a]); f=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]; o=Q+a+'.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,o]+f,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): print(a,'COMPILE',r.stdout[-500:]); return None
    return o
RD=os.environ['L']+'/used2/ord/tmp1/ord/ready/rebuild/src/compiled/'
if __name__=='__main__':
    for a in ('0066ccc0','00a148d0','00df5c90','00436fb0','007d2260','004f932c','0053cef6','00b67ec0'):
        g=glob.glob(RD+'*/*/*_%s.cpp'%a)
        if g: t=open(g[0]).read()
        else: t=R(a); t=cut(t,'class CShoveHaPennyRegionDef {','};\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CSHOVEHAPENNYREGIONDEF_ASSIGN_MEMBERS\n#include "engine/CShoveHaPennyRegionDef.h"\n')
        o=obj2(a,t)
        if not o: continue
        A,_=syms(obj(a)); B,ub=syms(o); h,n=T[a]; G,_=syms(obj(h)); k=H(n); me=[z for z in A if z==own(a)] or [z for z in A if own(a) and z.startswith(own(a).split('@')[0])]
        print('==',a,'text of C' if g else 'own text','| own function',me and me[0][:50],'EQUAL' if me and A[me[0]]==B.get(me[0]) else 'DIFFERS','| wrong copy','gone' if k not in B else 'EQUAL to home' if B[k]==G[k] else 'differs','| undefined without an address',[u[:60] for u in ub if not ADDR(u) and not u.startswith(('__','??_C'))])
        for z,v in sorted(B.items()):
            x=ADDR(z)
            if z==k or z in me or A.get(z)==v or not x or x not in CAT: continue
            F,_=syms(obj(x)); print('     copy',z[:90],x,'equal' if F.get(z)==v else 'not in home object' if z not in F else 'DIFFERS from home','(new)' if z not in A else '(was %s)'%('equal' if F.get(z)==A[z] else 'different'))
