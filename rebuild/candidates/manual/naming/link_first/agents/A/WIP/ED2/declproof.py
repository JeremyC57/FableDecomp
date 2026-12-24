"""declproof.py TEXTDIR ROW... : ruling R4b for the rows of a cure kit, read fresh from two objects (HEAD's text, the cured text) and Fable.exe. Per declared instance:
 row, home, evidence (leaf: the own function calls it, retail's call at that offset goes to the home; via X: the own function calls X, X's copy = its landed home, and X's home calls the home at the same offset; else OPEN),
 bytes of the copy / of the home. Per row: what left the object (declared copies, helpers only they used: selection 2), whether every other function is equal, or which changed (opt-in / pragma rows). -> $L/cure/PROOF.tsv"""
import os,sys,re,struct
sys.path.insert(0,os.environ['KEEP']); av=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C, tdecl as TD
TX=av[0] if av else ''; L=os.environ['L']; O=L+'/cure/o_pf'; os.makedirs(O,exist_ok=True); X=open(os.environ['FABLE_EXE'],'rb').read(); SW={}
try:
    import mkinst as MI
    for h in [l.split()[0] for l in open(L+'/cure/switch.lst')] if os.path.exists(L+'/cure/switch.lst') else []: SW[MI.switch(h)[0]]=h.upper()
except Exception as e: print('no switches',e)
def tgt(a,off):
    p=a+off-0x400000; return (a+off+4+struct.unpack('<i',X[p:p+4])[0])&0xffffffff
HOLD={}      # (row, home) -> the landed function the own function calls that refers to it
def proof(a,t):
    kv=C.ent[a]; s=C.text(kv); f=C.own(a,s); r=[]
    if C.comptext(s,O+'/h.obj',kv) is not True or C.comptext(t,O+'/n.obj',kv) is not True: return ['%s\tDOES NOT COMPILE'%a]
    F0,V0=C.read(O+'/h.obj'); F1,V1=C.read(O+'/n.obj'); f=f if f in F0 else re.sub('A0x[0-9a-f]{8}@','A0x0@',f)
    ho={h.lower() for h in re.findall(r'(?m)^template <>.*;   // 0x([0-9A-F]{8})$',t)}|{SW[m].lower() for m in re.findall(r'(?m)^#define (FABLE_RETAIL_INSTANCE_DECL_\w+)',t) if m in SW}
    nm={n:h for n in F0 for h in ho if C.AT.get(n)==int(h,16)}; adr=lambda n:C.AT.get(n); ad=int(a,16)
    nu=[x for x in TD.undef(O+'/n.obj')-TD.undef(O+'/h.obj') if x not in nm]
    for n in nu:      # declared by an opt-in of a shared header: the same evidence
        if n in F0 and n not in F1 and n in C.AT: nm[n]='%08x'%C.AT[n]
    for h in ho-set(nm.values()): r.append('%s\t%s\tOPEN: no copy of it at HEAD'%(a,h))
    ref=lambda F,n:[(k,x[0]) for k,v in F.items() for x in v[1] if x[2]==n and k!=n]
    for n,h in sorted(nm.items(),key=lambda x:x[1]):
        H=int(h,16); ev=None
        for k,off in ref(F0,n):
            if k==f and tgt(ad,off)==H: ev='leaf: call at 0x%08X'%(ad+off-1); break
        if not ev:
            for k,off in ref(F0,n):
                K=adr(k)
                if not K or k==f: continue
                same=C.SB.check(O+'/h.obj',K,k)=='SAME'; at=tgt(K,off)==H
                rk=[o for x,o in ref(F0,k) if x==f and tgt(ad,o)==K]
                HOLD[a,h]=(k,K) if rk else None
                if at and same and rk: ev='via 0x%08X (its copy = its home, called at 0x%08X; calls the home at 0x%08X)'%(K,ad+rk[0]-1,K+off-1); break
                ev=ev or 'OPEN: referenced from %s (%s, home calls it: %s, called by the own function: %s)'%(('0x%08X'%K),'same' if same else 'differs',at,bool(rk))
        if not ev: ev='OPEN: no landed caller in the object: %s'%' '.join(sorted({k[:50] for k,_ in ref(F0,n)}))[:150]
        hm=C.home(h).get(n) if h in C.ent else None; r.append('\t'.join([a,h,ev,str(len(F0[n][0])),str(len(hm[0])) if hm else '?','gone' if n not in F1 else 'STILL THERE',n]))
    gone=[n for n in F0 if n not in F1]; G=set(gone); help_=[n for n in gone if n not in nm]; badh=[n for n in help_ if F0[n][2]!=2 or any(k not in G for k,_ in ref(F0,n))]
    chg=[n for n in F1 if n in F0 and F0[n][:2]!=F1[n][:2]]; new=[n for n in F1 if n not in F0]; wr=[n for n in chg+new if n in C.AT and C.SB.check(O+'/n.obj',C.AT[n],n)!='SAME']; un=[n for n in chg+new if n not in C.AT]
    nu=[x for x in nu if x not in nm]
    r.append('\t'.join([a,'ROW','own %s, tables %s'%('same' if F0[f][:2]==F1[f][:2] else 'CHANGED','same' if V0==V1 else 'CHANGED'),'gone %d'%len(gone),'helpers %d (used elsewhere %d: %s)'%(len(help_),len(badh),' '.join(x[:50] for x in badh)[:120]),'other functions changed %d, new %d, wrong now %d, without a landed home %d'%(len(chg),len(new),len(wr),len(un)),' '.join('%s'%x[:70] for x in un)[:300],'other new undefined %d %s'%(len(nu),' '.join(nu)[:200])]))
    return r
if __name__=='__main__':
    out=open(L+'/cure/PROOF.tsv','a')
    for a in av[1:]:
        for l in proof(a,open(TX+'/%s.cpp'%a,errors='surrogateescape').read()): out.write(l+'\n'); out.flush(); print(l[:330])
