# headtry.sh LANE COMMIT: compiles the lane's rows (LANE/src) against the include tree of COMMIT plus LANE/hdr; prints the rows that are not equal to Fable.exe any more. Writes d4/hi only, needs no lock
S=SCRATCH; L=$S/lanes/CD2; N=${1:?}; C=${2:?}; source $L/tools/own.sh; own $L/$N/hi; rm -rf "$L/$N/hi"; mkdir -p $L/$N/hi/obj; git -C /home/user/FableDecomp archive $C rebuild/include | tar xf - -C $L/$N/hi
[ -d $L/$N/hdr ] && cp -r $L/$N/hdr/. $L/$N/hi/rebuild/include/
cp $S/lanes/CB3/in/C_NHEAD_3/hdr/CPKDecompressedStream.h $L/$N/hi/rebuild/include/libpk/
source $L/ht.sh >/dev/null 2>&1; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE LANEN=${1}; cd $L; python3 - <<'P'
import os,sys,re,glob,subprocess
L=os.environ['L']+'/'; N=L+os.environ['LANEN']+'/'; H=N+'hi/'; os.environ['FABLE_HDR_OVERLAY']=H+'rebuild/include'; sys.path[:0]=[L+'tree/tools/decomp_pipeline',L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',L+'x5']
import verify_and_land as V, decl_check as DC
env=V.env(); F=dict(l.rstrip('\n').split('\t') for l in open(N+'flags.tsv')); R=open(N+'rows.txt').read().split(); eq=0; bad=[]
def text(p):
    s,y=DC.read(p); Y=y; nm=lambda j: Y[j]['name']
    return sorted((str(q['leader']) if q.get('leader') else q['name'],bytes(q['raw']),tuple((o,nm(j) if not re.match(r'\$|\.',nm(j)) else '',t) for o,j,t in q['rel'])) for q in s if str(q['name'])[:5] in('.text','.rdat','.data','.xdat'))
for r in R:
    o=H+'obj/%s.obj'%r; V.cl(['/nologo','/c',*F[r].split(),'/Fo'+o,N+'src/%s.cpp'%r],env)
    if os.path.exists(o) and text(o)==text(N+'obj/n/%s.obj'%r): eq+=1
    else: bad.append(r+('' if os.path.exists(o) else ' NO OBJECT'))
print(os.environ['LANEN'],'rows',len(R),'same code, data and names as the lane objects',eq,'other',bad)
P
