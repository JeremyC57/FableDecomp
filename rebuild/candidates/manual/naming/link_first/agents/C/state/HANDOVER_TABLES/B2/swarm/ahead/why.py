# why.py KIT : each address of the tracker's UNEXPECTED / MISSING lines with its names before and after the kit, the descriptive line before and after, and the kit rows concerned
import sys,os,re,json,collections
A='@S@/lanes/ahead/'; H='/home/user/FableDecomp/rebuild/'; K=sys.argv[1]; D=A+'t/rebuild/candidates/manual/naming/link_first/agents/C/kits/'+K+'/'
pre=open(A+f'log/{K}.pre.txt').read().splitlines(); bad=[]
for l in pre:
    m=re.match(r"(UNEXPECTED|MISSING|NOT A FIRST SPELLING) (\w{8}) \('([^']*)', '([^']*)'\)",l)
    if m: bad.append(m.groups())
    if l.startswith('addresses that gain a spelling'): print(l[:600])
mv={q[1]:(q[2],q[4]) for q in (l.split('\t') for l in pre) if q[0]=='MOVE'}
B=collections.defaultdict(dict)
for l in open(H+'oracles/reloc_bindings.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t'); B[q[1]][q[0]]=q[2]
C=collections.defaultdict(dict); [C[t].update(v) for t,v in B.items()]
for l in open(D+'TABLE_CHANGES.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if q[0]=='delete': C[q[2]].pop(q[1],None)
    else: C[q[2]][q[1]]=q[3]
d0={l.split('\t')[0]:l.split('\t')[1:3] for l in open(H+'oracles/descriptive_names.tsv')}; d1={l.split('\t')[1]:l.split('\t')[:4] for l in open(D+'DESCRIPTIVE.tsv') if '\t' in l}
s0={l.split('\t')[0]:l.split('\t')[1] for l in open(H+'oracles/self_symbols.tsv',errors='replace') if '\t' in l}; sf=json.load(open(A+f'kit_{K}.selfs.json'))['self']; rows=set(open(D+'rows.txt').read().split())
exp={l.split('\t')[0]:l.rstrip().split('\t')[1:3] for l in open(D+'EXPECTED_MOVES.tsv')}
print('=====',K,'measured moves',len(mv),'unexpected/missing',len(bad))
for a in sorted({b[1] for b in bad}):
    print(a,'row' if a in rows else '','measured',' -> '.join(mv.get(a,('no move',))),'| expected',' -> '.join(exp.get(a,['-'])))
    f=lambda M:' ; '.join('%s [%s]'%(x[:170],w) for x,w in sorted(M.get(a,{}).items())) or '-'
    print('    table before:',f(B)); f(B)!=f(C) and print('    table after :',f(C)); print('    self',s0.get(a,'-')[:170],'=>',sf[a][1][:170] if a in sf else 'same'); a in d0 and print('    desc before',d0[a][0][:170],d0[a][1]); a in d1 and print('    desc kit   ',d1[a][0],d1[a][2][:170],d1[a][3])
