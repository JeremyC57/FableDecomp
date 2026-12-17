# mk17.py : K.tsv, DECISIONS.tsv, PG.tsv, ORACLE_EDITS.tsv, CATALOG_EDITS.tsv, rows.txt from plan.tsv (run in r17)
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4b17'
orc={l.split('\t')[0]: l.split('\t')[1] for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
def sym(t): return '??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBV%s@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z' % t
K=open('K.tsv','w'); K.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
Dd=open('DECISIONS.tsv','w'); Dd.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
PG=open('PG.tsv','w'); rows=open('rows.txt','w')
OE=open('ORACLE_EDITS.tsv','w'); OE.write('address\tfield\told\tnew\n'); CE=open('CATALOG_EDITS.tsv','w'); CE.write('address\tfield\told\tnew\n')
for l in open('plan.tsv'):
    a,t,mod,pl,kind=l.rstrip('\n').split('\t'); s=sym(t); M='debug\\%s.obj' % mod
    K.write('\t'.join([a,'D5','respell','X_self','r17',s,a,''])+'\n'); rows.write(a+'\n')
    cls='CDefPointer<const %s>' % t
    OE.write('\t'.join([a,'name',orc[a],cls+'::SetDynamicCast<const CDefClassBase>'])+'\n'); CE.write('\t'.join([a,'Module','_global',cls])+'\n')
    if kind=='single': ev='FableWin.pdb %s module stream lists this name (one PDB); count-equal: the one SetDynamicCast copy of the TU' % M
    else:
        k,N=pl.split('/')
        ev='placement:module-order; FableWin.pdb %s lists the T set (one PDB); copy %s of %s, byte-identical copies' % (M,k,N)
        PG.write('\t'.join([a,s,'module-order','P4B_R17A: FableWin.pdb %s module lists %s CDefPointer SetDynamicCast<const CDefClassBase> names, retail holds %s byte-identical relocation-free 47-byte copies in the TU; copy %s of %s in address order takes the %s-th name in module listing order' % (M,N,N,k,N,k)])+'\n')
    Dd.write('\t'.join([a,s,'',ev,'B'])+'\n')
