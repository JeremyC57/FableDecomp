"""ms.py [ROW..]: places of ctl.log that no test notices and that miss.tsv does not explain, with the instructions around them"""
import sys,re,os,subprocess
B='SCRATCH/lanes/CD2/x24/'; sys.path.insert(0,B)
sys.argv,A=['x'],sys.argv[1:]
import capstone,struct
exec(open(B+'ctlx.py').read().split('def run(')[0].split('md=Cs')[1].join(['from capstone import *\nimport struct,re\nmd=Cs','']))
NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); X={}
for l in open(B+'miss.tsv'):
    q=l.split('\t')
    for z in q[1].split(): X.setdefault((q[0],z),q[2].strip())
M={}
for l in open(B+'ctl.log'):
    m=re.match(r'(\w{8}) NOT CAUGHT at (\+\w+) (.*)',l)
    if m: M.setdefault(m[1],[]).append((m[2],m[3]))
n=0
for r in M:
    if A and r not in A: continue
    P=[p for p in M[r] if (r,p[0]) not in X]
    if not P: continue
    print('=====',r,NM[r][:90]); c,rel=find(open(B+f'obj/n/{r}.obj','rb').read(),NM[r]); I=list(md.disasm(bytes(c),0)); ix={i.address:k for k,i in enumerate(I)}
    for a,s in P:
        n+=1; k=max(j for j,i in enumerate(I) if i.address<=int(a[1:],16)); print('--',a,s); W=int(os.environ.get('W','4'))
        print('   ',' | '.join('%s%x %s %s'%('>>' if j==k else '',I[j].address,I[j].mnemonic,I[j].op_str) for j in range(max(0,k-W),min(len(I),k+W+1))))
print(n,'without a reason')
