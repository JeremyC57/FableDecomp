# newrow.py: adds the new row 0x00401620 to the built kit C_CAFILE_1 (run in the clean tree wt_cb4 with the throwaway commit on top): stage files, FILES, NEW_ROWS, BOUNDS, ROWS, rows, SELF_SYMBOLS,
# OPTION_S, LABELS, TABLE_CHANGES. EXPECTED_MOVES comes from newmove.sh.
import os,hashlib
L=os.environ['L']; KD=os.environ['KITS']+'/C_CAFILE_1'; a='00401620'; sym='??1CAFile@@UAE@XZ'; I=L+'/in/C_CAFILE_1/newrow/'
def rd(f): return open(KD+'/'+f).read() if os.path.exists(KD+'/'+f) else ''
def add(f,line,hdr=''):
    t=rd(f) or (hdr+'\n' if hdr else '')
    if line in t.split('\n'): return
    open(KD+'/'+f,'w').write((t if not t or t.endswith('\n') else t+'\n')+line+'\n')
def drop(f,pre):
    t=rd(f).split('\n'); open(KD+'/'+f,'w').write('\n'.join(l for l in t if not l.startswith(pre)))
S='rebuild/src/compiled/00/40/CAFile_CAFile_00401620.cpp'; T='rebuild/tests/00/40/CAFile_CAFile_00401620_test.cpp'
for p in(S,T): drop('FILES.tsv',p+'\t')
for p,k in((S,'new row source'),(T,'new row test')):
    b=open(I+os.path.basename(p)).read(); d=KD+'/stage/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w').write(b)
    add('FILES.tsv','\t'.join([p,hashlib.sha1(b.encode()).hexdigest(),str(b.count('\n')),'stage/'+p,k,'']))
add('NEW_ROWS.tsv','\t'.join([a,'CAFile','~CAFile','5','e9db8c5900','00/40/CAFile_CAFile_00401620.cpp','00/40/CAFile_CAFile_00401620_test.cpp',a+'_TEST PASS','/Gr /GS','','add']))
add('BOUNDS.tsv','\t'.join([a,'5','CAFile::~CAFile','C_CAFILE_1: jmp 0x0099A300 (~CBaseClassNonCopyable) between int3 padding, inside the manifest gap after 0x004014A0; the run 0x00401600..0x00401660 is main.obj\'s run of CAFile / CDiskFileWin32 inline functions in FableWin.pdb (procs 54..63)']))
add('ROWS.txt',a); add('rows.txt',a); add('SELF_SYMBOLS.tsv','\t'.join([a,sym,'RELOCATION_MATCH',sym])); add('OPTION_S.tsv',a+'\t00402510','thin\tparent')
add('LABELS.tsv','\t'.join([a,'CAFile::~CAFile','FableWin.pdb and Ego_d.pdb main.obj; 5 bytes jmp 0x0099A300, in the run of the class\'s inline functions 0x00401600..0x00401660']))
add('TABLE_CHANGES.tsv','\t'.join(['delete',sym,'0099a300','0049dd50','C_CAFILE_1: retail keeps ~CAFile as a function of its own at 0x00401620 (new row); at 0x0099A300 stands ~CBaseClassNonCopyable alone']),'action\tsymbol\ttarget\twitness\tnote')
add('TABLE_CHANGES.tsv','\t'.join(['add',sym,a,a,'C_CAFILE_1: the address of ~CAFile, by the new row']))
# the test of 0x004473A0 defines ~CAFile for the declared-only form; the row's object has it now
for T,src in(('rebuild/tests/00/44/CGamePlayerInterface_CGamePlayerInterface_004473a0_test.cpp','t4473.cpp'),('rebuild/tests/00/56/CTCHeroOnlineScoreboard_GetDecryptedDocument_00560bb0_test.cpp','t560bb0.cpp')):
    h=open(T,'rb').read(); b=open(I+src,'rb').read(); d=KD+'/stage/'+T; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
    drop('FILES.tsv',T+'\t'); add('FILES.tsv','\t'.join([T,hashlib.sha1(b).hexdigest(),str(b.count(b'\n')),'stage/'+T,'replace',hashlib.sha1(h).hexdigest()]))
add('NOHOME_BOOK.tsv','\t'.join(['??_GCDiskFileWin32@@UAEPAXI@Z','addr:004016b0','C_CAFILE_1','slot 0 of the class table 0x0122D06C (RTTI CDiskFileWin32); the landed row there still has a made-up name, so no table line gives this name its address']),'symbol\tshape\tsource\tnote')
add('RESIDUAL_OK.tsv','??1CAFile@@UAE@XZ\tthe name stays and only its address changes (0x0099A300 to the new row 0x00401620). The hits are behaviour tests that define ~CAFile for their own model; none names an address. No landed source outside the kit spells it, and no landed object outside the kit refers to the symbol (11 objects did, all of them rows of this kit)','symbol\treason')
add('EXPECTED_MOVES.tsv',a+'\t-\tagree_pdb')
print('new row added')
