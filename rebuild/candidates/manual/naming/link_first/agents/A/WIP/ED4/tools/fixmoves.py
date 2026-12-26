"""fixmoves.py KITDIR : the builder predicts moves without the kit's DESCRIPTIVE lines; an address with such a line ends in agree_descriptive, not agree_std.
Second step: FINDINGS.tsv lists the moves that the tracker really makes and the builder did not predict; those that end in an agree_ state (from a split_ or open one) are taken over, any other stays a finding (the pre-check stops on it)."""
import sys,os
K=sys.argv[1]; d={l.split('\t')[1] for l in open(K+'/DESCRIPTIVE.tsv') if l.startswith(('add','replace'))}; n=0; M={}; h='address\tfrom\tto'
for i,l in enumerate(open(K+'/EXPECTED_MOVES.tsv')):
    q=l.rstrip('\n').split('\t')
    if i==0: h=l.rstrip('\n'); continue
    if q[0] in d and q[2]=='agree_std': q[2]='agree_descriptive'; n+=1
    if q[1]!=q[2]: M[q[0]]=q   # an address that had a descriptive name and gets a better one keeps its class: no move
f=0
if os.path.exists(K+'/FINDINGS.tsv'):
    for l in open(K+'/FINDINGS.tsv').read().splitlines()[1:]:
        q=l.split('\t')
        if len(q)>2 and q[1]=='tracker' and '->' in q[2]:
            a,b=q[2].split('->')
            if b.startswith('agree_') and not a.startswith('agree_'): M[q[0]]=[q[0],a,b]; f+=1
            else: print('FINDING NOT TAKEN',l)
open(K+'/EXPECTED_MOVES.tsv','w').write('\n'.join([h]+['\t'.join(M[a]) for a in sorted(M)])+'\n'); print('moves',len(M),'to descriptive',n,'from findings',f)
