import re,collections,subprocess,sys,os,glob
S=sys.argv[1]
idt=re.compile(r'[A-Za-z_]\w*')
known=set()
for f in ['egor_pdb_names','fablewin_pdb_names','egod_pdb_names','egod_carved_names','struct_layouts_egor']+[os.path.basename(x)[:-4] for x in glob.glob('ghidra_out/*rtti*.tsv')]:
    p=f'ghidra_out/{f}.tsv'
    if os.path.exists(p): known|=set(idt.findall(open(p,errors='replace').read().replace('@',' ').replace('?',' ? ')))
base=set(known)
sdk=set()
for l in glob.glob(S+'/sdk/gamecoda/tree/CODA/lib/Win32/*.lib'):
    t=subprocess.run(['strings','-a',l],capture_output=True).stdout.decode('latin1'); sdk|=set(re.findall(r'[?@]([A-Za-z_]\w*)(?=@)',t))
# mangled PDB names glue type letters (VCFoo, UCFoo): add the stripped form
for k in list(known):
    if len(k)>2 and k[0] in 'VU' : known.add(k[1:])
    if len(k)>3 and k[1] in 'VU' : known.add(k[2:])
def cls(sym):
    """the class part tokens of a mangled name: qualifiers and type args"""
    if not sym.startswith('?'): return None,set()
    m=re.match(r'\?\?(?:_[A-Z]|[0-9A-Z])(?:\?\$)?(\w+)@',sym) or re.match(r'\?(?:\?\$)?\w+@(?:\?\$)?(\w+)@',sym)
    own=m.group(1) if m and not re.match(r'\?\??\$?\w+@@',sym) or (m and sym.startswith('??')) else None
    args=set(re.findall(r'(?:[VU]|W4)(?:\?\$)?([A-Za-z_]\w*)@',sym))
    return own,args
c=collections.defaultdict(list); inarg=collections.Counter()
for l in open(S+'/census/NAMES_r41.tsv').read().splitlines()[1:]:
    a,sym,_,st=l.split('\t')[:4]
    o,ar=cls(sym)
    if o and o not in known and o not in sdk: c[o].append((a,st,sym))
    for x in ar:
        if x not in known and x not in sdk and x!=o: inarg[x]+=1
json=[]
print('invented owner classes',len(c),'rows',sum(map(len,c.values())))
ad=re.compile(r'(?:^|_)(?:0x)?[0-9a-fA-F]{6,8}(?:_|$)')
A={k:v for k,v in c.items() if ad.search(k)}; B={k:v for k,v in c.items() if k not in A}
print('with address in name',len(A),'rows',sum(map(len,A.values())),'; plain',len(B),'rows',sum(map(len,B.values())))
for nm,D in (('addr',A),('plain',B)):
    st=collections.Counter(s for v in D.values() for _,s,_ in v); print(nm,st.most_common(8))
print([ (k,len(v)) for k,v in sorted(B.items(),key=lambda x:-len(x[1]))[:60]])
print([ (k,len(v)) for k,v in sorted(A.items(),key=lambda x:-len(x[1]))[:25]])
print('only as argument',len([x for x in inarg if x not in c]))
import pickle; pickle.dump((dict(c),inarg,sdk),open(S+'/invcls.pkl','wb'))
