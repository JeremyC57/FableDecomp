"""emit.py OWN.tsv ROWS.. : landed rows (newest orphan-cache record of each) outside the kit that define a new self; one line per (home, emitter)"""
import os,sys,mmap
S=os.environ['S'];C=S+'/orphan_cache/'; new={}
for f in sorted(os.listdir(C),key=lambda f:os.stat(C+f).st_mtime):
    if f.endswith('.tsv'): new[f[:8]]=f
kits=[]
for k in sys.argv[1:]:
    own={q[0]:q[2] for q in (l.rstrip('\n').split('\t') for l in open(k)) if len(q)>2 and len(q[0])==8 and q[0]!='owner'}; kits.append((k.split('/')[-2],own))
want={('D\t'+s).encode():(k,a) for k,o in kits for a,s in o.items()}
for a,f in sorted(new.items()):
    for l in open(C+f,'rb').read().split(b'\n'):
        t=want.get(l.rstrip(b'\r'))
        if t and a not in dict(kits)[t[0]]: print(*t,a)
