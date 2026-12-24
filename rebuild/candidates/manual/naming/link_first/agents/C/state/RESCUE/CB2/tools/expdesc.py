# expdesc.py KITDIR : EXPECTED_MOVES.tsv: an address for which the kit itself adds a descriptive_names line ends as agree_descriptive (respell_batch.py predicts agree_std for an STL name and does not look at DESCRIPTIVE.tsv)
import sys
X=sys.argv[1]; D={l.split('\t')[1] for l in open(X+'/DESCRIPTIVE.tsv') if l.startswith('add\t')}; o=[];n=0
for l in open(X+'/EXPECTED_MOVES.tsv'):
    r=l.rstrip('\n').split('\t')
    if r[0] in D and len(r)>2 and r[2] in('agree_std','agree_unverified'): r[2]='agree_descriptive'; n+=1
    o.append('\t'.join(r)+'\n')
# a move that the build's own tracker check saw and respell_batch.py did not predict (data symbols): declared only when it ends agree_descriptive on a descriptive_names line that HEAD has
import os
G=os.environ.get('W') or os.getcwd(); H={l.split('\t')[0]:l.split('\t')[1] for l in open(G+'/rebuild/oracles/descriptive_names.tsv') if l.count('\t')>1}
if os.path.exists(X+'/FINDINGS.tsv'):
    for l in open(X+'/FINDINGS.tsv'):
        r=l.rstrip('\n').split('\t')
        if len(r)>3 and r[1]=='tracker' and r[2].endswith('->agree_descriptive') and r[3]=='predicted no move' and r[0] in H and not any(x.startswith(r[0]+'\t') for x in o):
            o.append('\t'.join([r[0]]+r[2].split('->'))+'\n'); n+=1; print('declared move',r[0],r[2],H[r[0]])
open(X+'/EXPECTED_MOVES.tsv','w').writelines(o); print('expected moves to agree_descriptive:',n)
