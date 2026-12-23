"""nohome.py KDIR.. : no-home pick-any copies that something reaches (step 5 "no-home (reached) STOP"), in the new objects and not in HEAD's"""
import subprocess,sys,os
B='LANEROOT/p9_b4/'; W=B+'w2'; P=W+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py'; e=dict(os.environ,FABLE_EXE='/opt/fable_retail/Fable.exe',FABLE_ROOT=W)
BK={l.split('\t')[0] for l in open(W+'/rebuild/oracles/nohome_copies.tsv',encoding='utf-8')}
def q(o,a,leaf):
    t=subprocess.run(['nice','-n','15','python3','-I','-B',P,o,a,'--leaf='+leaf,'--tsv','--nohome='+W+'/rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,env=e,cwd=W); 
    if t.returncode and not t.stdout: t=subprocess.run(['nice','-n','15','python3','-I','-B',P,o,a,'--leaf='+leaf,'--tsv'],capture_output=True,text=True,env=e,cwd=W)
    return [l.split('\t') for l in t.stdout.splitlines()]
for k in sys.argv[1:]:
    own={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(B+k+'/own.tsv')}; n=0
    for a in own:
        N={x[-1] for x in q(B+k+'/n/'+a+'.obj',a,own[a][1]) if (x[0]=='NOADDR' or x[0].startswith('NOHOME')) and x[4]=='pickany' and 'y' in (x[7],x[8])}
        if not N: continue
        H={x[-1] for x in q(B+k+'/h/'+a+'.obj',a,own[a][0]) if (x[0]=='NOADDR' or x[0].startswith('NOHOME')) and x[4]=='pickany'}
        for s in sorted(N-H-{v[1] for v in own.values()}): n+=1; print(a,'booked' if s in BK else 'NEW',s[:170],flush=True)
    print(k,'nohome:',n,flush=True)
