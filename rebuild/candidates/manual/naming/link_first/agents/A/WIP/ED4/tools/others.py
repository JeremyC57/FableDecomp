"""others.py KEEPFOLDER ROWSFILE : per target of HAND.tsv the landed rows outside the kit that still bind another name there (anonymous-namespace hashes ignored), with the last claim"""
import sys,os,re,collections,subprocess
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s); K=os.environ['KEEP']+'/'+sys.argv[1]; rows=set(open(sys.argv[2]).read().split())
H=[l.rstrip('\n').split('\t') for l in open(K+'/HAND.tsv')][1:]; N=collections.OrderedDict()
for o,a,b,t in H: N.setdefault(t,b)
B=collections.defaultdict(lambda: collections.defaultdict(list))
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[1] in N and q[2] not in rows and A(q[0])!=A(N[q[1]]) and not q[0].startswith('??_C'): B[q[1]][q[0]].append(q[2])
for t in N:
    for s,v in B[t].items():
        c=[subprocess.run(['python3',os.environ['L']+'/tools/claims3.py',a],capture_output=True,text=True).stdout.strip().split('\n')[-1][:75] for a in v[:6]]
        print(t,N[t][:60],'| OTHER',s[:90],len(v),' ; '.join(a+' '+x.replace(a,'').strip()[:60] for a,x in zip(v,c)))
