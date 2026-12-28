import re,os,sys,glob
S=os.environ['S'];K=os.environ['KITS']
A=open(glob.glob(K+'/C_TALKLEAF_1/stage/rebuild/src/compiled/00/5f/*005fe840.cpp')[0]).read()
B=open(glob.glob(S+'/wt_coord/rebuild/src/compiled/00/60/*_00603000.cpp')[0]).read()
drop=set(sys.argv[2].split(',')) if len(sys.argv)>2 and sys.argv[2]!='-' else set()
add=sys.argv[3].split(',') if len(sys.argv)>3 else []
da=re.findall(r'^#define (FABLE_\w+)$',A,re.M); db=re.findall(r'^#define (FABLE_\w+)$',B,re.M)
D=[d for d in db+[x for x in da if x not in db]+add if d not in drop]
ia=re.findall(r'^#include .*$',A,re.M); ib=re.findall(r'^#include .*$',B,re.M); I=ib+[x for x in ia if x not in ib]
fa=A[A.index('\n#define for if')+1:]; fb=B[B.index('void CTCInventoryMap::CreateMiniMapMarkers'):]
two=B[B.index('extern const float g_mapEdgeZ'):B.index('void CTCInventoryMap::CreateMiniMapMarkers')]
open(sys.argv[1],'w').write('\n'.join('#define '+d for d in D)+'\n'+'\n'.join(I)+'\nusing namespace NUISystem;\n'+two+fa+'\n#undef for\n'+fb)
