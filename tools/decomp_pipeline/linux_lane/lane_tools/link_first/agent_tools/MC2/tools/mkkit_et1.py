import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_ET_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ROWS=[
 ('00e20600','NScript::CQR_EscortTraderScript::CTraderToEscort','Main',14510,'NScriptCQREscortTraderScriptCTraderToEscort_Main','',
  '?Main@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ','RELOCATION_MATCH',
  'Ego_r.pdb 0x00E6B7B0 + FableWin.pdb 0x039079C0; entity vtable 0x012E151C slot 1; 14510 B to the next start 0x00E23EB0; Codex pass 33 owner-checks/escort-nav63'),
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
open(f"{K}/EXPECTED_MOVES.tsv","a").write("00e20600\t-\tagree_pdb\n")
open(f'{K}/NAME_FIXES.tsv','w').write('')
sys.path.insert(0,WK+'/et'); import owners as OW
own=[]; selfl=[]
for a in OW.LEAF:
    path,txt=OW.make(a)
    stage(path,txt+('\n' if not txt.endswith('\n') else ''),'replace',sha(head(path)))
    own.append(f'{a}\t{OW.LEAF[a]}\n')
    g='MATCH' if a in ('00e1e840','00e1edf0','00e1ee00','00e1e850') else 'RELOCATION_MATCH'
    selfl.append([a,OW.LEAF[a],g,OW.LEAF[a]])
# folded MC2_SCRIPTTHING_1 (rule 3 pilot home 1 of 20): header opt-in + home 0x004AB000 + 0x00D129C0
import difflib
hp='rebuild/include/engine/CScriptThing.h'; ht=open(f'{WK}/hdr_st/engine/CScriptThing.h').read(); ho=head(hp).decode()
assert not [l for l in difflib.ndiff(ho.splitlines(),ht.splitlines()) if l.startswith('- ')]; assert 'FABLE_RETAIL_CSCRIPTTHING_INLINE_ISOPENDOOR' in ht
stage(hp,ht,'replace',sha(head(hp)))
for a,pth,srcf,lf in [('004ab000','rebuild/src/compiled/00/4a/CScriptThing_IsOpenDoor_004ab000.cpp','st/home_fold.cpp','?IsOpenDoor@CScriptThing@@UBE_NXZ'),
                      ('00d129c0','rebuild/src/compiled/00/d1/NScriptCQBanditCampHoldingScriptScript_Main_00d129c0.cpp','st/d1/port.cpp','?Main@CQ_BanditCampHoldingScriptScript@NScript@@UAEXXZ')]:
    t=open(f'{WK}/{srcf}').read(); stage(pth,t+('\n' if not t.endswith('\n') else ''),'replace',sha(head(pth))); own.append(f'{a}\t{lf}\n')
selfl.append(['00d129c0','?Main@CQ_BanditCampHoldingScriptScript@NScript@@UAEXXZ','RELOCATION_MATCH','?Main@CQ_BanditCampHoldingScriptScript@NScript@@UAEXXZ'])
open(f'{K}/OWNERS.tsv','a').write(''.join(own))
ss.extend(selfl)
open(f'{K}/RENAMED.tsv','a').write('?Hook@T@@QAEXXZ\t00e1e850\n')
open(f'{K}/RESIDUAL_OK.tsv','a').write('?Hook@T@@QAEXXZ\tgeneric gapscan stand-in spelling: 0 reloc_bindings lines bind it to 0x00E1E850; the 284 grep hits are 57 other gapscan rows that define their own local `struct T { void Hook(); }` self (other addresses, e.g. 0x0084FBF0 / 0x007A5440) and comment-only `Was ... T::Hook` notes; none calls 0x00E1E850\n')
open(f'{K}/CATALOG_EDITS.tsv','a').write('00e1e850\tModule\t_gapscan\tNScript::CQR_EscortTraderScript::CTraderToEscort\n')
open(f'{K}/ORACLE_EDITS.tsv','w').write('address\tfield\told\tnew\n00e1e850\tname\tsub_00e1e850\tNScript::CQR_EscortTraderScript::CTraderToEscort::OnPredicateFail\n')
for f in ('OWNER_DEFINERS.txt',):
    if os.path.exists(f'{WK}/et/{f.lower()}'): shutil.copy(f'{WK}/et/{f.lower()}',f'{K}/{f}')
if os.path.exists(f'{WK}/et/expected_moves.tsv'): open(f'{K}/EXPECTED_MOVES.tsv','a').write(open(f'{WK}/et/expected_moves.tsv').read())
PKD=[l.rstrip('\n').split('\t') for l in open(f'{WK}/et/pk_debt.tsv')] if os.path.exists(f'{WK}/et/pk_debt.tsv') else []
open(f'{K}/PK_DEBT.tsv','w').write('address\tsymbol\temitter\n'+''.join(f'{r[0]}\t{r[1]}\t{r[2]}\n' for r in PKD))
if os.path.exists(f'{WK}/et/vt_accept.txt'): open(f'{K}/VT_ACCEPT.tsv','a').write(open(f'{WK}/et/vt_accept.txt').read())
import glob
open(f'{K}/NOHOME_BOOK.tsv','w').write('symbol\tshape\tsource\tnote\n'+open(f'{WK}/et/nohome_book.tsv').read())
for f in glob.glob(f'{WK}/et/vt_*.expected')+glob.glob(f'{WK}/et/vtnortti_*.txt'): shutil.copy(f,K+'/logs/')
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
shutil.copy(f'{WK}/et/README.md',f'{K}/README.md')
print('built',K)
