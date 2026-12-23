"""fixmoves.py KITDIR : the builder predicts moves without the kit's DESCRIPTIVE lines; an address with such a line ends in agree_descriptive, not agree_std"""
import sys,os
K=sys.argv[1]; d={l.split('\t')[1] for l in open(K+'/DESCRIPTIVE.tsv') if l.startswith(('add','replace'))}; n=0; o=[]
for l in open(K+'/EXPECTED_MOVES.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0] in d and q[2]=='agree_std': q[2]='agree_descriptive'; n+=1
    if q[1]!=q[2]: o.append('\t'.join(q))   # an address that had a descriptive name and gets a better one keeps its class: no move
open(K+'/EXPECTED_MOVES.tsv','w').write('\n'.join(o)+'\n'); print('moves',len(o)-1,'to descriptive',n)
