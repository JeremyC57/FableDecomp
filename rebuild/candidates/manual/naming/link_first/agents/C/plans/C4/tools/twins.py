"""twins.py: homes of the list that are a container pair (rule of A, 2026-12-23): two functions with equal bytes (call targets compared as addresses) in one unit: LOWER = base class
(~_List_base, ~_Rb_tree, _Rb_tree::clear / erase), HIGHER = container (~list, ~map/~set, map::clear / erase). Lists each home whose N is one of these names, its byte twins among
all landed rows, and what the rule says. Same unit = no other-unit evidence: distance and the rows between are printed, a person decides."""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
PT=re.compile(r'^\?\?1(\?\$)?(_List_base|list|_Rb_tree|map|set|multimap|multiset)@|^\?(clear|erase)@\?\$(_List_base|list|_Rb_tree|map|set|multimap|multiset)@')
kind=lambda s:(lambda m:None if not m else ('base' if (m[2] or m[4]) in('_List_base','_Rb_tree') else 'cont'))(PT.match(s))
def norm(X,a,n):
    o=a-0x400000; b=bytearray(X.b[o:o+n]); L=[]
    for i in range(n-4):
        if b[i] in(0xe8,0xe9):
            t=(a+i+5+struct.unpack_from('<i',X.b,o+i+1)[0])&0xffffffff
            if 0x401000<=t<0x1230000: L.append((i,t if not a<=t<a+n else t-a)); b[i+1:i+5]=b'\0'*4
    return bytes(b),tuple(L)
def length(X,a):
    i=a-0x400000; j=X.b.find(b'\xcc\xcc',i); k=(a|15)+1; 
    return max(1,min(j-i,0x400))
if __name__=='__main__':
    X=Exe(); D={}
    for r in tsv(T+'/tmp/decide.tsv'): D.setdefault(r['home'],r)
    self_={r['address']:r['symbol'] for r in tsv(W+'/rebuild/oracles/self_symbols.tsv')}
    nm=lambda h: D[h]['N'] if h in D else self_.get(h,'')
    H=[h for h in set(D)|set(self_) if any(kind(z) for z in ([D[h]['N'],D[h]['P'],D[h]['X']] if h in D else [self_[h]]))]
    G=C.defaultdict(list)
    for h in H: G[norm(X,int(h,16),length(X,int(h,16)))].append(h)
    n=0
    for k,L in sorted(G.items(),key=lambda z:min(z[1])):
        if len(L)<2 or not any(h in D for h in L): continue
        L.sort(); n+=1; print('--',len(k[0]),'bytes'); 
        for h in L: print('  ',h,'LIST' if h in D else 'land',kind(nm(h)),'N='+nm(h)[:110],('P='+D[h]['P'][:70]) if h in D and D[h]['P']!=D[h]['N'] else '')
    print('pairs',n,'homes with such names in the list',sum(h in D for h in H))
    print('== twins of the list\'s homes anywhere in retail within 0x8000 (landed or not)')
    LO=re.compile(r'list|_Rb_tree|\bmap|\bset@|multimap|\?\$map|\?\$set')
    for h in sorted(D):
        r=D[h]
        if not any(LO.search(z.split('@@')[0]) and re.match(r'\?\?1|\?(clear|erase)@|\?[^@]*(dtor|Destruct|clear|erase)',z) for z in(r['N'],r['P'],r['X'])): continue
        a=int(h,16); n=length(X,a); k=norm(X,a,n); tw=[]
        for b in range((a&~15)-0x8000,(a&~15)+0x8000,16):
            if b!=a and X.b[b-0x400000]==X.b[a-0x400000] and norm(X,b,n)==k and X.b[b-0x400001] in(0xcc,0x90,0xc3,0): tw.append('%08x %s'%(b,(nm('%08x'%b) or 'unlanded')[:60]))
        print(h,n,kind(r['N']),r['dir'],'N='+r['N'][:90],'| P='+r['P'][:50] if r['P']!=r['N'] else '','| twins:',tw or 'none')
