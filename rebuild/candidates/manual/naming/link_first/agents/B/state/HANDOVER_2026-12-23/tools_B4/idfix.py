"""idfix.py KDIR : HAND.tsv identity lines without a target take the first call of the row's own function that reltgt reads as right"""
import subprocess,sys
K=sys.argv[1]; L=[l.split('\t') for l in open(K+'/HAND.tsv').read().rstrip('\n').split('\n')]
for q in L:
    if q[3]=='-':
        r=[x.split() for x in subprocess.run(['python3','tools/reltgt.py','w2',K+'/n',q[0]],capture_output=True,text=True).stdout.split('\n') if x.endswith(' ok')]; r=[x for x in r if '?A0x' not in x[3]]
        if r: q[1]=q[2]=r[0][3]; q[3]=r[0][2]
        else: print('NO CALL',q[0])
open(K+'/HAND.tsv','w').write('\n'.join('\t'.join(q) for q in L)+'\n')
