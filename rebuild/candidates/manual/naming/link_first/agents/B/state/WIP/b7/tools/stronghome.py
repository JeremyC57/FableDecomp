# stronghome.py ADDR... : pick-any copies new in the kit objects ($S/p9_b7/try vs k30x/head_*) whose home row is strong or that no self holds (home list from self_symbols)
import subprocess,os,sys,csv
S='/opt/fable_lane'; K=S+'/p9_b7/k30x/'; W=os.environ['W']
H={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: H.setdefault(q[1],[]).append(q[0])
import collections; N=collections.defaultdict(list)
for a in sys.argv[1:]:
    o=subprocess.run([sys.executable,S+'/p9_b7/tools/objdiff.py',K+'head_%s/%s.obj'%(a,a),S+'/p9_b7/try/%s_%s/%s.obj'%(a,a,a)],capture_output=True,text=True).stdout
    for l in o.splitlines():
        q=l.split()
        if q[0]=='NEW':
            if q[1]=='strong': print('NEW STRONG',a,q[3])
            N[q[3]].append(a)
for s,r in sorted(N.items()):
    if s in H: print(','.join(H[s]),len(r),s)
