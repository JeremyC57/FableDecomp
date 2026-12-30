import re
S='SCRATCH';P=('Ego_r','FableWin','Ego_d');B={}
for p in P: B[p]=set(re.findall(rb'\?[A-Za-z0-9_@?$]{6,}',open(S+'/pdb/debug tlc/'+p+'.pdb','rb').read()))
h=lambda b:re.sub(rb'\?A0x[0-9a-f]+',b'?A0x',b)
for p in P: B[p]|={h(x) for x in B[p] if b'?A0x' in x}
D=open('../tree/rebuild/oracles/descriptive_names.tsv').read()
X={l.split('\t')[0] for l in open('new.tsv')}
for l in open('names.tsv'):
    r,n=l.rstrip('\n').split('\t'); g=[p for p in P if h(n.encode()) in B[p]]
    H=re.search(r'^// Leaf: *(\S+)',open(f'head/{r}.cpp',encoding='latin-1').read(),re.M)
    if len(g)<2: print(r,g,'desc' if n in D else 'NO LINE','same' if H and H[1]==n else 'changed',n[:200])
