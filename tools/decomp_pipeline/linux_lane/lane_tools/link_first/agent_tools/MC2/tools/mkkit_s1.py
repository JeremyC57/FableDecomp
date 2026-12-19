import os,hashlib,shutil,sys,subprocess
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_SCRIPT_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ROWS=[
 ('00f09830','NScript::CQ_AmbushTradersScript','WatchForContactDeath',278,'NScriptCQAmbushTradersScript_WatchForContactDeath','',
  '?WatchForContactDeath@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z','RELOCATION_MATCH',
  'stored as the spawned thread "WatchForContactDeath" (0x012F8144) by CAT_BanditContact::Init 0x00F09640 (0x00F097B7); Ego_r.pdb + FableWin.pdb'),
 ('00d2d410','NScript::CQ_EndGameFocalSitesScript','FadeCreatureUp',282,'NScriptCQEndGameFocalSitesScript_FadeCreatureUp','',
  '?FadeCreatureUp@CQ_EndGameFocalSitesScript@NScript@@QAEXVCScriptThing@@@Z','RELOCATION_MATCH',
  'bound as the spawned member by the landed CBattleMinion::Main 0x00D2D1A0; Ego_r.pdb + FableWin.pdb'),
 ('00cb2440','_global','WA_ImmGetCompositionString',323,'global_WAImmGetCompositionString','/Gr /GS',
  '?WA_ImmGetCompositionString@@YGJPAUHIMC__@@KPAXK@Z','RELOCATION_MATCH',
  'DXUT ImeUi.cpp; Ego_r.pdb ImeUi.obj S_LPROC32 + FableWin.pdb, donor order after WA_GetCandidateList 0x00CB2310; referenced from ImeUi_Initialize'),
 ('00d68ae0','NScript::CQ_GuildTrainingWoodsWillScript','DoMission',365,'NScriptCQGuildTrainingWoodsWillScript_DoMission','',
  '?DoMission@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ','RELOCATION_MATCH',
  'referenced from CWillWhisper::Main 0x00D68810; Ego_r.pdb + FableWin.pdb'),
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
# replaced files: the shared header (new opt-in) and the EndMission respell
for p,src in [('rebuild/include/engine/CQ_GuildTrainingWoodsWillScript.h',f'{WK}/hdr_GTWW.h'),
              ('rebuild/src/compiled/00/d6/CQGuildTrainingWoodsWillScript_EndMission_00d68cd0.cpp',f'{WK}/src3/00d68cd0.cpp')]:
    stage(p,open(src).read(),'replace',sha(head(p)))
EM='?EndMission@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ'
ss.append(['00d68cd0',EM,'RELOCATION_MATCH','EndMission'])
open(f'{K}/OWNERS.tsv','a').write(f'00d68cd0\t{EM}\n')
open(f'{K}/RENAMED.tsv','a').write(f'?EndMission@CQ_GuildTrainingWoodsWillScript@@QAEXXZ\t00d68cd0\n')
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w')
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
print('built',K)
open(f'{K}/RESIDUAL_OK.tsv','a').write('?EndMission@CQ_GuildTrainingWoodsWillScript@@QAEXXZ\tno binder left: the two hits are text only (0x00E32200 NOTES comment naming the catalog label; the EndMission test model class), neither declares or calls the old symbol\n')
open(f'{K}/NOHOME_BOOK.tsv','w').write('symbol\tshape\tsource\tnote\n'
 '??_G?$CSpawnedFunc@VCQ_GuildTrainingWoodsWillScript@NScript@@@@UAEPAXI@Z\taddr:00d67870\tMC2_SCRIPT_1\tslot 0 of the CSpawnedFunc<CQ_GuildTrainingWoodsWillScript> vftable 0x012D1E1C that DoMission 0x00D68AE0 stores (reached by the leaf); the landed row 0x00D67870 has this leaf but no self line; grades EQ\n'
 '?SuspendableProcess@?$CSpawnedFunc@VCQ_GuildTrainingWoodsWillScript@NScript@@@@UAEXXZ\taddr:00d67860\tMC2_SCRIPT_1\tslot 4 of the same vftable 0x012D1E1C (0x012D1E2C); the landed row 0x00D67860 has this body but no self line; grades EQ\n')
import re as _re
open(f'{K}/VT_ACCEPT.tsv','a').write('00d68ae0\tvtgate2 finds no RTTI for ??_7CSpawnedFunc<CQ_GuildTrainingWoodsWillScript> (retail vftable not found; the template class has no type descriptor); vtnortti (retail table 0x012D1E1C from the binding table, witness 0x00D677D0) is GATE2 OK, logs/vtnortti_00d68ae0.txt; the landed Main 0x00D67890 emits the same table\n')
for f in ('vt_00d68ae0.expected','vtnortti_00d68ae0.txt'):
    open(f'{K}/logs/{f}','w').write(_re.sub(r'/tmp/claude[^ \n]*/','',open(f'{WK}/{f}').read()))
open(f'{K}/EXPECTED_MOVES.tsv','a').write('00d68cd0\tagree_unverified\tagree_pdb\n00f09830\tagree_unverified\tsplit_fixable\n')
open(f'{K}/NAME_FIXES.tsv','w').write('address\tlanded_spelling\tproven_spelling\tbinder\tnote\n'
 '00f09830\t?WatchForContactDeath@CQ_AmbushTradersScript@NScript@@QAEXUCScriptThingRuntime@@@Z\t?WatchForContactDeath@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z\t00f09640\tCAT_BanditContact::Init 0x00F09640 binds its CScriptThingRuntime stand-in spelling (reloc_bindings); the same as its 0x00F09950 twin; a port of Init onto engine/CScriptThing.h clears both (not in this kit)\n')
