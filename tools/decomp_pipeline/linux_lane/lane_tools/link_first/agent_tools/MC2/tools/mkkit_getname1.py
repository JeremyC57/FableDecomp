import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_GETNAME_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
def sha(b): return hashlib.sha1(b).hexdigest()
def head(p): return subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout
p='rebuild/src/compiled/00/4a/CScriptThing_GetName_004aa8b0.cpp'; t=open(f'{WK}/gn/home.cpp').read()
os.makedirs(os.path.dirname(f'{K}/stage/{p}')); open(f'{K}/stage/{p}','w',newline='\n').write(t)
open(f'{K}/FILES.tsv','w').write('staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n'+'\t'.join([p,sha(t.encode()),str(t.count('\n')),f'{PEND}/stage/{p}','replace',sha(head(p))])+'\n')
open(f'{K}/OWNERS.tsv','a').write('004aa8b0\t?GetName@CScriptThing@@UBEABVCCharString@@XZ\n')
open(f'{K}/NEW_ROWS.tsv','w').write('address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n')
open(f'{K}/SELF_SYMBOLS.tsv','w').write(''); open(f'{K}/NAME_FIXES.tsv','w').write(''); open(f'{K}/PK_DEBT.tsv','w').write('address\tsymbol\temitter\n')
open(f'{K}/ROWS.txt','w').write(''); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
shutil.copy(f'{WK}/gn/README.md',f'{K}/README.md')
print('built',K)
