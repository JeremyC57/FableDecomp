"""sdef.py : defs(obj) = {name: selection} of the functions an object defines with external linkage (0 = no COMDAT); main: phase 1 over rows
  sdef.py head ROWSFILE X : compiles the HEAD text of each row (X/st, flags of the catalog) in small lots, writes X/defs.tsv (row, selection, name) for every strong function, keeps the object in X/on only if a strong name belongs to another row"""
import sys,os,struct,shutil; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
def defs(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; text={}; sel={}; r={}; i=0
    for s in range(ns):
        q=20+40*s
        if b[q:q+5]==b'.text': text[s+1]=struct.unpack_from('<I',b,q+36)[0]
    while i<nn:
        o=ps+18*i; v,s,ty,c,ax=struct.unpack_from('<IhHBB',b,o+8)
        if s in text:
            if c==3 and ax and v==0 and s not in sel: sel[s]=b[o+32] if text[s]&0x1000 else 0
            elif c==2:
                x=b[o:o+8]; n=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); r[n]=sel.get(s,0)
        i+=1+ax
    return r
def homes(a,f): return [] if a in T.get(ah(f),()) else [h for h in T.get(ah(f),()) if h!=a]
if __name__=='__main__' and A and A[0]=='head':
    R=open(A[1]).read().split(); X=A[2]; done=set(l.split('\t')[0] for l in open(X+'/done.txt')) if os.path.exists(X+'/done.txt') else set(); R=[a for a in R if a not in done]; B=X+'/batch%d'%os.getpid()
    for i in range(0,len(R),40):
        lot=R[i:i+40]; os.makedirs(B,exist_ok=True)
        for a in lot:
            s='rebuild/src/compiled/'+C()[a]['Source']; g=X+'/st/'+s; os.makedirs(os.path.dirname(g),exist_ok=True); open(g,'wb').write(subprocess.run(['git','-C',W,'cat-file','--filters','HEAD:'+s],capture_output=True).stdout)
        bad=[a for a,_ in comp(X+'/st',lot,B)]; w=open(X+'/defs.tsv','a'); d=open(X+'/done.txt','a')
        for a in lot:
            p=B+'/%s.obj'%a
            if not os.path.exists(p): d.write(a+'\tFAILED\n'); continue
            keep=False
            for f,s in defs(p).items():
                if s in(0,1):
                    w.write('%s\t%d\t%s\n'%(a,s,f)); keep|=bool(homes(a,f))
            (shutil.move(p,X+'/on/%s.obj'%a) if keep or '--keep' in A else os.remove(p)); d.write(a+'\tok\n')
        w.close(); d.close()
