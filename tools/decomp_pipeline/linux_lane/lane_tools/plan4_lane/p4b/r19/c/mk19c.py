# mk19c.py : P4B_R18C K / DECISIONS / ORACLE_EDITS / CATALOG_EDITS / rows (run in r19/c, worktree at HEAD)
import re, json, sys
S='/tmp/claude-0/s/998039617953/scratchpad'; W=S+'/wt_p4b19'
sys.path.insert(0, W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat=CP.catalog(W); orc={l.split('\t')[0]: l.split('\t')[1] for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
rec=json.load(open(S+'/p4b/r18/rec.json'))
K=open('K.tsv','w'); K.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
Dd=open('DECISIONS.tsv','w'); Dd.write('address\tnew_symbol\tbasis\tevidence\tlane\n'); rows=open('rows.txt','w')
OE=open('ORACLE_EDITS.tsv','w'); OE.write('address\tfield\told\tnew\n'); CE=open('CATALOG_EDITS.tsv','w'); CE.write('address\tfield\told\tnew\n')
def k(a, side, tgt, owners): K.write('\t'.join([a,'C6','respell',side,'r19',tgt,owners,''])+'\n')
def dm(s):
    m=re.match(r'^\?\?\$__uninitialized_copy@P([AB])(?:V\?\$CCountedPointer@V(\w+)@@@@|V(\w+)@@)PAV1@@std@@YI', s)
    T=('CCountedPointer<%s>'%m.group(2)) if m.group(2) else m.group(3); I=(T+' const*') if m.group(1)=='B' else (T+'*'); return T,I
import atexit
for f,kind in (('plan.tsv','hdr'),('plan_ccp.tsv','ccp')):
    for l in open(f):
        a,_,tgt,caller,selfsym=l.rstrip('\n').split('\t'); T,I=dm(tgt)
        k(a,'X_self',tgt,a+(',00b83c30' if a=='00b82df0' else '')); 
        OE.write('\t'.join([a,'name',orc[a],'std::__uninitialized_copy<%s,%s*>'%(I,T)])+'\n')
        if cat[a]['Module']!='std': CE.write('\t'.join([a,'Module',cat[a]['Module'],'std'])+'\n')
        Dd.write('\t'.join([a,tgt,'std','caller %s (%s) calls this STLport non-POD copy through the binder with this T; body = fable_containers.h __uninitialized_copy over %s (%s; byte-equal)'%(caller,rec[caller]['status'],T,'shared header engine/%s.h'%T if kind=='hdr' else 'engine/CCountedPointer.h'),'B'])+'\n')
# caller binders (self already right): the caller's declaration respelt to the std template
for a,caller,via in (('0045bcc1','0045bcf2','0045bc09'),('00462f1f','00462f50','00462e78')):
    tgt=rec[a]['self_leaf']; k(a,'binder',tgt,caller)
    Dd.write('\t'.join([a,tgt,'std','self already this spelling; landed %s binds it too; caller %s declaration respelt from its local stand-in to the STLport template (object-equal)'%(via,caller),'B'])+'\n')
# 0x00B83C30: pointee placeholder -> CEngineSimulationBase (self + its three helper binders)
new=[x for x in rec['00b83c30']['names'] if 'CEngineSimulationBase' in x][0]
k('00b83c30','X_self',new,'00b83c30'); rows.write('00b83c30\n')
Dd.write('\t'.join(['00b83c30',new,'std','its only caller 00b83e70 (%s; Ego_r.pdb CEnginePrimitiveSimulationInfo::Simulations CArray<CCountedPointer<CEngineSimulationBase> >) binds this body with that element; placeholder pointee CUnprovenPointee_00b83c30 replaced'%rec['00b83e70']['status'],'B'])+'\n')
for a,old in (('00b83580','??$__destroy_aux@PAV?$CCountedPointer@VCUnprovenPointee_00b83c30@@@@@std@@YIXPAV?$CCountedPointer@VCUnprovenPointee_00b83c30@@@@0ABU__false_type@0@@Z'),
              ('00b82860','??$__uninitialized_fill_n@PAV?$CCountedPointer@VCUnprovenPointee_00b83c30@@@@IV1@@std@@YIPAV?$CCountedPointer@VCUnprovenPointee_00b83c30@@@@PAV1@IABV1@ABU__false_type@0@@Z')):
    k(a,'binder',old.replace('CUnprovenPointee_00b83c30','CEngineSimulationBase'),'00b83c30')
