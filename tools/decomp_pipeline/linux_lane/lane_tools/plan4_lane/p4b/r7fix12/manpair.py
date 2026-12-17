# manpair.py ADDR... : a row whose HEAD and new objects differ in exactly one symbol each: pair them, objeq_rename, add HAND_raw + verdict
import os,sys,subprocess
S=os.environ['S']; D=S+'/p4b/r7fix12'; CO='tools/decomp_pipeline/linux_lane/lane_tools/coordinator'
sys.path.insert(0,CO); from objeq_rename import coff
for o in sys.argv[1:]:
    ho,no=D+'/headobj/%s.obj'%o,D+'/newobj/%s.obj'%o
    hs={s['name'] for s in coff(ho)[1].values()}; ns={s['name'] for s in coff(no)[1].values()}
    g=sorted(hs-ns); n=sorted(ns-hs)
    if len(g)!=1 or len(n)!=1: print(o,'NOT 1:1',len(g),len(n)); continue
    lm=subprocess.run(['python3',CO+'/kit/lmap.py',ho,no],capture_output=True,text=True).stdout
    open(D+'/maps/%s.map'%o,'w').write('old\tnew\n%s\t%s\n'%(g[0],n[0])+lm)
    r=subprocess.run(['python3',CO+'/objeq_rename.py',ho,no,D+'/maps/%s.map'%o],capture_output=True,text=True); print(o,r.returncode,r.stdout.strip()[-120:])
    if r.returncode==0:
        open(D+'/HAND_raw.tsv','a').write('%s\t%s\t%s\n'%(o,g[0],n[0]))
        L=[l for l in open(D+'/verdicts.tsv') if not l.startswith(o)]+['%s\tOBJEQ\t1\tmanual pair\t\n'%o]; open(D+'/verdicts.tsv','w').write(''.join(L))
