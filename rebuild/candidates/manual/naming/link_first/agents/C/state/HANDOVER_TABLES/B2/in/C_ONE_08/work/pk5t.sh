# pk5t.sh : pk5.sh with the kit's deletes and adds (TABLE_CHANGES.tsv) in the own tree's reloc_bindings.tsv first, as gate step 3 applies them; puts the file back; end word chk/PK5T
source ./e8.sh; rm -f chk/PK5T; python3 - <<'P'
import os; W=os.environ['W']; K=os.environ['K']
D=[l.rstrip('\n').split('\t') for l in open(W+'/rebuild/candidates/manual/naming/link_first/agents/C/kits/%s/TABLE_CHANGES.tsv'%K,encoding='latin1')]; k={(q[1],q[2]) for q in D if q[0]=='delete'}
p=W+'/rebuild/oracles/reloc_bindings.tsv'; L=open(p,encoding='latin1',newline='').read().split('\n'); M=[l for l in L if tuple(l.split('\t')[:2]) not in k]+['\t'.join(q[1:4]) for q in D if q[0]=='add']; print('lines out',len(L)-len([l for l in L if tuple(l.split('\t')[:2]) not in k])); open(p,'w',encoding='latin1',newline='').write('\n'.join([l for l in M if l])+'\n')
P
bash pk5.sh; cd $W && git checkout -q -- rebuild/oracles/reloc_bindings.tsv; git status --short rebuild/oracles | head -3; cd - >/dev/null; echo PK5TDONE > chk/PK5T
