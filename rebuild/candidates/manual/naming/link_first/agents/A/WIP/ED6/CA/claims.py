"""claims.py ADDR|HEADER ..: last three lines of the claims file for each"""
import sys
L=[l.rstrip('\n').split('\t') for l in open('w/claims.tsv',encoding='utf-8')]
for a in sys.argv[1:]:
    h=[(i+1,q) for i,q in enumerate(L) if len(q)>4 and a in q[2].split(',') or len(q)>2 and a in q[2] and '/' in a]
    print(a); [print('   ',i,q[0],q[1],q[3],q[4],(q[5] if len(q)>5 else '')[:150]) for i,q in h[-3:]]
