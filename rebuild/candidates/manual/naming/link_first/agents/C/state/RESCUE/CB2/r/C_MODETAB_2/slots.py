import pickle,os,struct,re,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; N=S+'/lanes/CB2/r/C_MODETAB_2/'
src=open(S+'/lanes/CB2/tools/tabcmp.py').read(); exec(src[src.index('d=open('):src.index("T0=")])
import sys; home,own=pickle.load(open(S+'/lanes/CB2/tabcmp.pkl','rb'))
for l in open(S+'/lanes/CB2/r/C_MODETAB_1/new_names.tsv'):
    p=l.split(); own[int(p[0],16)]=p[1]
pdb=collections.defaultdict(set)
for f in ('egor','fablewin'):
    for l in open('ghidra_out/%s_pdb_names.tsv'%f,errors='replace') if os.path.exists('ghidra_out/%s_pdb_names.tsv'%f) else []:
        m=re.search(r'\t(\?(\w+)@(\w+)@NCreatureMode@@\S+)',l)
        if m: pdb[m[3]].add(m[1])
B={'CModeBase':0x12673CC}
T=[l.rstrip('\n').split('\t') for l in open(N+'tables.tsv')]
def tab(a,n=12): return [rd(a+4*i) for i in range(n)]
import glob
sb=[a for k,v in home.items() if k in('??_7CModeStandBase@@6B@','??_7CModeSitBase@NCreatureMode@@6B@') for a in v]; print('bases',[(k,['%08x'%x for x in v]) for k,v in home.items() if re.match(r'\?\?_7CMode\w*Base@',k)])
base=tab(0x12675bc)  # CModeBasic
seen=collections.Counter()
for q in T:
    n=int(q[7]); t=tab(int(q[5],16),n)
    for i,x in enumerate(t): seen[i,x]+=1
for q in sorted(T,key=lambda q:q[5]):
    n=int(q[7]); t=tab(int(q[5],16),n); c=re.match(r'\?\?_7(\w+)@',q[6])[1]
    print('##',q[5],c,n,'rows',q[9])
    print('   ',' '.join('%d:%08x%s'%(i,x,'' if seen[i,x]>3 else '='+re.sub(r'@NCreatureMode','@N',own.get(x,'-'))) for i,x in enumerate(t) if i))
