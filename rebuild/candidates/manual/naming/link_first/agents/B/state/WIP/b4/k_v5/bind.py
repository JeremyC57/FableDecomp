import re
B='/opt/fable_lane/p9_b4/'; s=open(B+'x/v4/scan.py').read(); exec(s[:s.index('for f in r:')])
H={}
for f in 'HAND.tsv','HAND2.tsv':
    for l in open(B+'k_v5/'+f):
        q=l.rstrip('\n').split('\t'); H[q[0]]=q
for a in open(B+'k_v5/ROWS').read().split():
    print(a,op.get(a,['?'])[0],op.get(a,['','','?'])[2],'\n  old',H[a][1][:150],'\n  new',H[a][2][:150]); [print('  bnd',x[:150]) for x in b.get(a,()) if x!=H[a][2]]
