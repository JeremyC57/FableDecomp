import csv,collections,os,re
S=os.environ['S']
def load(p):
    V=collections.defaultdict(collections.Counter); I={}; F=collections.defaultdict(set); N={}; W={}
    for i in range(3):
        for r in csv.DictReader(open(f'{S}/oc/dn/{p}.{i}.tsv'),delimiter='\t'):
            a,k=r['address'],r['debug_address']; V[a][k]+=int(r['weight']); I[a]=(r['ours'],r['kind']); N[k]=r['pdb'].split('|'); F[a,k]|=set(r['functions'].split()); W[a,k]=r['value']
    R={}
    back=collections.defaultdict(set)
    for a in V: back[V[a].most_common(1)[0][0]].add(a)
    for a in V:
        c=V[a].most_common(2); k,w=c[0]; s=c[1][1] if len(c)>1 else 0
        R[a]=(I[a],N[k],w,s,F[a,k],W[a,k],len(back[k])>1)
    return R
E=load('ego'); M=load('win')
nt=lambda n:{re.sub(r'\?A0x[0-9a-f]+','?A',x) for x in n}
bs=lambda n:{x[6:].split('::')[-1] if x.startswith('local:') else re.sub(r'^[?_]','',x).split('@')[0] for x in n}
rows={r['address']:r for r in csv.DictReader(open(S+'/prog_now/NAMES.tsv'),delimiter='\t')}
by=collections.defaultdict(set)
for a,r in rows.items(): by[r['symbol']].add(a)
junk=('__real@','??_C@','__imp','__xmm')
out=[];cnt=collections.Counter()
for a in sorted(set(E)|set(M)):
    i=(E.get(a) or M[a])[0]
    if i[1]!='want': continue
    e,m=E.get(a),M.get(a)
    if any(x and x[1][0].startswith(junk) for x in(e,m)): cnt['junk']+=1; continue
    both=e and m and bs(e[1])&bs(m[1])
    conflict=e and m and not both
    b=e or m
    w=(e[2] if e else 0)+(m[2] if m else 0); sec=max(e[3] if e else 0,m[3] if m else 0)
    nm=[x for x in b[1]]
    if m: nm+= [x for x in m[1] if x not in nm]
    pub=[x for x in nm if x.startswith('?') and '?A0x' not in x] or [x for x in nm if x.startswith('?')] or nm
    if i[0] in nm: cnt['already the PDB name']+=1; continue
    at=' '.join(sorted(set().union(*[by.get(x,set()) for x in nm])-{a}))
    if conflict: g='conflict'
    elif at or b[6] or sec*4>w: g='check'
    elif both and w>=20: g='A'
    elif w>=15: g='B'
    else: g='check'
    cnt[g]+=1
    out.append((g,a,i[0],pub[0],' '.join(x for x in nm if x!=pub[0])[:160],e[2] if e else 0,m[2] if m else 0,sec,b[5],' '.join(sorted((e or m)[4])[:3]),at if not conflict else 'FableWin says '+m[1][0]))
print(cnt)
with open(S+'/oc/dn/VARIABLES.tsv','w') as g:
    g.write('group\taddress\tours\tpdb_name\tother_pdb_records\tweight_Ego_r\tweight_FableWin\tsecond_candidate\tinitial_value\tread_in_functions\tremark\n')
    for o in sorted(out,key=lambda o:('AB check conflict'.find(o[0]),o[1])): g.write('\t'.join(map(str,o))+'\n')
