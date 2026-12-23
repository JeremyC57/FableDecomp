"""sib.py: for the CVectorMap/list rows whose headers do not compile alone: take the preamble of a landed row that uses the same element type"""
import sys; sys.argv=sys.argv[:1]
from decide2 import *
KEY={'004405d0':'CScriptScreenText','00440cb0':'CScriptScreenText','00440d40':'VCWideString@@','004d2600':'EConversationAttitude','005e3cb0':'CAnimComponentBase','005e3d50':'CAnimationEntry','005e3d70':'CAnimationEntry','006bf700':'CRegisteredMusicEntry','006bf720':'CRegisteredMusicEntry','00722070':'CTextureLayer','007220c0':'CTextureLayer','007442d0':'CRegisteredModeInfo','007442f0':'CRegisteredModeInfo','007cbc20':'VCThingObject@@@@_N','0081e1d0':'CEntry@CParticleMorphs','0086e070':'CTextureMorph@CRandom','0086e090':'CSkeletalMorph@CRandom','00af3c10':'CRegisteredPSCInfo'}
t0=time.time(); c=collections.Counter()
for a,k in KEY.items():
    if time.time()-t0>95: print('more at',a); break
    if ('SH2',a) in proof.P and proof.P[('SH2',a)][2]=='equal': continue
    kind,p,new,ev=DEC[a]; q=p[0]
    cand=[x for x,n in selfn.items() if k in n and x!=a and n.startswith('?') and x in src]
    want='CVectorMap' if kind=='cvm' else 'list'
    def rank(x):
        T=open(src[x],errors='replace').read(); return (-(want in T and re.search(r'\ntemplate ',T) is not None),-(want in selfn[x]),len(T))
    cand.sort(key=rank); done=None; last=''
    for x in cand[:5]:
        T=open(src[x],encoding='utf-8',errors='surrogateescape').read()
        ls=T.split('\n'); i=[j for j,l in enumerate(ls) if re.match(r'template\s+(?!<)',l)]
        if not i: continue
        pre='\n'.join(l for l in ls[:i[-1]] if not l.startswith('//'))
        pre=re.sub(r'^\s*/\*.*?\*/','',pre,flags=re.S).strip('\n')
        ns=pre.count('{')-pre.count('}')
        tail=''
        if kind=='cvm':
            inst='template void %s::%s();\n'%(q,p[1])
            if ns==1 and re.search(r'namespace std\s*\{',pre): pre+='\n}'
            t0_='\n'+inst
        else:
            inst='template %s::~%s();\n'%(q,'_List_base' if p[2]=='b' else 'list')
            if ns==1: pre+='\n}'
            t0_='\n'+inst
        t='// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s\n// Name: %s.\n// Model: as the landed row 0x%s.\n%s%s'%(inst.strip()[9:-1],new,a.upper(),ev,x.upper(),pre.strip('\n'),t0_)
        r=finish(a,new,t,'SH2',kind); last=(x,r[:230])
        if r.startswith('equal'): done=x; break
    c['equal' if done else 'no']+=1; print(a,'equal like '+done if done else ('NO',last,len(cand)))
proof.save(); print(c)
