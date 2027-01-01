"""copies7.py OBJDIR [ROW..] : for each object every function it writes besides its own row, with address (reloc_bindings / self_symbols), strong or pick-any, EQ / NEQ against Fable.exe (bytes with the address fields masked, and each address field whose name is bound). Only functions that the row's own function reaches, or strong ones. Prints only what is strong, or not equal; counts the rest."""
import sys,os,glob,struct,collections
from lib7 import *
D=sys.argv[1]; R=sys.argv[2:] or sorted(os.path.basename(p)[:-4] for p in glob.glob(D+'/*.obj')); B=collections.defaultdict(set)
for f,col in (('rebuild/oracles/reloc_bindings.tsv',(0,1)),('rebuild/oracles/self_symbols.tsv',(1,0))):
    for l in open(W+f,encoding='latin1'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.fullmatch('[0-9a-f]{8}',p[col[1]]): B[p[col[0]]].add(p[col[1]])
def eq(b,rel,va):
    x=bytearray(rd(va,len(b))); y=bytearray(b); why=''
    if len(x)<len(y): return 'short'
    for o,t,n in rel:
        r=struct.unpack_from('<I',x,o)[0]; add=struct.unpack_from('<I',y,o)[0]; tg=(va+o+4+r+(-add if t==20 and add else 0))&0xffffffff if t==20 else (r-add)&0xffffffff
        if n in B and not n.startswith('??_C') and '%08x'%tg not in B[n]: why='target %s is %08x'%(n[:60],tg)
        x[o:o+4]=y[o:o+4]=b'\0'*4
    return 'bytes' if x!=y else why
def strip(b):
    return b.rstrip(b'\xcc\x90')
if __name__=='__main__':
    for a in R:
        F=funcs(D+'/%s.obj'%a); ne=[]; st=[]; ok=un=0; own_='-'
        reach=[n for n in F if a in B.get(n,())]; i=0
        while i<len(reach):
            for o,t_,m in F[reach[i]][2]:
                if m in F and m not in reach: reach.append(m)
            i+=1
        for n,(sel,b,rel) in sorted(F.items()):
            A=B.get(n,set())
            if n not in reach and (sel==2): continue
            if a in A or (not A and False): own_='%s %s'%(n[:60],eq(b,rel,int(a,16)) or 'EQ'); continue
            if not A: un+=1; (st.append(('?',n,len(b))) if sel!=2 else ne.append(('????????',n,len(b),'no address'))) ; continue
            v=min((eq(b,rel,int(q,16)),q) for q in A); 
            if sel!=2: st.append((v[1],n,len(b),v[0] or 'EQ'))
            elif v[0]: ne.append((v[1],n,len(b),v[0]))
            else: ok+=1
        print('== %s own: %s; %d functions, pick-any equal %d, without address %d'%(a,own_,len(F),ok,un))
        for x in st: print('   STRONG',*[str(q)[:110] for q in x])
        for x in ne: print('   NEQ   ',*[str(q)[:110] for q in x])
