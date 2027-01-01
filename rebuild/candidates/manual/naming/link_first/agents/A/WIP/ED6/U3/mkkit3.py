"""mkkit3.py : inputs of C_USED_3A (kit_C_USED_3A/: table, HAND, MODEL, edits.patch, extra/*) from the stage w/USED3A"""
import os,glob,subprocess,shutil
S=os.environ['S']; W=S+'/wt_ed2/'; st='w/USED3A/'; D=S+'/lanes/ED2/kit_C_USED_3A/'; E=D+'extra/'; shutil.rmtree(D,ignore_errors=True); os.makedirs(E)
N='; no name of the row changes'; M={}
def s(r,t):
    for a in r.split(): assert a not in M,a; M[a]=t+N
s('0048e072','the global is CMainGameComponent::PMainGameComponent 0x013B86A0, as in the shared header, in place of a made-up name')
s('004c1060 004c10e0','GetHelperPoint 0x004C0560 stands with its helper bodies from the shared headers, equal to its home')
s('004ff920','the search of things in an area 0x00518130 is the shared template, equal to its home; the wrong short body is gone')
s('0050a650','the three searches of components in an area 0x00518340, 0x005185F0, 0x00518900 and the two vector growths 0x00517BA0, 0x00517CB0 are equal to their homes; flag /Gr')
s('00537776 005379f5','the converters 0x0052E470 and 0x0052E4D0 read the class\'s own static members DefaultBackBufferWidth and DefaultBackBufferHeight')
W9='the unit of the weapon menus in 0x005C3E91'
s('005c3e91','holds the nine functions of the weapon menus, which call each other, in the order of Fable.exe')
s('005c47d5 005c4f42 005c574e 005c5f11',W9+' is included; the row takes its own function from it')
s('005c66b2 005c8176 005c8459 005c9a95',W9+' is included; the wrong short bodies of the called functions are gone')
s('005e4430','GetDef<CThingObjectDef> 0x0042B040 looks the definition up: the text of the shared header, written out in the row as a strong definition, equal to its home')
s('005f519f','the menus of the magic 0x005EEFF2 and of the expressions 0x005F4C8F come from the files of their landed rows, equal to their homes; flag /Gr')
s('006fb640','CSmallVector<CEvent>::resize 0x006FADE0 takes a new block when the room is too small, equal to its home')
s('00701750','GetOpinions 0x00700AE0, written out in the row as a strong definition, is the whole function with the stats of the hero, the village and the faction, equal to its home; flag /Gr')
s('00744fb0','the filter 0x006A8240 is called at its home; the copy with two made-up helpers is gone')
s('0074ee90','GetRewardItems 0x0074E860 comes from the file of its landed row: the whole function')
s('00752e00','GetTurningAngles 0x00751E80 and GetTurningAnglesAndCheckForTurningBody 0x007525C0 stand with their helpers in place, equal to their homes')
s('00761560','DrawPrimitiveLineOverLandscape 0x00761280 comes from the file of its landed row')
s('00761b50','the search loop 0x007649D0 stands with its test in place, equal to its home')
s('0076d4f0','CalculateEnemyTC 0x0076CFE0 is called at its home; the wrong copy of it is gone')
s('0082cee0','the copying of CMinimapData 0x0082CD00 is equal to its home')
s('00830260','GFFloatRandom 0x004978A0 comes from the file of its landed row: the random generator of Fable.exe')
s('00834530','erase 0x00835960 of the set is called at its home; the two wrong copies are gone')
s('00841fc0','the assigned text goes through the overload that Fable.exe calls')
s('0087cdf0 0087cec0 0087e5c0','~CCombatActionBase 0x0062E900 is called at its home; the copy without the members is gone')
s('008f2280','the range insertion 0x008F28A0 is the shared template, equal to its home')
s('0091e750','GetEvent<CEventChildHurtGoToMother> 0x00915760 has the text of engine/CTCEntityEvents.h, written out in the row, equal to its home; CEventBase comes from the shared header')
s('0095ab50','the search 0x007FD110 is the shared template, equal to its home; the vector functions are called at their homes')
s('00a3d3e0','the copying of C3DAnimationStateAlpha 0x00A3CF20 is equal to its home')
s('00a91640','erase 0x00A96A90 and the growth of vector<C3DVector> 0x0066E370 are equal to their homes')
s('00b812f0 00b814b0 00b81640','the global is NEngineInternal::GPCamera 0x01436EA0 in place of a made-up name')
s('00b94540','~CEngineSceneGrid 0x00B93E40 is called at its home; the copy without the cells is gone')
s('00bd3070','the global is NEngineInternal::GPPrimitiveRenderer 0x01436E80 in place of a made-up name')
EH=set('01216f40 01216f48 01217080 01217088'.split()); M={a:b for a,b in M.items() if a not in EH}   # EH funclet rows: graded inside the object of their parent, the builder does not take them in
rows=[a for a in open(st+'rows').read().split() if a not in EH]; assert set(M)==set(rows),set(M)^set(rows)
open(D+'C_USED_3A.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); open(D+'HAND.tsv','w').close()
open(D+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s\n'%(a,M[a]) for a in sorted(rows)))
fl='/O2 /Oy /W3 /Gr'; open(D+'CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('%s\tCompilerFlags\t-\t%s\n'%(a,fl) for a in('0050a650','005f519f','00701750'))); shutil.copyfile(D+'CATALOG_EDITS.tsv',E+'CATALOG_EDITS.tsv')
shutil.copyfile(st+'extra/PK_DEBT.tsv',D+'PK_DEBT.tsv')
t=dict((a,'the row takes its own function, which does not change, from the unit in 0x005C3E91; the test holds its own copy of it') for a in '005c4f42 005c574e 005c5f11'.split()); t.update((a,'text and own function unchanged; the file that the row includes changes; the test holds its own copy') for a in ['0087e5c0'])
open(E+'MODEL_TESTS.tsv','w').write('# address\ttest\twhy\n'+''.join('%s\tHEAD\t%s\n'%x for x in sorted(t.items())))
assert not os.popen('git -C %s status --porcelain -- rebuild'%W).read().strip(),'worktree not clean'; P=[]
for d in ('src','tests'):
    for p in sorted(glob.glob(st+'rebuild/%s/**/*.*'%d,recursive=True)):
        q=p[len(st):]; assert os.path.exists(W+q),q
        if open(W+q,'rb').read()!=open(p,'rb').read(): r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',W+q,os.path.abspath(p)],capture_output=True).stdout; P.append(r.replace(('a'+W+q).encode(),('a/'+q).encode()).replace(('b'+os.path.abspath(p)).encode(),('b/'+q).encode()))
open(D+'edits.patch','wb').write(b''.join(P)); print('files',len(P),'rows',len(rows))
