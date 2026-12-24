"""rs3_state.py TEXTDIR OUTDIR ROW... : rows whose RS3 text is right but whose ??_G / destructor copies are not (step 6 refuses): tries the optimize state at the end of the file and behind the includes; keeps a text
 when the own function is HEAD's, no landed copy gets worse and no ??_G / ??1 copy with a landed home is wrong. Prints the setting."""
import os,sys,re
sys.path.insert(0,os.environ['KEEP']); av=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C
IN,OU=av[:2]; os.makedirs(OU,exist_ok=True); L=os.environ['L']+'/rs3'
for a in av[2:]:
    kv=C.ent[a]; s=C.text(kv); f=C.own(a,s) or ''; t0=open(IN+'/%s.cpp'%a,errors='surrogateescape').read(); C.comptext(s,L+'/t/sh.obj',kv); F0,V0=C.read(L+'/t/sh.obj'); R0=C.rate(L+'/t/sh.obj',F0); f=f if f in F0 else re.sub('A0x[0-9a-f]{8}@','A0x0@',f); best=None; os.environ['TC_TIMEOUT']='15'
    for v in ('','ks','kf','kt','kd','ss','ff','tt','sk','fk','tk'):
        t=t0 if not v else C.change(t0,v)
        if t is None or C.comptext(t,L+'/t/sn.obj',kv) is not True: continue
        F,V=C.read(L+'/t/sn.obj'); R=C.rate(L+'/t/sn.obj',F); own=f in F and F[f][:2]==F0[f][:2]; wo=[n for n in R if not R[n] and R0.get(n,True)]; bad=[n for n in R if not R[n]]
        k=(own and not wo,-len(bad))
        if best is None or k>best[0]: best=(k,v,t,wo,bad)
        if own and not bad: break
    os.environ['TC_TIMEOUT']='45'
    if not best: print(a,'nothing compiles'); continue
    k,v,t,wo,bad=best; print(a,'OK' if k[0] else 'NO','setting %s'%(v or '-'),'worse',len(wo),'wrong',len(bad),' '.join('%08x:%s'%(C.AT[x],x[:40]) for x in bad)[:260])
    if k[0]: open(OU+'/%s.cpp'%a,'w',errors='surrogateescape').write(t)
