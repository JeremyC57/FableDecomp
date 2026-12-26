"""hdrdup.py FOLDER...: classes that a header of FOLDER/inc defines and that another shared header (HEAD or the kit's own) defines too; only those that HEAD's text of the same header does not define already"""
import os,re,sys,glob
L=os.environ['L']; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/include/'
R=re.compile(r'(?m)^\s*(?:struct|class)\s+(?:FABLE_\w+\s+|__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{]*)?\{')
rd=lambda p: open(p,encoding='latin-1').read()
D={}
for r,_,fs in os.walk(H):
    for f in fs:
        if f.endswith('.h'):
            p=r+'/'+f
            for c in set(R.findall(rd(p))): D.setdefault(c,set()).add(os.path.relpath(p,H))
for k in sys.argv[1:]:
    I=L+'/v12/%s/inc/'%k; N={}
    for r,_,fs in os.walk(I):
        for f in fs:
            if f.endswith('.h'): N[os.path.relpath(r+'/'+f,I)]=set(R.findall(rd(r+'/'+f)))
    for h,cs in sorted(N.items()):
        old=set(R.findall(rd(H+h))) if os.path.exists(H+h) else set()
        for c in sorted(cs-old):
            o={x for x in D.get(c,()) if x!=h and (x not in N or c in N[x])}|{x for x in N if x!=h and c in N[x]}
            if o: print(k,h,c,'also in',' '.join(sorted(o))[:200])
    print(k,'checked',len(N))
