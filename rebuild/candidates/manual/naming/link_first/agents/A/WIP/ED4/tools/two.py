"""two.py HAND.tsv : owners with one old name and two new names; for unwind funclets the builder refuses that (leafeq_eh)"""
import sys
m={}
for l in open(sys.argv[1]):
    q=l.rstrip('\n').split('\t')
    if q[0]!='owner': m.setdefault((q[0],q[1]),set()).add(q[2])
for k,v in m.items():
    if len(v)>1: print(*k,sorted(v))
