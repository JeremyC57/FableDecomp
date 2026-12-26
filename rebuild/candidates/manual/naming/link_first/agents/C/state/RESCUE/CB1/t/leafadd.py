#!/usr/bin/env python3
# leafadd.py KIT ROW... [write]: give the unwind rows a // Leaf: line with the parent's new name (after the behaviour-test line, the landed form) and the HAND line old->new
import os,re,sys,subprocess,difflib,tempfile
L=os.environ['L']; W=os.environ['W']; A=[a for a in sys.argv[1:] if a!='write']; wr='write' in sys.argv; k=A[0]
g=lambda *a: subprocess.run(['git','-C',W]+list(a),capture_output=True).stdout.decode('latin-1')
FS={f[-12:-4]:f for f in g('ls-tree','-r','--name-only','origin/FullDecomp-C','rebuild/src/compiled').split()}
hp=L+'/k/%s/HAND.tsv'%k; H=[l.rstrip('\n').split('\t') for l in open(hp)]; p=L+'/k/%s.patch'%k; P=re.split(r'(?m)^(?=diff --git )',open(p,encoding='latin-1',newline='').read())
SS={l.split('\t')[0]:l.split('\t')[1] for l in g('show','origin/FullDecomp-C:rebuild/oracles/self_symbols.tsv').splitlines()}
for r in A[1:]:
    f=FS[r]; b=g('show','origin/FullDecomp-C:'+f); par=re.search(r'parent @ 0x([0-9A-F]{8})',b)[1].lower()
    old=[q for q in H if q[0]==par and len(q)>3 and q[3]==par]; assert len(old)==1,(r,old); o,n=old[0][1:3]
    i=[j for j,x in enumerate(P) if x.startswith('diff --git a/'+f+' ')]; s=b
    if i:
        with tempfile.TemporaryDirectory() as d:
            q=os.path.join(d,f); os.makedirs(os.path.dirname(q)); open(q,'w',encoding='latin-1',newline='').write(b); subprocess.run(['git','apply','-'],cwd=d,input=P[i[0]].encode('latin-1'),check=True); s=open(q,encoding='latin-1',newline='').read()
    assert '// Leaf:' not in s; m=re.search(r'(?m)^//        behaviour test PASS.*\n',s); assert m,r
    s=s[:m.end()]+'// Leaf: '+n+'\n'+s[m.end():]
    x='diff --git a/%s b/%s\n'%(f,f)+''.join(q if q.endswith('\n') else q+'\n\\ No newline at end of file\n' for q in difflib.unified_diff(b.splitlines(1),s.splitlines(1),'a/'+f,'b/'+f))
    if i: P[i[0]]=x
    else: P.append(x)
    if o!=n and [r,o,n] not in [q[:3] for q in H]:
        print('HAND',r,o,n)
        if wr: open(hp,'a').write('\t'.join([r,o,n,'-'])+'\n')
    print(r,par,o,'->',n)
if wr: open(p,'w',encoding='latin-1',newline='').write(''.join(P))
