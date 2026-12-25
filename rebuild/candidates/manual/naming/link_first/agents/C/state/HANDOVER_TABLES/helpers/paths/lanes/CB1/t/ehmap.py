"""ehmap.py HAND.tsv OLDDIR NEWDIR PARENT:FUNCLET[,FUNCLET..] ... : leafeq --eh for unwind rows on trial objects, before a build. OLDDIR/PARENT.obj (or .head.obj) and NEWDIR/PARENT.obj (or .new.obj); prints the renames that HAND lacks"""
import os,sys,re,subprocess,tempfile
H,O,N=sys.argv[1:4]; K=os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/leafeq.py'
R=[l.rstrip('\n').split('\t') for l in open(H)][1:]; bad=0
def f(d,a,s): 
    for x in ('%s/%s.obj'%(d,a),'%s/%s.%s.obj'%(d,a,s)):
        if os.path.exists(x): return x
for z in sys.argv[4:]:
    p,fs=z.split(':'); s=[q for q in R if q[0]==p and q[3]==p]
    if not s: print(p,'no self line'); bad+=1; continue
    o,n=s[0][1:3]; m=tempfile.NamedTemporaryFile('w',suffix='.tsv',delete=False); m.write('old\tnew\n'+''.join(q[1]+'\t'+q[2]+'\n' for q in R if q[0]==p and q[1]!=q[2] and not q[1].startswith('__eh'))); m.close()
    r=subprocess.run(['python3',K,'--eh','--funclet','0',f(O,p,'head'),f(N,p,'new'),o,n,m.name],capture_output=True,text=True); t=(r.stdout+r.stderr).splitlines(); os.unlink(m.name)
    if r.returncode:
        bad+=1; print(p,'FAIL',[l[:200] for l in t if l.startswith('no map line')] or t[-3:])
print('parents',len(sys.argv)-4,'not proven',bad)
