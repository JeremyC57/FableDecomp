"""defcmp.py KDIR : KDIR/definers.txt (home emitter) + KDIR/selfs.txt; home objects from k11/o; prints IDENTICAL / DIFFERENT, sizes and the sections whose relocations refer to the copy"""
import os,subprocess,sys
S=os.environ['S'];B=S+'/p9_b4/';R=B+'w2';os.environ['FABLE_ROOT']=R;KD=sys.argv[1]
E=[l.split() for l in open(KD+'/definers.txt')]; own={l.split()[0]:l.split()[1] for l in open(KD+'/selfs.txt')}
src=open(B+'k10/grade.py').read().split('def one(')[0].replace("K+'/g/%s_%s'%(a,t)","S+'/p9_b4/land/%s'%a"); exec(src)
sys.path.insert(0,R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
def info(o,sym):
    s,y=coff(o); ix=[i for i,x in y.items() if x['name']==sym]; d=[x for x in y.values() if x['name']==sym and x['cls']==2 and x['sec']>0]
    if not d: return None,{}
    c={}
    for n,sec in enumerate(s,1):
        k=sum(1 for t in sec['rel'] or [] if t[1] in ix)
        if k and sec['name']!='.debug$F' and n!=d[0]['sec']: c['%s#%d'%(sec['name'],n)]=k
    x=s[d[0]['sec']-1]; return ('%d%s'%(x['size'],'' if x['ch']&0x1000 else ' STRONG')),c
done=set()
for h,a in E:
    o=B+'land/%s/%s.obj'%(a,a)
    if a not in done:
        if os.path.exists(o): os.remove(o)
        g(a,subprocess.run(['git','-C',R,'ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip(),'l'); done.add(a)
    n=B+'k11/o/%s/%s.obj'%(h,h)
    if not os.path.exists(o): print(h,a,'NO OBJECT',flush=True); continue
    v=subprocess.run(['python3',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py',own[h],n,o],capture_output=True,text=True).stdout.strip().split('\n')
    print(h,a,v[-1][:110],'home',info(n,own[h])[0],'copy',*info(o,own[h]),flush=True)
