"""mkdesc.py KIT RKDIR: DESCRIPTIVE.tsv of a kit: add lines for new own names that stand in no PDB name set (notes from in/KIT/desc.py: D = {row: (basis, note)}), delete lines for rows that leave their descriptive name"""
import sys,os,re
N=lambda s: re.sub(r'\?A0x[0-9a-f]{0,8}@','?A0x@',s)   # anonymous namespace: the digits belong to the file
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; K,R=sys.argv[1:3]; G='/home/user/FableDecomp/ghidra_out/'
T=[set(x for l in open(G+f,errors='replace') for x in N(l.rstrip('\n')).split('\t')) for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv')]
ns={}; exec(open(f'{L}/in/{K}/desc.py').read(),ns); D=ns['D']; H={}
for l in open(S+'/wt_cb4_t/rebuild/oracles/descriptive_names.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); H.setdefault(q[0],[]).append(q)
out=[]; miss=[]
for l in open(R+'/ren.txt'):
    a,n=l.rstrip('\n').split('=',1); c=sum(N(n) in t for t in T); have=False
    for q in H.get(a,[]):
        if N(q[1])==N(n): have=True
        else: out.append(('delete',a,q[1],('%d PDB name set(s) name the function'%c) if c else 'replaced by the name below','was:'+q[1]))
    if c or have:
        if have and c: print('PDB name has a descriptive line already',a)
        continue
    if a not in D: miss.append((a,n[:160])); continue
    out.append(('add',a,n)+tuple(D[a]))
# one address with a delete and an add = one replace line (the gate's record check takes no pair)
dl={x[1]:x for x in out if x[0]=='delete'}; ad={x[1] for x in out if x[0]=='add'}
out=[('replace',)+x[1:4]+(x[4]+'; '+dl[x[1]][4],) if x[0]=='add' and x[1] in dl else x for x in out if not (x[0]=='delete' and x[1] in ad)]
open(f'{L}/in/{K}/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join('\t'.join(x)+'\n' for x in out)); print('lines',len(out),'without a note',len(miss)); [print(*m) for m in miss]
