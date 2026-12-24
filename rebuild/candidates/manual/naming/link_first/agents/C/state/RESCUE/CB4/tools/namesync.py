"""namesync.py KIT...: names.txt gets the full Leaf name of every row whose Leaf differs from HEAD's own name"""
import sys,re,glob,os,pickle
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
P=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]; N=lambda s:re.sub(r'\?A0x[0-9a-f]{0,8}@','?A0x@',s)
for K in sys.argv[1:]:
    p=L+f'in/{K}/names.txt'; d=dict(l.split('=',1) for l in open(p).read().split('\n') if '=' in l); d0=dict(d)
    for r in open(L+f'in/{K}/rows.txt').read().split():
        t=open(L+f'in/{K}/src/{r}.cpp',errors='replace').read(); m=re.search(r'^// Leaf: *(\S+)',t,re.M)
        if not m or not re.search(r'[@Z]$|^\?\S+[23]\S*A$|^_\$E',m[1]) or '@@' not in m[1]: 
            if r in d: continue
            if not m: continue
            print(K,r,'short leaf',m[1][:80]); continue
        n=m[1]; old=P.get(r+'#self') or ''
        if N(n)!=N(old): 
            if r in d and N(d[r])!=N(n): print(K,r,'CHANGED',d[r][:100],'->',n[:100])
            d[r]=n
        elif r in d: print(K,r,'leaf = HEAD but names says',d[r][:100])
    open(p,'w').write(''.join(f'{k}={v}\n' for k,v in d.items())); print(K,len(d0),'->',len(d),[k for k in d if k not in d0])
