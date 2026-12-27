"""oldline.py KIT : table lines (old spelling, address) of RENAME.tsv / RENAMED.tsv that no row outside the kit binds at HEAD, and that TABLE_CHANGES.tsv does not delete.
Census: pairs of the build ($L/w_KIT/KIT/_work/head_pairs.json). Prints OLDLINE per line, with the unstaged kit rows whose text residual_ok took for outside rows."""
import sys,json,re,collections,os
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; T=S+'/wt_cb2_g'
sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import census_pairs as CP
X=S+'/codex_review/kits/'+K; rd=lambda p:[l.split('\t') for l in open(p,encoding='utf-8').read().splitlines()] if os.path.exists(p) else []
P=json.load(open(L+'/w_%s/%s/_work/head_pairs.json'%(K,K)))['pairs']; B=CP.binders(P)
ok={q[0].lower() for q in rd(X+'/OWNERS.tsv')[1:]}
tab={(q[0],q[1].lower()):q[2] for q in rd(T+'/rebuild/oracles/reloc_bindings.tsv')[1:] if len(q)>2}
ch={(q[1],q[2].lower()):q[0] for q in rd(X+'/TABLE_CHANGES.tsv')[1:] if len(q)>2 and q[0]!='add'}
staged='\n'.join(q[0] for q in rd(X+'/FILES.tsv')); old=set()
for q in rd(X+'/RENAME.tsv')[1:]:
    m=re.search(r'reference to 0x([0-9A-Fa-f]{8})',q[3]); 
    if q[0]!=q[1]: old.add((q[0],(m.group(1) if m else q[2]).lower()))
for q in rd(X+'/RENAMED.tsv')[1:]: old.add((q[0],q[1].lower()))
n=kept=0
for x,t in sorted(old):
    if (x,t) not in tab or ch.get((x,t))=='delete': continue
    b=B.get((x,t),set()); rem=sorted(b-ok); home=P.get(t+'#self')==x and t not in ok
    if rem or home: kept+=1; continue
    n+=1; print('OLDLINE',K,x,t,'witness',tab[(x,t)],'binders',' '.join(sorted(b)),'| not staged',' '.join(sorted(a for a in b if a not in staged)))
print('OLDLINE %s old pairs %d, kept because a row outside binds %d, dead lines without a delete %d'%(K,len(old),kept,n))
