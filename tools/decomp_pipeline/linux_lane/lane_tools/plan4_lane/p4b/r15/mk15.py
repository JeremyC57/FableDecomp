# mk15.py : K.tsv, DECISIONS.tsv, PG.tsv (placement_guesses lines), ORACLE_EDITS.tsv, CATALOG_EDITS.tsv, rows.txt from plan.tsv
import sys
sys.path.insert(0,'/tmp/claude-0/s/998039617953/scratchpad/p4b/r15'); 
MODS = {'lib_3d_primitive_2': r'.\Debug\lib_3d_primitive_2.obj', 'lib_3d_mesh_file_engine_material': r'.\Debug\lib_3d_mesh_file_engine_material.obj',
        'lib_mesh_data_bank': r'.\Debug\lib_mesh_data_bank.obj', 'animation_set': r'debug\animation_set.obj',
        'lib_3d_animation_state': r'.\Debug\lib_3d_animation_state.obj', 'lib_texture_manager_2': r'.\Debug\lib_texture_manager_2.obj'}
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4b15'
orc={l.split('\t')[0]: l.split('\t')[1] for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
def mang(t): return '@'.join(reversed(t.split('::')))
def sym(mem, t):
    m = mang(t)
    if mem == 'Reset': return '?Reset@?$CIVCountedPointer@V%s@@@@QAEXPAV%s@@@Z' % (m, m)
    if mem == 'dtor': return '??1?$CIVCountedPointer@V%s@@@@QAE@XZ' % m
    return '?Release@?$CIVCountedPointer@V%s@@@@QAEXXZ' % m
K=open('K.tsv','w'); K.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
Dd=open('DECISIONS.tsv','w'); Dd.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
PG=open('PG.tsv','w'); rows=open('rows.txt','w')
OE=open('ORACLE_EDITS.tsv','w'); OE.write('address\tfield\told\tnew\n'); CE=open('CATALOG_EDITS.tsv','w'); CE.write('address\tfield\told\tnew\n')
for l in open('plan.tsv'):
    a,mem,t,mod,pl,kind,mac,hdr=l.rstrip('\n').split('\t'); s=sym(mem,t); M=MODS[mod]
    K.write('\t'.join([a,'D5','respell','X_self','r15',s,a,''])+'\n'); rows.write(a+'\n')
    cls='CIVCountedPointer<%s>' % t; fn={'Reset':'Reset','Release':'Release','dtor':'~CIVCountedPointer'}[mem]
    OE.write('\t'.join([a,'name',orc[a],cls+'::'+fn])+'\n'); CE.write('\t'.join([a,'Module','_global',cls])+'\n')
    if kind=='single': ev='FableWin.pdb %s module stream lists this name (one PDB); count-equal: the one %s copy of the TU' % (M, mem)
    elif kind=='anchors': ev='FableWin.pdb %s lists the T set (one PDB); copy 5 of 5 pinned between agree_pdb anchors 0x00A29C50 and 0x00A29D20 (one candidate in the gap)' % M
    else:
        k,N=pl.split('/'); b='group-then-module-order' if kind=='group' else 'module-order'
        ev='placement:%s; FableWin.pdb %s lists the T set (one PDB); copy %s of %s, byte-identical copies' % (b,M,k,N)
        if kind=='group':
            note='P4B_R14A: FableWin.pdb %s module lists %s ?Release@ / ??1 names of CIVCountedPointer<T>, retail holds %s byte-identical relocation-free 27-byte copies in the TU; Release group first, then the destructor group, T order from the module listing; copy %s of %s' % (M,N,N,k,N)
        else:
            note='P4B_R14A: FableWin.pdb %s module lists %s Reset(T*) names, retail holds %s byte-identical relocation-free 45-byte copies in the TU; copy %s of %s in address order takes the %s-th name in module listing order' % (M,N,N,k,N,k)
        PG.write('\t'.join([a,s,b,note])+'\n')
    Dd.write('\t'.join([a,s,'',ev,'B'])+'\n')
