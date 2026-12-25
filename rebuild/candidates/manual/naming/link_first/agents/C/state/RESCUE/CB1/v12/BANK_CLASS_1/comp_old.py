import sys; sys.path.insert(0,__import__('os').environ['L']+'/t')
from lib import *
Q=L+'/v12/BANK_CLASS_1'; F={}
for l in open(L+'/k/C_BANK_CLASS_1.spec.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1]=='=flags': F[q[0]]=q[2]
os.makedirs(Q+'/old',exist_ok=True)
for a in open(Q+'/k1.lst').read().split():
    if a[:2]!='00': continue
    if os.path.exists(Q+'/old/%s.obj'%a): continue
    f=flags(a)
    if a in F: f='' if F[a]=='-' else F[a]
    r=cc(src(a),Q+'/old/%s.obj'%a,f); print(a,r[0],r[1][-200:] if r[0] else '',flush=True)
