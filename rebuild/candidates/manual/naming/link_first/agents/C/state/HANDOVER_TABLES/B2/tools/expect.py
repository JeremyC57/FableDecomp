"""expect.py: the homes with a descriptive line of the kit (DESCRIPTIVE.tsv, add and replace) move to agree_descriptive; the builder predicts agree_std. Both kit folders"""
import os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CD2'; K='C_CTCTAB_2'; A={l.split('\t')[1] for l in open(f'{L}/in/{K}/DESCRIPTIVE.tsv') if l.split('\t')[0] in('add','replace')}
for d in(f'{L}/b/{K}','/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/'+K):
    p=d+'/EXPECTED_MOVES.tsv'; T=[l.rstrip('\n').split('\t') for l in open(p)]; n=0
    for q in T:
        if q[0] in A and q[2]=='agree_std': q[2]='agree_descriptive'; n+=1
    assert {q[0] for q in T if q[2]=='agree_descriptive'}==A,(p,A); open(p,'w').write(''.join('\t'.join(q)+'\n' for q in T)); print('expect',n,'of',len(A))
