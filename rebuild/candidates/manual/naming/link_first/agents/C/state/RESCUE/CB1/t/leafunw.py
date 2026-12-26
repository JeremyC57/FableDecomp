#!/usr/bin/env python3
# leafunw.py KIT... [write]: unwind rows of a kit without a self_symbols line whose own // Leaf: line keeps a name that HAND.tsv respells: the line gets the new name (respell_batch stop "pk leaf line")
import os,re,sys,subprocess,difflib,tempfile
L=os.environ['L']; W=os.environ['W']; A=sys.argv[1:]; wr='write' in A
g=lambda *a: subprocess.run(['git','-C',W]+list(a),capture_output=True).stdout.decode('latin-1')
SS={l.split('\t')[0] for l in g('show','origin/FullDecomp-C:rebuild/oracles/self_symbols.tsv').splitlines()}
FS={f[-12:-4]:f for f in g('ls-tree','-r','--name-only','origin/FullDecomp-C','rebuild/src/compiled/01').split()}
for k in [a for a in A if a!='write']:
    H=[l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%k)]; ren={q[1]:q[2] for q in H if len(q)>3 and q[1]!=q[2] and q[3]==q[0]}
    p=L+'/k/%s.patch'%k; t=open(p,encoding='latin-1',newline='').read(); P=re.split(r'(?m)^(?=diff --git )',t); n=0
    for r in sorted({l.split()[0] for l in open(L+'/k/%s/model.tsv'%k) if l.startswith('01')}):
        f=FS[r]; b=g('show','origin/FullDecomp-C:'+f); m=re.search(r'(?m)^// Leaf: (\S+)',b)
        if not m or m[1] not in ren: continue
        i=[j for j,x in enumerate(P) if x.startswith('diff --git a/'+f+' ')]
        with tempfile.TemporaryDirectory() as d:
            q=os.path.join(d,f); os.makedirs(os.path.dirname(q)); open(q,'w',encoding='latin-1',newline='').write(b)
            if i: subprocess.run(['git','apply','-'],cwd=d,input=P[i[0]].encode('latin-1'),check=True)
            s=open(q,encoding='latin-1',newline='').read()
        h=[r,m[1],ren[m[1]],'-']
        if r not in SS and h[:3] not in [q[:3] for q in H]:   # 26 Dec: a row with a self_symbols line gets the new Leaf text too, no HAND line
            print(k,r,'HAND line missing'+(', added' if wr else ''))
            if wr: open(L+'/k/%s/HAND.tsv'%k,'a').write('\t'.join(h)+'\n')
        if '// Leaf: '+m[1] not in s: print(k,r,'new already'); continue
        s=s.replace('// Leaf: '+m[1],'// Leaf: '+ren[m[1]],1); x='diff --git a/%s b/%s\n'%(f,f)+''.join(q if q.endswith('\n') else q+'\n\\ No newline at end of file\n' for q in difflib.unified_diff(b.splitlines(1),s.splitlines(1),'a/'+f,'b/'+f))
        print(k,r,m[1],'->',ren[m[1]]); n+=1
        if i: P[i[0]]=x
        else: P.append(x)
    if wr and n: open(p,'w',encoding='latin-1',newline='').write(''.join(P))
