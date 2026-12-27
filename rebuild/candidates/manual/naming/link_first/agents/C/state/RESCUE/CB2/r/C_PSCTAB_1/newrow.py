"""newrow.py KIT WORKDIR : the new row 0x00AF1550 into the built kit C_PSCTAB_1 (called by bk.sh after the extras; pattern: C_CAFILE_1). Stage files, FILES, NEW_ROWS, BOUNDS, ROWS, rows,
SELF_SYMBOLS, OPTION_S, LABELS, EXPECTED_MOVES; then its object, compiled like the other rows from the staged texts, and the catalog entry in the build tree for the behaviour tests (pre6 cleans the tree)."""
import os,hashlib,struct,subprocess,sys,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K,D=sys.argv[1:]; KD=S+'/codex_review/kits/'+K; I=f'{L}/r/{K}/newrow/'; W=os.environ['W']
a='00af1550'; par='00af1480'; n=94; sym='?BeginLoading@CParticleEmitterInfo@NParticleEngine@@QAEXXZ'; mod='NParticleEngine::CParticleEmitterInfo'; B='00/af/NParticleEngineCParticleEmitterInfo_BeginLoading_00af1550'
exe=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
def rd(va,k):
    for i in range(struct.unpack_from('<H',exe,pe+6)[0]):
        vs,v,rs,rp=struct.unpack_from('<IIII',exe,so+40*i+8)
        if v<=va-0x400000<v+rs: return exe[rp+va-0x400000-v:][:k]
def r(f): return open(KD+'/'+f).read() if os.path.exists(KD+'/'+f) else ''
def add(f,line,hdr=''):
    t=r(f) or (hdr+'\n' if hdr else '')
    if line not in t.split('\n'): open(KD+'/'+f,'w').write((t if not t or t.endswith('\n') else t+'\n')+line+'\n')
for p,k,s in (('rebuild/src/compiled/'+B+'.cpp','new row source','.cpp'),('rebuild/tests/'+B+'_test.cpp','new row test','_test.cpp')):
    b=open(I+os.path.basename(B)+s,'rb').read(); d=KD+'/stage/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
    add('FILES.tsv','\t'.join([p,hashlib.sha1(b).hexdigest(),str(b.count(b'\n')),'stage/'+p,k,'']))
add('NEW_ROWS.tsv','\t'.join([a,mod,'BeginLoading',str(n),rd(int(a,16),n).hex(),B+'.cpp',B+'_test.cpp',a+'_TEST PASS','','','add']),'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest')
add('BOUNDS.tsv','\t'.join([a,str(n),mod+'::BeginLoading',K+': inside the manifest gap after 0x00AF1480 (204 bytes); int3 padding before and after; the last instruction jumps to CEmitterData::BeginLoading 0x00AF1360']),'start\tlength\tname\tevidence')
for f in ('ROWS.txt','rows.txt'): add(f,a)
add('SELF_SYMBOLS.tsv','\t'.join([a,sym,'RELOCATION_MATCH',sym])); add('OPTION_S.tsv',a+'\t'+par,'thin\tparent')
add('LABELS.tsv','\t'.join([a,mod+'::BeginLoading','Ego_r.pdb, FableWin.pdb and Ego_d.pdb, particle_data_bank.obj; 94 bytes after GetEmitterTemplate 0x00AF1480, whose object writes it']),'address\tname\tevidence'); add('EXPECTED_MOVES.tsv',a+'\t-\tagree_pdb','address\tfrom\tto')
os.chdir(W); LT='tools/decomp_pipeline/linux_lane/lane_tools/'; shutil.copytree(KD+'/stage/rebuild','rebuild',dirs_exist_ok=True)
subprocess.run(['python3',LT+'coordinator/kit/apply_new_rows.py',KD+'/NEW_ROWS.tsv'],check=True)
o=f'{D}/{K}/_work/obj/{a}.new.obj'; q=subprocess.run(['python3','-I',LT+'c32x/fx/cc.py','rebuild/src/compiled/'+B+'.cpp',o],capture_output=True,text=True)
if not os.path.exists(o): sys.exit('new row does not compile '+(q.stdout+q.stderr)[-300:])
print('new row',a,'added, object',os.path.getsize(o),'bytes')
