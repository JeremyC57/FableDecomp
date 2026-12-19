import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_WA_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ROWS=[
 ('00d4efe0','NScript::CQ_GuildTrainingScript::CWillApprentice','Main',5652,'NScriptCQGuildTrainingScriptCWillApprentice_Main','',
  '?Main@CWillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ','RELOCATION_MATCH',
  'Ego_r.pdb 0x00D62C40 (register_scripts.obj) + FableWin.pdb 0x03734DD0; entity vtable 0x012CE348 slot 1; 5652 B incl. the grade jump table'),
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
    bounds.append([a,str(n),f'{mod}::{name}',f'{KN}: {ev}; manifest gap; extent = the ret before the int3 padding at the next start'])
    ss.append([a,leaf,g,leaf]); rl.append(a)
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
import difflib
for h,g in [('CQ_GuildTrainingScript','FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_WILLAPPRENTICE')]:
    p=f'rebuild/include/engine/{h}.h'; t=open(f'{WK}/wa/hdr/engine/{h}.h').read(); o=head(p).decode()
    d=[l for l in difflib.ndiff(o.splitlines(),t.splitlines()) if l[:1] in '-?']
    assert not [l for l in d if l.startswith('- ')], (p,d[:5]); assert g in t
    stage(p,t,'replace',sha(head(p)))
open(f"{K}/EXPECTED_MOVES.tsv","a").write("00d4efe0\t-\tagree_pdb\n")
open(f'{K}/NAME_FIXES.tsv','w').write(open(f'{R}/NAME_FIXES.tsv').readline() if os.path.exists(f'{R}/NAME_FIXES.tsv') else '')
PKD=[l.rstrip('\n').split('\t') for l in open(f'{WK}/wa/pk_debt.tsv')] if os.path.exists(f'{WK}/wa/pk_debt.tsv') else []
open(f'{K}/PK_DEBT.tsv','w').write('address\tsymbol\temitter\n'+''.join(f'00d4efe0\t{a}\t{b}\n' for a,b in PKD))
if os.path.exists(f'{WK}/wa/vt_accept.txt'): open(f'{K}/VT_ACCEPT.tsv','a').write(open(f'{WK}/wa/vt_accept.txt').read())
if os.path.exists(f'{WK}/wa/vt_00d4efe0.expected'): shutil.copy(f'{WK}/wa/vt_00d4efe0.expected',f'{K}/logs/vt_00d4efe0.expected')
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
shutil.copy(f'{WK}/wa/README.md',f'{K}/README.md')
print('built',K)
open(f'{K}/HOME_FIX_NEXT.txt','w').write('004ab060\n')
