"""mkp.py KIT LST HDLIST: k/KIT.patch = R1's sections for the rows (source, test) and headers"""
import os,re,sys,glob
L=os.environ['L'];S=os.environ['S']; K,lst,hd=sys.argv[1:4]; R=set(open(lst).read().split()); HD={'rebuild/include/'+h for h in open(hd).read().split()}; out={}; got=set()
for p in sorted(glob.glob(S+'/r2/R1/patches/R1_*.patch')):
    t=open(p,encoding='latin-1',newline='').read()
    for x in re.split(r'(?m)^(?=diff --git )',t):
        if not x.startswith('diff'): continue
        f=re.search(r' b/(\S+)',x.split('\n')[0])[1]; m=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',f)
        if f in HD or (m and m[1] in R):
            if f in out and out[f]!=x: print('TWICE',f)
            out[f]=x; 
            if m and not m[2]: got.add(m[1])
open(L+'/k/%s.patch'%K,'w',encoding='latin-1',newline='').write(''.join(out[f] for f in sorted(out)))
print(len(out),'files; sources',len(got),'tests',len([f for f in out if '/tests/' in f]),'headers',len([f for f in out if f in HD]),'of',len(HD),'rows without an edit',len(R-got),' '.join(sorted(R-got))[:400])
