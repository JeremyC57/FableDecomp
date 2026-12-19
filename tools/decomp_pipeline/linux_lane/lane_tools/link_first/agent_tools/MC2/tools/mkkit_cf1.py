import os,hashlib,shutil,sys,subprocess,glob
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_CF_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
P33=W+'/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
def norm(desc,txt):
    L=txt.split('\n'); assert L[0].startswith('// Leaf:') and L[1].startswith('// Flags:'),L[:2]
    ib=[];i=2
    if L[2].startswith('// Inline-budget:'):
        ib=[L[2]]; i=3
        while L[i].startswith('// ') and not L[i].startswith('// Fidelity'): ib.append(L[i]); i+=1
    return '\n'.join([desc,L[0]]+ib+[L[1]]+L[i:])
ROWS=[
 ('00cf4ec0','NScript::CQ_ArenaHoldingScriptScript::CFanMarker','Main',6164,'NScriptCQArenaHoldingScriptScriptCFanMarker_Main',
  '?Main@CFanMarker@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ','Ego_r.pdb + FableWin.pdb; entity vtable 0x012C657C slot 1; 6164 B incl. the chat switch tables; Codex pass 33 rows/00cf4ec0'),
 ('00cf0d20','NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2','Main',2755,'NScriptCQArenaHoldingScriptScriptCEntranceGuard2_Main',
  '?Main@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ','Ego_r.pdb + FableWin.pdb; entity vtable 0x012C6174 slot 1; 2755 B; Codex pass 33 rows/00cf0d20'),
]
OWN='00cf0c40 00cf0d00 00cf0ce0 00cf4df0 00cf4ea0 00cf4e90 00cdf120 00d99e40 00d9c560 00d9e190 00d9c680 00d9a160 00d9e1e0 00d9c600 00d9c660'.split()
import re
BC=open(f'{WK}/cf/bc_head.ps1').read()
def patof(a):
    i=BC.index(f"Address = '{a}'"); return re.search(r"PassPattern = '([^']*)'",BC[i:i+800]).group(1)
def sha(b): return hashlib.sha1(b).hexdigest()
def head(p): return subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout
files=[];nr=[];bounds=[];ss=[];rl=[]
def stage(p,txt,kind,old=''):
    os.makedirs(os.path.dirname(f'{K}/stage/{p}'),exist_ok=True); open(f'{K}/stage/{p}','w',newline='\n').write(txt)
    files.append([p,sha(txt.encode()),str(txt.count('\n')),f'{PEND}/stage/{p}',kind,old])
for a,mod,name,n,fb,leaf,ev in ROWS:
    D=f'{a[:2]}/{a[2:4]}'; base=f'{fb}_{a}'
    stage(f'rebuild/src/compiled/{D}/{base}.cpp',open(f'{WK}/src3/{a}.cpp').read(),'new row source')
    stage(f'rebuild/tests/{D}/{base}_test.cpp',open(f'{WK}/tests/{a}_test.cpp').read(),'new row test')
    nr.append([a,mod,name,str(n),rd(int(a,16),n).hex(),f'{D}/{base}.cpp',f'{D}/{base}_test.cpp',f'{a}_TEST PASS','','','add'])
    bounds.append([a,str(n),f'{mod}::{name}',f'{KN}: {ev}; manifest gap; extent = the ret before the int3 padding at the next start'])
    ss.append([a,leaf,'RELOCATION_MATCH',leaf]); rl.append(a)
own=[]
for a in OWN:
    D=f'{a[:2]}/{a[2:4]}'
    src=glob.glob(f'{W}/rebuild/src/compiled/{D}/*_{a}.cpp'); assert len(src)==1,a; src=src[0][len(W)+1:]
    tst=src.replace('rebuild/src/compiled/','rebuild/tests/').replace('.cpp','_test.cpp')
    d=f'{P33}/respell/{a}' if os.path.isdir(f'{P33}/respell/{a}') else f'{P33}/rows/{a}'
    old=head(src).decode()
    sys.path.insert(0,WK+'/cf'); import headblock
    descl,hblk=headblock.block(a,old)
    srcf=f'{WK}/cf/own/{a}.cpp' if a=='00d9a160' else f'{d}/{a}.cpp'
    new=norm('\n'.join(descl),open(srcf).read())
    NL=new.split('\n'); fi=[k for k,l in enumerate(NL) if l.startswith('// Flags:')][0]
    new='\n'.join(NL[:fi+1]+hblk+NL[fi+1:])
    stage(src,new,'replace',sha(head(src)))
    if head(tst) and a not in ('00cdf120','00d9a160'):
        tt=open(f'{d}/{a}_test.cpp').read(); pat=patof(a)
        if pat!=f'{a}_TEST PASS':
            assert tt.count(f'{a}_TEST PASS')==1,a; tt=tt.replace(f'{a}_TEST PASS',f'{a}_TEST PASS {pat}')
        stage(tst,tt,'replace',sha(head(tst)))
    leaf=[l for l in new.split('\n') if l.startswith('// Leaf:')][0].split()[2]
    own.append(f'{a}\t{leaf}\n')
open(f'{K}/OWNERS.tsv','a').write(''.join(own))
for f,src in (('HDR_AS_HEAD.txt','hdr_as_head.txt'),('OWNER_DEFINERS.txt','owner_definers.txt'),('HOME_FIX_NEXT.txt','home_fix_next.txt')):
    if os.path.exists(f'{WK}/cf/{src}'): shutil.copy(f'{WK}/cf/{src}',f'{K}/{f}')
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
open(f"{K}/EXPECTED_MOVES.tsv","a").write(''.join(f"{a}\t-\tagree_pdb\n" for a in rl))
open(f'{K}/NAME_FIXES.tsv','w').write(open(f'{R}/NAME_FIXES.tsv').readline() if os.path.exists(f'{R}/NAME_FIXES.tsv') else '')
PKD=[l.rstrip('\n').split('\t') for l in open(f'{WK}/cf/pk_debt.tsv')] if os.path.exists(f'{WK}/cf/pk_debt.tsv') else []
open(f'{K}/PK_DEBT.tsv','w').write('address\tsymbol\temitter\n'+''.join(f'{r[0]}\t{r[1]}\t{r[2]}\n' for r in PKD))
if os.path.exists(f'{WK}/cf/vt_accept.txt'): open(f'{K}/VT_ACCEPT.tsv','a').write(open(f'{WK}/cf/vt_accept.txt').read())
for f in glob.glob(f'{WK}/cf/vt_*.expected'): shutil.copy(f,K+'/logs/')
for f in glob.glob(f'{WK}/cf/vtnortti_*.txt'): shutil.copy(f,K+'/logs/')
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
shutil.copy(f'{WK}/cf/README.md',f'{K}/README.md')
print('built',K)
