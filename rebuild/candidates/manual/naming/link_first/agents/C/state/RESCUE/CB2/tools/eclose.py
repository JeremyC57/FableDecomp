"""eclose.py KIT : the `_$E` rows of naming/status/OPEN.tsv ("closes with its datum") whose variable gets one PDB name through the kit; the tracker closes them with it (standin -> agree_std), which
respell_batch prints only in FINDINGS.tsv (C_PGUIDEF_1, 2026-12-27: 01228b30, 0121a350 with 013b8790). Reads r/KIT/pairs.tsv, census/cache and OPEN.tsv at HEAD of the tree in cwd.
ECLOSE = a row to predict; MISSING when extra/KIT/EXPECTED_ADD.tsv has no line for it. Exit 1 then. A row in the kit itself is printed too: the builder may predict it."""
import sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; R=L+'/r/'+K; T=os.getcwd(); sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
P,miss=CP.pairs(T,S+'/census/cache'); by={}; rows={}
for (x,t),v in CP.binders(P).items():
    t=t.lower().replace('0x',''); by.setdefault(t,{})[x]=set(v)
    for r in v: rows.setdefault(r,set()).add(t)
O=subprocess.run(['git','show','HEAD:rebuild/candidates/manual/naming/status/OPEN.tsv'],capture_output=True,text=True).stdout.split('\n')
st={q[0]:q[1] for q in (l.split('\t') for l in O) if len(q)>1}; E=[l.split('\t')[0] for l in O if 'closes with its datum' in l]
chg={}
for l in open(R+'/pairs.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]!=q[2]: chg.setdefault(q[3].lower().replace('0x',''),[]).append((q[0],q[1],q[2]))
one={}
for t,c in chg.items():
    b={x:set(v) for x,v in by.get(t,{}).items()}
    for r,o,n in c: b.get(o,set()).discard(r); b.setdefault(n,set()).add(r)
    left=[x for x,v in b.items() if v]
    if len(left)==1 and t in st: one[t]=left[0]
# the variables of a row as the tracker reads them (naming_status.py, e_done): the sidecar datum_witnesses.tsv, else the lines of reloc_bindings.tsv whose witness is the row; a row that the kit edits is left out
# (its sidecar hash no longer fits), the builder's FINDINGS.tsv shows it
side={}; tab={}
for l in open('rebuild/oracles/datum_witnesses.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3: side.setdefault(q[0].lower().zfill(8),set()).add(q[1].lower().replace('0x','').zfill(8))
import re
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and re.search(r'@@[0-9]|^\?\?_[7R]',q[0]):
        for r in q[2].replace(',',' ').split(): tab.setdefault(r,set()).add(q[1].lower().replace('0x',''))
edited={f[:-4] for f in os.listdir(R+'/e') if f.endswith('.cpp')}
have={l.split('\t')[0] for l in open(L+'/extra/%s/EXPECTED_ADD.tsv'%K)} if os.path.exists(L+'/extra/%s/EXPECTED_ADD.tsv'%K) else set(); n=0
C={}
for r in E:
    ds=side.get(r) or tab.get(r,set()); d=ds&set(one)
    if d and r not in edited and all(x in one or x not in st for x in ds): C[r]=' '.join('%s %s'%(t,one[t][:80]) for t in sorted(d))
for l in open('rebuild/oracles/einit_thunks.tsv',errors='replace'):   # the chain rule: an initializer closes with its exit thunk
    q=[x.strip().lower().replace('0x','').zfill(8) for x in l.split('\t')[:2]]
    if len(q)>1 and q[1] in C and q[0] in E and q[0] not in C and q[0] not in edited: C[q[0]]='its thunk '+q[1]
for r in sorted(C): ok=r in have; n+=not ok; print('ECLOSE',K,r,'standin -> agree_std with',C[r],'' if ok else 'MISSING in EXPECTED_ADD.tsv')
print('ECLOSE',K,'open _$E rows',len(E),'variables that end with one name',len(one),'missing',n); sys.exit(n>0)
