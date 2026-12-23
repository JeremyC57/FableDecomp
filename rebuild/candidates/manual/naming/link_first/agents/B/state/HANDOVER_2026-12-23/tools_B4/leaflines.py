"""leaflines.py ROWS : give each k10/src row a full `// Leaf: <graded self>` line where it has none or a short one (fin1's out must be there)"""
import re,sys
B='LANEROOT/p9_b4/k10/'
for a in open(sys.argv[1]).read().split():
    g=re.search(r'# pk_all leaf (\S+)',open(B+'f/%s/out'%a).read())[1]; p=B+'src/%s.cpp'%a; s=open(p).read(); m=re.search(r'^// *Leaf:? *(\S*).*$',s,re.M)
    if m and re.match(r'\?|_',m[1]): 
        if m[1]!=g and '?A0x' not in g: print('OTHER',a,m[1][:100],g[:100])
        continue
    if m: s=s[:m.start()]+'// Leaf: '+g+s[m.end():]
    else:
        L=s.split('\n'); i=next(k for k,x in enumerate(L) if x.startswith('//')); L.insert(i+1,'// Leaf: '+g); s='\n'.join(L)
    open(p,'w').write(s); print('leaf',a,m and m[0][:60])
