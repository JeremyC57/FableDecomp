"""notes.py KITDIR : the storing instruction into the note of the table line of the interface table (as in C_STRONG_2C)"""
import sys
p=sys.argv[1]+'/TABLE_CHANGES.tsv'; L=open(p).read().split('\n'); n=0
for i,l in enumerate(L):
    q=l.split('\t')
    if len(q)==5 and q[0]=='add' and q[2]=='012b8374': q[4]+='; stored once in Fable.exe, by the instruction at 00c4be72 (constructor 00c4be70), no row'; L[i]='\t'.join(q); n+=1
assert n==1; open(p,'w').write('\n'.join(L))
