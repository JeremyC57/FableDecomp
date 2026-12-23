"""nhpre.py KDIR : before a build, no-home pick-any copies that a trial object gains and that differ from their booking (NOHOME_NEQ), or are reached without a booking"""
import subprocess,sys,os
from concurrent.futures import ThreadPoolExecutor
B='LANEROOT/p9_b4/'; K=B+sys.argv[1]+'/'; assert os.path.exists(os.environ.get('FABLE_EXE','-')),'FABLE_EXE is not set'; P=B+'w2/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py'; NH=B+'w2/rebuild/oracles/nohome_copies.tsv'
own={}
for l in open(K+'own.tsv'):
    q=l.rstrip('\n').split('\t'); own[q[0]]=(q[1],q[2])
def rd(o,a,leaf):
    r={}
    for l in subprocess.run(['python3','-I','-B',P,o,a,'--leaf='+leaf,'--tsv','--nohome='+NH,'--reach-vtables'],capture_output=True,text=True,cwd=B+'w2',env=dict(os.environ,FABLE_ROOT=B+'w2')).stdout.split('\n'):
        q=l.split('\t')
        if len(q)>8 and (q[0]=='NOADDR' or q[0].startswith('NOHOME_')) and q[4]=='pickany': r[q[-1]]=(q[0],'y' in q[7:9])
    return r
def one(a):
    if a not in own or not os.path.exists(K+'n/%s.obj'%a): return [a+' not read']
    n=rd(K+'n/%s.obj'%a,a,own[a][1]); h=rd(K+'h/%s.obj'%a,a,own[a][0]) if os.path.exists(K+'h/%s.obj'%a) else {}
    return ['%s STOP %s %s: %s'%(a,v,'reached' if y else 'unreached',s) for s,(v,y) in n.items() if s not in h and (v=='NOHOME_NEQ' or (y and v in('NOADDR','NOHOME_BOOKED')))]
c=0
with ThreadPoolExecutor(2) as x:
    for r in x.map(one,open(K+'rows.txt').read().split()):
        for l in r: print(l[:260]); c+=1
print('nhpre',sys.argv[1],c,'lines')
