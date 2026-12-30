"""stale.py ROWS|@FILE : comment lines of the stage texts that name something HEAD's code had and the new code no longer has"""
import sys
from rel import *
def main(rows):
    n=0
    for a in rows:
        h=text(W+src(a)).replace('\r',''); t=text('w/C_ONE_02/'+src(a)).replace('\r','')
        code=lambda x:re.sub(r'//[^\n]*|/\*.*?\*/','',x,flags=re.S)
        ids=lambda x:set(re.findall(r'[A-Za-z_]\w{4,}',x))
        gone=ids(code(h))-ids(code(t)); T=[x for x in t.split('\n')]
        # words of the plain language or of PDB symbols in comments are no names of the old text: only identifiers with an address, an underscore + digits, or CamelCase that is in no shared header
        for i,l in enumerate(T):
            m=re.search(r'//(.*)',l)
            if not m or l.startswith('// Leaf:'): continue
            b=[w for w in ids(m[1]) if w in gone and (re.search(r'[A-Z].*[a-z]|_',w))]
            if b: print(a,i+1,' '.join(sorted(b)),'|',l.strip()[:230]); n+=1
    print('STALE',n)
r=[]
for x in sys.argv[1:]: r+=open(x[1:]).read().split() if x[0]=='@' else [x]
main(r)
