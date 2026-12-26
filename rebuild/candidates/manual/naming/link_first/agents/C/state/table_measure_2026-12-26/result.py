"""result.py: which tables of ALL_FAULTY.tsv are right now, by compiled objects (sweep.py's output) and the table length in Fable.exe"""
import os,sys,struct,csv,re,glob,collections
S=os.environ['S']; T=S+'/tabsweep2'; os.chdir(S+'/wt_coord'); D='rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/'
src=open(D+'tablen.py').read(); a=src.index("d=open("); b=src.index("tab=collections"); pre=src[:a].split('\n')
import sys as _s; _s.path.insert(0,'tools/decomp_pipeline/crawl'); import rtti as RTTI_; FNST=RTTI_._starts()
exec(src[a:b].replace("print([(s[0],hex(s[2]+0x400000),hex(s[1])) for s in SEC])","pass"))
par=dict(l.split() for l in open(T+'/par.tsv')); at=collections.defaultdict(list); noa=collections.defaultdict(list); fail=set()
for f in glob.glob(T+'/out_*.tsv'):
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if p[4]=='NOADDR': noa[p[0]].append(p); continue
        at[(p[2],p[0])].append(p)
for f in glob.glob(T+'/fail_*.txt'):
    for l in open(f): fail.add(l.split('\t')[0])
C=collections.Counter(); out=[]; 
for r in csv.DictReader(open(D+'ALL_FAULTY.tsv'),delimiter='\t'):
    A=int(r['table'],16); k=length(A); W=re.findall(r'[0-9a-f]{8}',r['wrong_rows'].lower()); bad=[];nam=0;unk=[]
    for w in W:
        o=par[w]; E=at.get((r['table'],o),[])
        if o in fail: unk.append(w); continue
        if not E:
            if any(q[1]==r['name'] for q in noa[o]): bad.append(w)
            continue
        for p in E:
            kinds={x.split(':')[1] for x in p[5].split('|') if x}
            if int(p[3])!=k or kinds&{'OTHER','PURE','STUB'}: bad.append(w); break
            if 'NOHOME' in kinds: nam+=1
    st='unknown' if unk and not bad else 'fixed' if not bad else 'partly' if len(set(bad))<len(W) else 'wrong'
    C[st]+=1; C['fixed, but a slot name without a home']+= st=='fixed' and nam>0
    out.append((st,r['table'],r['name'],r['class'],str(k),str(len(W)),' '.join(sorted(set(bad))),str(nam)))
open(T+'/STATUS.tsv','w').write('status\ttable\tname\tclass\tslots\trows_listed\trows_still_wrong\tobjects_with_nameless_slots\n'+'\n'.join('\t'.join(x) for x in out)+'\n')
print(dict(C),'objects that failed',len(fail),'rows still wrong',len({w for x in out for w in x[6].split()}))
