"""mkkit.py KIT MODEL.tsv SRCDIR [TESTSTAGE] : stage w/<KIT> and the inputs (kit_<KIT>/); MODEL.tsv: row, edit"""
import os,sys,glob,subprocess,shutil
S=os.environ['S']; W=S+'/wt_ed2/'; X,MF,SD=sys.argv[1:4]; TS=sys.argv[4] if len(sys.argv)>4 else None; assert X in('C_USED_7','C_USED_8','C_USED_9','C_USED_10','C_USED_11','C_USED_12','C_USED_13','C_VORBIS_1','C_VORBIS_2','C_VORBIS_3','C_SLOT_1','C_SLOT_2','C_SLOT_3','C_SLOT_4','C_STATIC_1','C_STATIC_2','C_STATIC_3','C_UNIT_1','C_UNIT_2','C_UNIT_3','C_UNIT_4','C_UNIT_5','C_UNIT_6','C_UNIT_7','C_UNIT_8','C_UNIT_9'); st='w/%s/'%X; D=S+'/lanes/ED2/kit_%s/'%X
shutil.rmtree(D,ignore_errors=True); shutil.rmtree(st,ignore_errors=True); os.makedirs(D+'extra')
M=dict(l.rstrip('\n').split('\t') for l in open(MF)); R=sorted(M)
for a in R:
    q=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip(); assert q and '\n' not in q,a; os.makedirs(st+os.path.dirname(q),exist_ok=True); shutil.copy(SD+'/%s.cpp'%a,st+q)
    t=q.replace('src/compiled','tests').replace('.cpp','_test.cpp')
    if TS and os.path.exists(TS+'/'+t): assert os.path.exists(W+t),t; os.makedirs(st+os.path.dirname(t),exist_ok=True); shutil.copy(TS+'/'+t,st+t)
MO0=S+'/keep/ED6/F7/modelonly_%s.tsv'%X
if TS and os.path.exists(MO0):        # rows whose source stays: their changed tests
    for l in open(MO0):
        r=subprocess.run(['git','-C',W,'ls-files','rebuild/tests/*_%s_test.cpp'%l.split('\t')[0]],capture_output=True,text=True).stdout.strip()
        if r and os.path.exists(TS+'/'+r): os.makedirs(st+os.path.dirname(r),exist_ok=True); shutil.copy(TS+'/'+r,st+r)
XTRA=S+'/keep/ED6/F7/extra_%s'%X
HD=S+'/keep/ED6/F7/hdr_%s'%X   # changed shared headers, as rebuild/include/...
if os.path.isdir(HD): shutil.copytree(HD,st,dirs_exist_ok=True)
if os.path.isdir(XTRA): shutil.copytree(XTRA,D+'extra',dirs_exist_ok=True)
if os.path.exists(D+'extra/CATALOG_EDITS.tsv'): shutil.copy(D+'extra/CATALOG_EDITS.tsv',D)
PD=S+'/keep/ED6/F7/pkdebt_%s.tsv'%X
if os.path.exists(PD): shutil.copy(PD,D+'PK_DEBT.tsv')
HF=S+'/keep/ED6/F7/harmless_%s'%X   # --harmless: DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt, README.md
if os.path.isdir(HF): shutil.copytree(HF,D+'harmless')
SF=S+'/keep/ED6/F7/self_%s.tsv'%X   # self renames: the lines of KIT.tsv
open(st+'rows','w').write('\n'.join(R)+'\n')
open(D+X+'.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+(open(SF).read() if os.path.exists(SF) else '')); open(D+'HAND.tsv','w').close(); open(D+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s; no name of the row changes\n'%x for x in sorted(M.items()) if not(os.path.exists(SF) and x[0] in {l[:8] for l in open(SF)})))
MO=S+'/keep/ED6/F7/modelonly_%s.tsv'%X   # rows whose file stays, but whose unit changes and which read a changed header: row, reason
if os.path.exists(MO): open(D+'MODEL.tsv','a').write(open(MO).read())
assert not os.popen('git -C %s status --porcelain -- rebuild'%W).read().strip(); P=[]
for p in sorted(glob.glob(st+'rebuild/**/*.*',recursive=True)):
    if not os.path.isfile(p): continue
    q=p[len(st):]; r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',W+q,os.path.abspath(p)],capture_output=True).stdout; assert r,q
    P.append(r.replace(('a'+W+q).encode(),('a/'+q).encode()).replace(('b'+os.path.abspath(p)).encode(),('b/'+q).encode()))
open(D+'edits.patch','wb').write(b''.join(P)); print('files',len(P))
