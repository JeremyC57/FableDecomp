"""st2.py ROW... (FABLE_ROOT=$L/viewst): HEAD's object v the draft's: own function, tables, every other function; the two members against Fable.exe. -> $L/cure/ST2.tsv"""
import os,sys,re
sys.path.insert(0,os.environ['KEEP']); R=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C
L=os.environ['L']; O=L+'/cure/o_st'; os.makedirs(O,exist_ok=True); N={0x4aaa60:'?GetPThing@CScriptThing@@UBEPAVCThing@@XZ',0x4ab130:'?IsAlive@CScriptThing@@UBE_NXZ'}
have={l[:8] for l in open(L+'/cure/ST2.tsv')} if os.path.exists(L+'/cure/ST2.tsv') else set()
for a in R:
    if a in have: continue
    kv=C.ent[a]; s=C.text(kv); f=C.own(a,s) or ''; t=open(L+'/viewst/draft/%s.cpp'%a,errors='surrogateescape').read()
    r=[C.comptext(s,O+'/h.obj',kv),C.comptext(t,O+'/n.obj',kv)]
    if r!=[True,True]: x='FAIL %s'%str(r[1])[-200:].replace('\n',' ').replace('\t',' ')
    else:
        F0,V0=C.read(O+'/h.obj'); F1,V1=C.read(O+'/n.obj'); f=f if f in F0 else re.sub('A0x[0-9a-f]{8}@','A0x0@',f)
        ch=[n for n in F1 if F0.get(n,(0,))[:2]!=F1[n][:2]]+[n for n in F0 if n not in F1]; m=[]
        for h,n in N.items():
            if n in F0 or n in F1: m.append('%08x %s -> %s'%(h,C.SB.check(O+'/h.obj',h,n) if n in F0 else 'none',(C.SB.check(O+'/n.obj',h,n)+(' sel %s'%F1[n][2])) if n in F1 else 'none'))
        oth=[n for n in ch if n not in N.values()]
        x='\t'.join(['OK' if f in F0 and F0[f][:2]==F1.get(f,(0,))[:2] and V0==V1 and not oth and all('-> SAME sel 2' in y or '-> none' in y for y in m) else 'LOOK','own %s'%('same' if f in F0 and F0[f][:2]==F1.get(f,(0,))[:2] else 'CHANGED'),'tables %s'%('same' if V0==V1 else 'CHANGED'),' | '.join(m),'others changed: '+' '.join(x[:60] for x in oth)])
    open(L+'/cure/ST2.tsv','a').write(a+'\t'+x+'\n')
