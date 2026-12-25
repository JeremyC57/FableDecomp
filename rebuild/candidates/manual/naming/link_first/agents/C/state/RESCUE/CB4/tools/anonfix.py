"""anonfix.py KIT: writes the 8 hex digits back into the ?A0x@ names of HAND.tsv and KIT.tsv: own names from the Leaf line of the row (kit's source for the new name, HEAD's object name for the old one), callees from the target's"""
import sys,re,glob,pickle,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/'+sys.argv[1]+'/'
P=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
def h(a):
    p=I+'src/'+a+'.cpp'
    if os.path.exists(p):
        m=re.search(r'^// Leaf:.*?\?A0x([0-9a-f]{8})@',open(p,errors='replace').read(),re.M)
        if m: return m[1]
    m=re.search(r'\?A0x([0-9a-f]{8})@',P.get(a+'#self','')); return m[1] if m else None
n=0
for f in('HAND.tsv','KIT.tsv'):
    O=[]
    for l in open(I+f).read().split('\n'):
        if '?A0x@' in l:
            c=l.split('\t'); t=c[3] if f=='HAND.tsv' else c[0]
            if not re.fullmatch('[0-9a-f]{8}',t):       # target unknown to the generator: the home by its new name
                k=[r for r in open(I+'rows.txt').read().split() if any(x.split('\t')[0]==r==x.split('\t')[3] and x.split('\t')[2]==c[2] for x in open(I+'HAND.tsv').read().split('\n') if x.count('\t')==3)]
                t=k[0] if k else t
                if k and f=='HAND.tsv': c[3]=t; l='\t'.join(c)
            x=h(t); assert x,(f,l[:200]); l=l.replace('?A0x@','?A0x'+x+'@'); n+=1
        O.append(l)
    open(I+f,'w').write('\n'.join(O))
print('anonymous names given their digits',n)
