import re,os,glob
I='t/rebuild/include/engine/'; H={os.path.basename(p)[:-2] for p in glob.glob(I+'*.h')}
for w,D in(('HEAD','head'),('kit','src')):
    n=0;rows=set();out=[]
    for r in open('rows.txt').read().split():
        t=re.sub(r'//[^\n]*','',open(f'{D}/{r}.cpp',encoding='latin-1').read())
        c=[m[1].split('::')[-1] for m in re.finditer(r'^[ \t]*(?:FABLE_\w+ )?(?:template *<[^>]*> *)?(?:class|struct) ([\w:]+)\s*(?::[^;{]*)?\{',t,re.M)]
        x=[k for k in c if k in H or any(h.endswith('_'+k) for h in H)]; y=[k for k in c if k not in x]
        n+=len(x); rows|={r} if x else set(); out.append((r,x,y))
    print(w,n,'in',len(rows))
for r,x,y in out: print(r,x,'| no header:',y) if x or y else None
