# finc.py : per row of e/: its own function (by name) against HEAD's object: size/bytes/relocs, and every copy with a landed home against that home
import sys,os,re,subprocess
R=sys.argv[1:]; sys.argv=['x','']; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
E=tri.A+'e/'; M=tri.A+'v/hm/'; H={v:k for k,v in tri.SELF.items()}; bad=0; os.makedirs(M,exist_ok=True)
for a in R or open(tri.A+'in_all.txt').read().split():
    out=[]; n=0
    for m in re.finditer(r'(?m)^(\S+.*?) (\d+) \[',tri.leafs(E+a+'.obj')):
        h=H.get(m[1])
        if not h: continue
        k=M+h+'.obj'
        if not os.path.exists(k): open(M+h+'.cpp','w',encoding='latin-1').write(tri.src(h)); tri.cc(M+h+'.cpp',k,h)
        c=tri.cmp(m[1],k,E+a+'.obj'); n+=1
        if c!='IDENTICAL': out.append((h,c,m[1][:80]))
    print(a,n,'homes',out,flush=True)
