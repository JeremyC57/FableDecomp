"""nrmine.py LISTDIR [LO HI] : lines of the name_risk lists that name an address in my range"""
import re,sys
D=sys.argv[1]; lo,hi=(sys.argv[2:4]+['00c00000','00c1ffff'])[:2] if len(sys.argv)>3 else ('00c00000','00c1ffff')
for f in ('CALLS','SHARED','TABLES_BY_CLASS','COPIES'):
    L=open(D+'/%s.tsv'%f,errors='replace').read().splitlines(); h=L[0].split('\t'); out=[]
    for l in L[1:]:
        q=l.split('\t'); c=[h[i] for i,x in enumerate(q) if any(lo<=a<=hi for a in re.findall(r'\b0[01][0-9a-f]{6}\b',x.lower()))]
        if c: out.append((l,c))
    open(D+'/%s.mine'%f,'w').write(L[0]+'\n'+''.join(l+'\n' for l,_ in out)); from collections import Counter; print(f,len(out),Counter(x for _,c in out for x in c))
