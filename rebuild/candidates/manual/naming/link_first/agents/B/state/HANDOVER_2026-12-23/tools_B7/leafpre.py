#!/usr/bin/env python3
"""leafpre.py KDIR.. : before a build: for each row the proof respell_batch asks for, on hh/<row>.obj (HEAD) and no/<row>.obj (new) under the row's HAND lines:
objeq_rename.py on the whole object, else leafeq.py on the row's own function. Prints the rows where both fail, and rows without an object."""
import sys,os,re,subprocess
from concurrent.futures import ThreadPoolExecutor
B='LANEROOT/p9_b7/'; T=B+'wt2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/'; bad=0
S=dict(l.rstrip('\n').split('\t')[:2] for l in open(B+'wt2/rebuild/oracles/self_symbols.tsv') if '\t' in l)
for k in sys.argv[1:]:
    K=B+k+'/'; H={}
    for l in open(K+'HAND.tsv').read().rstrip('\n').split('\n')[1:]:
        q=l.split('\t'); H.setdefault(q[0],[]).append(q)
    os.makedirs(K+'lp',exist_ok=True)
    def one(a):
        h,n=K+'hh/%s.obj'%a,K+'no/%s.obj'%a
        if not os.path.exists(h) or not os.path.exists(n): return a,'no object '+('hh' if not os.path.exists(h) else 'no')
        s=[q for q in H.get(a,[]) if q[3]==a]
        if not s and a in S: s=[[a,S[a],S[a],a]]   # the row keeps HEAD's name
        if not s:
            m=re.search(r'^// Leaf:[ \t]*(\S+)',open(K+'p/%s.cpp'%a).read(),re.M)
            if m: s=[[a,{q[2]:q[1] for q in H.get(a,[])}.get(m[1],m[1]),m[1],a]]
        if not s: return a,'no self line'
        m=K+'lp/%s.map'%a; open(m,'w').write('old\tnew\n'+''.join('%s\t%s\n'%(q[1],q[2]) for q in H.get(a,[]) if q[1]!=q[2]))
        r=subprocess.run(['python3',T+'objeq_rename.py',h,n,m],capture_output=True,text=True)
        if r.returncode==0 and 'FAIL' not in r.stdout: return a,None
        why=''
        for q in s:   # SELF_MULTI rows have more than one self line
            r=subprocess.run(['python3',T+'kit/leafeq.py',h,n,q[1],q[2],m],capture_output=True,text=True); o=(r.stdout+r.stderr).strip().split('\n')
            if r.returncode==0 and 'PASS' in o[-1]: return a,None
            why=' | '.join(o[-3:])[:330]
        return a,why
    A=open(K+'A.txt').read().split(); n=0
    with ThreadPoolExecutor(3) as ex:
        for a,w in ex.map(one,A):
            if w: print('LEAFPRE',k,a,w); n+=1
    print('leafpre %s: %d rows, %d without a proof'%(k,len(A),n)); bad+=n
sys.exit(1 if bad else 0)
