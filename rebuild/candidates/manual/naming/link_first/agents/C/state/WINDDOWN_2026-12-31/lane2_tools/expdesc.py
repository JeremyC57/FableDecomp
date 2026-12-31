# expdesc.py KITDIR : EXPECTED_MOVES.tsv: an address whose final name stands on a descriptive_names line ends as agree_descriptive. respell_batch.py does not read DESCRIPTIVE.tsv and predicts agree_std. A predicted agree_pdb is never overruled: the name stands in a PDB, so the descriptive line is wrong (descpdb.py; C_FILLINSERT_1 00b96760)
# 2026-12-28 (C_FILLINSERT_1, main): also lines the kit replaces, and lines HEAD has under the very name the kit gives; "agree_descriptive -> agree_descriptive" is no move and goes out
import sys,os
X=sys.argv[1]; G=os.environ.get('W') or os.getcwd()
H={l.split('\t')[0]:l.split('\t')[1] for l in open(G+'/rebuild/oracles/descriptive_names.tsv') if l.count('\t')>1}
rows=[l.rstrip('\n').split('\t') for l in open(X+'/DESCRIPTIVE.tsv')]; D={r[1] for r in rows if r[0] in('add','replace')}; gone={r[1] for r in rows if r[0]=='delete'}-D
self={}   # the name after the kit: HEAD's, then the kit's
for f in(G+'/rebuild/oracles/self_symbols.tsv',X+'/SELF_SYMBOLS.tsv'):
    if os.path.exists(f): self.update({l.split('\t')[0]:l.split('\t')[1] for l in open(f) if l.count('\t')>1})
D|={a for a,n in H.items() if self.get(a)==n and a not in gone}; o=[];n=0
for l in open(X+'/EXPECTED_MOVES.tsv'):
    r=l.rstrip('\n').split('\t')
    if r[0] in D and len(r)>2 and r[2] in('agree_std','agree_unverified'):
        n+=1; r[2]='agree_descriptive'
        if r[1]==r[2]: print('no move',r[0]); continue
    o.append('\t'.join(r)+'\n')
# a move that the build's own tracker check saw and respell_batch.py did not predict (data symbols): declared only when it ends agree_descriptive on a descriptive_names line that HEAD has
if os.path.exists(X+'/FINDINGS.tsv'):
    for l in open(X+'/FINDINGS.tsv'):
        r=l.rstrip('\n').split('\t')
        if len(r)>3 and r[1]=='tracker' and r[2].endswith('->agree_descriptive') and r[3]=='predicted no move' and r[0] in H and not any(x.startswith(r[0]+'\t') for x in o):
            o.append('\t'.join([r[0]]+r[2].split('->'))+'\n'); n+=1; print('declared move',r[0],r[2],H[r[0]])
A=X+'/logs/EXPECTED_ADD.tsv'; A={l.split('\t')[0]:l for l in open(A) if l.count('\t')>1} if os.path.exists(A) else {}
for l in list(o):   # one line per address: the line main approved (EXPECTED_ADD.tsv) stands, the builder's other forecast goes (2026-12-30, 00510d40: the home has no line in self_symbols.tsv, so the loop above did not see its descriptive name)
    if l.split('\t')[0] in A and l!=A[l.split('\t')[0]]: o.remove(l); print('forecast replaced by the approved line',l.strip())
m=len(o); o=list(dict.fromkeys(o)); m!=len(o) and print('double lines taken out:',m-len(o))   # a line of EXPECTED_ADD.tsv that the builder predicted too (main, 2026-12-30, C_NHARD_4)
open(X+'/EXPECTED_MOVES.tsv','w').writelines(o); print('expected moves to agree_descriptive:',n)
