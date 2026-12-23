"""orphpre.py KDIR : gate step 3d before a build. Old names of HAND.tsv that HEAD gives one of the kit's targets and that no row outside the kit keeps -> orphan_check.py --symbols in the trial tree hw; prints landed rows outside the kit that define or reference one"""
import sys,os,re,subprocess,csv
B='LANEROOT/p9_b7/'; k=sys.argv[1]; K=B+k+'/'; H=B+'hw/'; A=set(open(K+'A.txt').read().split())
Q=[l.rstrip('\n').split('\t') for l in open(K+'HAND.tsv')][1:]; old={(q[1],q[3]) for q in Q if len(q)>3 and q[1]!=q[2]}; new={q[2] for q in Q if len(q)>3}
S={}
for l in open(H+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S.setdefault(q[1],set()).add(q[0])
names=sorted({o for o,t in old if o not in new and not (S.get(o,set())-A)})
O=K+'orphpre'; os.makedirs(O,exist_ok=True); open(O+'/SYM.txt','w').write(''.join(n+'\n' for n in names))
e=dict(os.environ,ORPHAN_JOBS='2'); r=subprocess.run(['flock','LANEROOT/orphan2.lock','nice','python3','tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py','--symbols',O+'/SYM.txt',K,O,'-','-']+sorted(A),cwd=H,capture_output=True,text=True,env=e)
print(r.stdout[-300:],r.stderr[-600:]); n=0
if os.path.exists(O+'/ORPHANS.tsv'):
    for l in open(O+'/ORPHANS.tsv').read().splitlines()[1:]:
        q=l.split('\t'); own=[a for a,b in [(x[3],x[1]) for x in Q if len(x)>3] if b==q[0]]; n+=1; print(k,q[1],q[2],q[0][:130],'HEAD target',sorted(set(own)))
print('ORPHPRE',k,len(names),'names',n,'lines')
