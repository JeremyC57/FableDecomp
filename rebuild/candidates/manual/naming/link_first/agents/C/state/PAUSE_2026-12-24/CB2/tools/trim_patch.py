import re,sys,os
u=set(open(os.environ['L']+'/hdr_unused.txt').read().split())
for p in sys.argv[1:]:
    t=open(p,newline='',encoding='latin-1').read(); P=re.split(r'(?m)^(?=diff --git )',t); k=[];g=[]
    for q in P:
        f=q.split()[2][2:] if q.startswith('diff --git ') else ''
        (g if f in u else k).append(q if f not in u else f)
    if g:
        os.rename(p,p+'.untrimmed'); open(p,'w',newline='',encoding='latin-1').write(''.join(k))
    print(os.path.basename(p),'dropped',len(g),[os.path.basename(x) for x in g])
