import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_IP_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ROWS=[
 ('00b122c0','NParticleEngine::CPSCEmitterGeneric','InterpolateTo',3114,'NParticleEngineCPSCEmitterGeneric_InterpolateTo','',
  '?InterpolateTo@CPSCEmitterGeneric@NParticleEngine@@UAEXABVCPSCBase@2@M@Z','RELOCATION_MATCH',
  'the CPSCBase::InterpolateTo slot of the CPSCEmitterGeneric vtable (ptr 0x012A0064); FableWin.pdb + Ego_r.pdb'),
]
def sha(b): return hashlib.sha1(b).hexdigest()
def head(p): return subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout
files=[];nr=[];bounds=[];ss=[];rl=[]
def stage(p,txt,kind,old=''):
    os.makedirs(os.path.dirname(f'{K}/stage/{p}'),exist_ok=True); open(f'{K}/stage/{p}','w',newline='\n').write(txt)
    files.append([p,sha(txt.encode()),str(txt.count('\n')),f'{PEND}/stage/{p}',kind,old])
for a,mod,name,n,fb,fl,leaf,g,ev in ROWS:
    D=f'{a[:2]}/{a[2:4]}'; base=f'{fb}_{a}'
    stage(f'rebuild/src/compiled/{D}/{base}.cpp',open(f'{WK}/src3/{a}.cpp').read(),'new row source')
    stage(f'rebuild/tests/{D}/{base}_test.cpp',open(f'{WK}/tests/{a}_test.cpp').read(),'new row test')
    nr.append([a,mod,name,str(n),rd(int(a,16),n).hex(),f'{D}/{base}.cpp',f'{D}/{base}_test.cpp',f'{a}_TEST PASS',fl,'','add'])
    bounds.append([a,str(n),f'{mod}::{name}',f'{KN}: {ev}; manifest gap of the previous row; extent = ret + int3 padding to the next start'])
    ss.append([a,leaf,g,leaf]); rl.append(a)
# replaced file: engine/NParticleEngine_ParticleInterpolation.h gets one guarded add-only opt-in block at the end (HEAD text)
p='rebuild/include/engine/NParticleEngine_ParticleInterpolation.h'
t=head(p).decode(); new=open(f'{WK}/hdr_ip_new.h').read()
blk=new[new.index('#ifdef FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATEASFLAGS'):]
blk=blk[:blk.rindex('#endif\n')]   # drop the include guard's #endif
assert t.endswith('#endif\n') and blk.count('#ifdef')==1
t=t[:-len('#endif\n')]+blk+'#endif\n'
assert t==new, 'header text differs from the compiled one'
stage(p,t,'replace',sha(head(p)))
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
open(f"{K}/EXPECTED_MOVES.tsv","a").write("00b122c0\t-\tagree_pdb\n")
open(f'{K}/PK_DEBT.tsv','w').write('address\tsymbol\temitter\n'
 '00b122c0\t??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z\t00b22310\n'
 '00b122c0\t??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z\t00b22310\n')
print('built',K)
