import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_WL_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ROWS=[
 ('007a2640','CTCWillLightning','FrameUpdate',1636,'CTCWillLightning_FrameUpdate','',
  '?FrameUpdate@CTCWillLightning@@UAEXXZ','RELOCATION_MATCH',
  'slot 9 (CTCBase::FrameUpdate) of the CTCWillLightning vtable 0x0126C724 (ptr 0x0126C748); Ego_r.pdb 0x007A7F60 + FableWin.pdb 0x026B66D0; 1636 B incl. the 5-entry state jump table 0x007A2C90..0x007A2CA4'),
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
    bounds.append([a,str(n),f'{mod}::{name}',f'{KN}: {ev}; manifest gap; extent = ret + jump table to the int3 padding before the next start'])
    ss.append([a,leaf,g,leaf]); rl.append(a)
# replaced headers: guarded add-only opt-ins; each staged text must be HEAD's lines plus added lines only
import difflib
for h in ['CTCWillLightning','CWillButtonHelperTimer','CCreatureAction_BuildUpWillLightningSpell','CTCTargetingAI']:
    p=f'rebuild/include/engine/{h}.h'; t=open(f'{WK}/hdr_wl/{h}.h').read(); o=head(p).decode()
    d=[l for l in difflib.ndiff(o.splitlines(),t.splitlines()) if l[:1] in '-?']
    assert not [l for l in d if l.startswith('- ') and not l.startswith('- FABLE_STATIC_ASSERT(')], (p,d[:5])
    stage(p,t,'replace',sha(head(p)))
# respelt row 0x0079FD90 (nested class, const) and its test
CF='rebuild/src/compiled/00/79/CTCWillLightningCLightningBeam_IsTargetValid_0079fd90.cpp'; assert head(CF)
stage(CF,open(f'{WK}/src3/0079fd90.cpp').read(),'replace',sha(head(CF)))
CT='rebuild/tests/00/79/CTCWillLightningCLightningBeam_IsTargetValid_0079fd90_test.cpp'; assert head(CT)
stage(CT,open(f'{WK}/tests/0079fd90_test.cpp').read(),'replace',sha(head(CT)))
NEWLEAF='?IsTargetValid@CLightningBeam@CTCWillLightning@@QBE_NXZ'
ss.append(['0079fd90',NEWLEAF,'RELOCATION_MATCH',NEWLEAF])
open(f'{K}/OWNERS.tsv','a').write(f'0079fd90\t{NEWLEAF}\n')
open(f'{K}/RENAMED.tsv','a').write('?IsTargetValid@CLightningBeam@@QAE_NXZ\t0079fd90\n')
open(f'{K}/HEAD_LEAF.tsv','a').write('0079fd90\t?IsTargetValid@CLightningBeam@@QAE_NXZ\n')
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
open(f"{K}/EXPECTED_MOVES.tsv","a").write("0079fd90\tagree_unverified\tagree_pdb\n007a2640\t-\tagree_pdb\n")
open(f'{K}/NAME_FIXES.tsv','w').write('address\tcorrect_symbol\tevidence\twrong_spellings_seen\n'
 '008bcb80\t??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z\tEgo_r.pdb 0x008F51B0 + FableWin.pdb 0x02A1EB60 (creature by reference; same bytes, both push the pointer). Parameter-type respell of a self row: left to the link-first track; MC2_WL_1 0x007A2640 calls the landed spelling through the guarded header opt-in FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLLIGHTNINGSPELL_VM_CTOR (respell that declaration with the row)\t??0CCreatureAction_BuildUpWillLightningSpell@@QAE@PAVCThingCreatureBase@@@Z\n')
print('built',K)
open(f'{K}/RESIDUAL_OK.tsv','a').write('?IsTargetValid@CLightningBeam@@QAE_NXZ\tthe only hit, rebuild/src/compiled/00/79/CTCWillLightningCLightningBeam_Deactivate_0079fe90.cpp line 14, is a comment naming 0x0079FD90 as a former model sharer; that row neither defines nor calls the symbol (no reloc_bindings line left)\n')
