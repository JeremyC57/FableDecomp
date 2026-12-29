"""leaf.py STAGE ROWS..|@FILE : writes the full own name of the address (ADDR.tsv / dec.pkl) into the line `// Leaf:` of every row whose own name changes, also where HEAD has a short form or no line. Run it once before tables.py."""
from grade import *
from onename import leaf
st=sys.argv[1].rstrip('/'); r=[]
for x in sys.argv[2:]: r+=open(x[1:]).read().split() if x[0]=='@' else [x]
n=0
for a in r:
    p=st+'/'+src(a)
    if not os.path.exists(p): print(a,'no text'); continue
    w=D.get(a,{}).get('right') or P.get(a+'#self','')
    if not w: continue
    t=text(p); m=re.search(r'(?m)^// Leaf:[^\r\n]*',t); v=t[:m.start()]+'// Leaf: '+w+t[m.end():] if m else '// Leaf: '+w+'\n'+t
    if '?A0x' in w and m and nn(w) in nn(m[0]): continue
    if v!=t: open(p,'w',encoding='latin1',newline='').write(v); n+=1
print('LEAF lines written',n)
