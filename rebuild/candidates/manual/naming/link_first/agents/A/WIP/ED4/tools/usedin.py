"""usedin.py LOG CAND : for each 'differs' line of a thintest ALL log: which functions of that object refer to the copy (USED by ..) or none"""
import os,sys
sys.path.insert(0,os.environ['L']+'/tools'); import copyck as c
C={l.split()[0]:l.split()[1] for l in open(sys.argv[2])}
for l in open(sys.argv[1]):
    q=l.split()
    if len(q)<3 or q[2]!='differs': continue
    s=C[q[0]]; p=os.environ['L']+'/thin/%s.obj'%q[1]; N=c.funcs(p); u=[f for f,(b,r) in N.items() if f!=s and any(x[1]==s for x in r)]
    # follow users: only those reachable from a strong function or a table count
    T=c.tabrefs(p); D={}; roots=[f for f in N if not f.startswith('?')]
    print(q[0],q[1],'USED by '+'; '.join(x[:90] for x in u[:3]) if u else 'unused',' TABLE' if s in T else '')
