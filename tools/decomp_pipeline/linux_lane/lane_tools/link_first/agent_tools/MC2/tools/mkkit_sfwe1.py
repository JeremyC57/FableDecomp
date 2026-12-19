import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_SFWE_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
def sha(b): return hashlib.sha1(b).hexdigest()
def head(p): return subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout
files=[]
def stage(p,txt,kind,old=''):
    os.makedirs(os.path.dirname(f'{K}/stage/{p}'),exist_ok=True); open(f'{K}/stage/{p}','w',newline='\n').write(txt)
    files.append([p,sha(txt.encode()),str(txt.count('\n')),f'{PEND}/stage/{p}',kind,old])
CF='rebuild/src/compiled/00/4a/CScriptThing_SetFriendsWithEverythingFlag_004ab060.cpp'
assert head(CF)
stage(CF,open(f'{WK}/src3/004ab060.cpp').read(),'replace',sha(head(CF)))
open(f'{K}/OWNERS.tsv','a').write('004ab060\t?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z\n')
for a,f,leaf in [('00d55e90','rebuild/src/compiled/00/d5/NScriptCQGuildTrainingMeleeScript_Main_00d55e90.cpp','?Main@CQ_GuildTrainingMeleeScript@NScript@@UAEXXZ'),
    ('00d3e2e0','rebuild/src/compiled/00/d3/NScriptCQGuildTrainingScriptCApprenticeSpeedTest_Main_00d3e2e0.cpp','?Main@CApprenticeSpeedTest@CQ_GuildTrainingScript@NScript@@EAEXXZ'),
    ('00d4a270','rebuild/src/compiled/00/d4/NScriptCQGuildTrainingScriptCCombatApprentice_Main_00d4a270.cpp','?Main@CCombatApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ')]:
    assert head(f); stage(f,open(f'{WK}/sf/{a}.cpp').read(),'replace',sha(head(f)))
    open(f'{K}/OWNERS.tsv','a').write(f'{a}\t{leaf}\n')
open(f'{K}/HDR_AS_HEAD.txt','w').write('004ab060\n00d55e90\n')
open(f'{K}/PK_DEBT.tsv','w').write('address\tsymbol\temitter\n')
open(f'{K}/NAME_FIXES.tsv','w').write(open(f'{R}/NAME_FIXES.tsv').readline() if os.path.exists(f'{R}/NAME_FIXES.tsv') else '')
open(f'{K}/FILES.tsv','w').write('staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n'+''.join('\t'.join(r)+'\n' for r in files))
open(f'{K}/NEW_ROWS.tsv','w').write('address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n')
open(f'{K}/SELF_SYMBOLS.tsv','w').close()
open(f'{K}/ROWS.txt','w').write(''); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
print('built',K)
shutil.copy(f'{WK}/sf/owner_definers.txt',f'{K}/OWNER_DEFINERS.txt')
shutil.copy(f'{WK}/sf/README.md',f'{K}/README.md')
