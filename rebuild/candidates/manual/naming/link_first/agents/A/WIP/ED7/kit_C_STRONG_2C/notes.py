"""notes.py KITDIR : the storing instruction into the note of the two table lines of the interface tables (account A, 2027-01-01); symbol, address and witness stay as the builder wrote them"""
import sys
p=sys.argv[1]+'/TABLE_CHANGES.tsv'; L=open(p).read().split('\n'); n=0
for i,l in enumerate(L):
    q=l.split('\t')
    if len(q)==5 and q[0]=='add' and q[2] in('012b2fc0','012b3084'): q[4]+=('; stored once in Fable.exe, by the instruction at '+{'012b2fc0':'00c1ae12 (constructor 00c1ae10)','012b3084':'00c1b1d2 (constructor 00c1b1d0)'}[q[2]]+', no row'); L[i]='\t'.join(q); n+=1
assert n==2; open(p,'w').write('\n'.join(L))
