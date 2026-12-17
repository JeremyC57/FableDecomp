# mk19e.py : P4B_R19A (C6 `pair` kind) K / DECISIONS / ORACLE_EDITS / CATALOG_EDITS / rows.txt from plan.tsv (run in r19/e)
import json, sys
S='/tmp/claude-0/s/998039617953/scratchpad'; W=S+'/wt_p4b19'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W); orc={l.split('\t')[0]: l.split('\t')[1] for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
rec=json.load(open(S+'/p4b/r18/rec.json'))
K=open('K.tsv','w'); K.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
Dd=open('DECISIONS.tsv','w'); Dd.write('address\tnew_symbol\tbasis\tevidence\tlane\n'); rows=open('rows.txt','w')
OE=open('ORACLE_EDITS.tsv','w'); OE.write('address\tfield\told\tnew\n'); CE=open('CATALOG_EDITS.tsv','w'); CE.write('address\tfield\told\tnew\n')
for l in open('plan.tsv'):
    a,c,Kt,V,inc,extra,caller,tgt,selfsym=l.rstrip('\n').split('\t')
    T='std::pair<%s,%s>'%(Kt,V); I=(T+' const*') if c=='c' else (T+'*')
    K.write('\t'.join([a,'C6','respell','X_self','r19',tgt,a,''])+'\n'); rows.write(a+'\n')
    new='std::__uninitialized_copy<%s,%s*>'%(I,T)
    if orc.get(a)!=new: OE.write('\t'.join([a,'name',orc[a],new])+'\n')
    if cat[a]['Module']!='std': CE.write('\t'.join([a,'Module',cat[a]['Module'],'std'])+'\n')
    Dd.write('\t'.join([a,tgt,'std','caller %s (%s; its PDB spelling %s names vector<%s>) calls this STLport non-POD copy through the binder with this T; body = fable_containers.h __uninitialized_copy over %s (byte-equal)'%(caller,rec[caller]['status'],'is' if rec[caller]['pdb_spelling'] else 'absent, std spelling',T,T),'B'])+'\n')
