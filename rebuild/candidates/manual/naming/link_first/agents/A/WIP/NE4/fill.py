"""fill.py HAND.tsv : the address of a function name that another line of the file gives goes into the lines that have '-' there. respell_batch's site_options() writes
an empty address for such a line, and leafeq.py --site then reads that empty line instead of the right one (NE3_ITEM_LISTS_1, build 4)."""
import sys
L=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]; A={}; n=0
for q in L:
    if len(q)>3 and q[3] not in('-',''): A.setdefault(q[2],set()).add(q[3])
for q in L:
    if len(q)>3 and q[3]=='-' and len(A.get(q[2],()))==1: q[3]=min(A[q[2]]); n+=1
open(sys.argv[1],'w').write(''.join('\t'.join(q)+'\n' for q in L)); print(n,'filled; still open:',sum(q[3:4]==['-'] for q in L),'; two addresses:',[k for k,v in A.items() if len(v)>1])
