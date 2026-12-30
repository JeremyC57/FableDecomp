"""edit.py: lanes/CD2/in/C_NENGINE_1 from the accepted input (lane 3, left as it is) plus what the coordinator decided afterwards. Everything else stays letter for letter"""
import os,shutil,hashlib,glob,re
S='SCRATCH/'; L=S+'lanes/CD2/'; X=L+'ne1/'; A=S+'lanes/CB3/in/C_NENGINE_1/'; I=L+'in/C_NENGINE_1/'; T=X+'ov/t/'; K='00594f78'
rd=lambda p:open(p,encoding='utf-8',newline='').read()
def w(p,t): open(p,'w',encoding='utf-8',newline='').write(t)
for d in('src','tests'): shutil.rmtree(I+d,1); shutil.copytree(A+d,I+d)
shutil.rmtree(I+'hdr',1); os.makedirs(I+'hdr'); [shutil.copy(f,I+'hdr/') for f in glob.glob(X+'hdr_laid/*.h')]
for f in('DESCRIPTIVE','HAND','CATALOG_EDITS','LABELS','MANIFEST_RELABEL','MODEL','VT_GONE','MODEL_TESTS'): shutil.copy(A+f+'.tsv',I)
shutil.copy(A+'rows.txt',I)
def ed(p,*r):
    t=rd(p)
    for a,b in r: assert t.count(a)==1,(p,a,t.count(a)); t=t.replace(a,b)
    w(p,t)
# new pragmas guarded (rule of 29 Dec 19:07)
ed(I+'src/005f4c45.cpp',('#pragma optimize("y", off)','#ifdef _MSC_VER\n#pragma optimize("y", off)\n#endif'))
ed(I+'src/005fa10a.cpp',('#pragma optimize("y", off)\n#pragma optimize("s", on)','#ifdef _MSC_VER\n#pragma optimize("y", off)\n#pragma optimize("s", on)\n#endif'))
# the unused copy of CThing::HasTC had other bytes than at HEAD (8, HEAD 12) and than its home (58): gate step 5 stops at that. Two landed switches: 58 bytes, equal
ed(I+'src/0065b854.cpp',('#define FABLE_RETAIL_CTHING\n','#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE   // HasTC is expanded here, down to the call of bitset<274>::test 0x00410DE0\n'),
 ('#define FABLE_RETAIL_STLP_BITSET_TEST_DECL   // 0x00410DE0 as in Fable.exe\n','#define FABLE_RETAIL_STLP_BITSET_TEST_DECL   // 0x00410DE0 as in Fable.exe\n#define FABLE_RETAIL_STLP_THING_BITSET_TEST_SPEED_LATE_P50   // the copies of CThing::HasTC 0x004118C0 and of test 0x00410DE0 have their homes\' bytes\n'),
 ('#include "engine/CVillageTaskPickCrops.h"\n','#include "engine/CVillageTaskPickCrops.h"\n#include "stlport/fable_thing_bitset.h"   // the last include: its block needs test only declared in all the others\n'))
# 00594f78 joins
shutil.copy(X+'own/00594f78.cpp',I+'src/'); shutil.copy(X+'own/00594f78_test.cpp',I+'tests/00594f78.cpp')
rows=sorted(set(rd(I+'rows.txt').split())|{K}); w(I+'rows.txt','\n'.join(rows)+'\n'); w(I+'MODEL.tsv','row\n'+'\n'.join(rows)+'\n')
def ins(f,l):
    t=[x for x in rd(I+f).split('\n') if x]; h=t[0]; b=t[1:]+[l]; b.sort(key=lambda x:x.split('\t')[0]) if f=='HAND.tsv' else 0; w(I+f,'\n'.join([h]+b)+'\n')
ins('HAND.tsv','\t'.join([K,'?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z','??_GCVirtualKeyboard@@QAEPAXI@Z',K]))
ins('CATALOG_EDITS.tsv',K+'\tModule\t_global\tCVirtualKeyboard')
# the two descriptive lines that lacked was:
F={l.split('\t')[1]:l for l in rd(S+'lanes/ahead/fixin/C_NENGINE_1/DESCRIPTIVE.tsv').split('\n') if '\t' in l}
t=rd(I+'DESCRIPTIVE.tsv').split('\n')
for i,l in enumerate(t):
    a=(l.split('\t')+[''])[1]
    if a in('007094d0','0070a860'): assert F[a].startswith(l+'; was:'),a; t[i]=F[a]
w(I+'DESCRIPTIVE.tsv','\n'.join(t))
# moves of the tracker: the accepted list; out = the address has at HEAD4 the state it ends in, first column = its state at HEAD4 (measured by pre.sh)
OUT='0065fecb 00706e00 007094d0 00709970 0070a860'.split(); FROM={'0047b330':'generated_linkonly','0065e935':'agree_unverified','0065fe69':'agree_std'}
E=[l.split('\t') for l in rd(A+'EXPECTED_ADD.tsv').split('\n') if l]; assert all(any(q[0]==a for q in E) for a in OUT+list(FROM))
E=sorted([[q[0],FROM.get(q[0],q[1]),q[2]] for q in E if q[0] not in OUT]+[['00a49c60','split_pdb_multi','agree_pdb']])   # 00a49c60: its second name goes with TABLE_ADD.tsv
w(I+'EXPECTED_ADD.tsv',''.join('\t'.join(q)+'\n' for q in E))
w(I+'DROP.txt','007094d0\n0070a860\n')   # standing answer (b): the builder's own EXPECTED_MOVES lines of two addresses that keep a descriptive line; taken out after the build
# names whose real home is no landed row: booked at the address whose bytes the copies have
w(I+'NOHOME_BOOK.tsv','symbol\tshape\tsource\tnote\n'+rd(X+'own/NOHOME.lines'))
shutil.copy(X+'own/TABLE_ADD.tsv',I)   # a binding at the wrong address, taken away (as in C_ONE_02)
w(I+'NOHOME.add',rd(X+'own/NOHOME.lines'))   # chain_hdr.sh lays it into nohome_copies.tsv of its throwaway commit, for the builder's definer check
# files that are HEAD's text letter for letter go out (the edit step stops at them); the rows stay
n=lambda p:open(p,'rb').read().replace(b'\r\n',b'\n'); h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); out=[]; B=[]
for f in sorted(os.listdir(I+'hdr')):
    p=T+'rebuild/include/engine/'+f
    if os.path.exists(p): B.append('/rebuild/include/engine/%s\t%s'%(f,h(p)))
for r in rows:
    s=glob.glob(T+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r)); q=glob.glob(T+'rebuild/tests/%s/%s/*_%s_test.cpp'%(r[:2],r[2:4],r)); assert len(s)==1 and len(q)==1,(r,s,q); B.append(r+'\t'+h(s[0]))
    for d,z in(('src',s[0]),('tests',q[0])):
        f=I+d+'/%s.cpp'%r
        if os.path.exists(f) and n(f)==n(z): os.remove(f); out.append(d+' '+r)
w(I+'BASE.tsv','\n'.join(B)+'\n'); print(len(rows),'rows; out, equal to HEAD:',len(out),out,'src',len(os.listdir(I+'src')),'tests',len(os.listdir(I+'tests')))
