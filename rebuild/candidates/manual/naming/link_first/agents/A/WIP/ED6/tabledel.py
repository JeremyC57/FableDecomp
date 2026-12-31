"""tabledel.py KIT : in extra/TABLE_CHANGES.tsv the builder's `rewitness` line of a name that the kit's NOHOME_BOOK.tsv books becomes `delete`; extra/EXPECTED_MOVES.tsv gets the move of the address (its status at HEAD from the tracker record -> agree_pdb)."""
import sys,os,json
S=os.environ['S']; K=sys.argv[1]; kd=S+'/codex_review/kits/'+K+'/'; ex=S+'/lanes/ED2/kit_%s/extra/'%K
bk={l.split('\t')[0]:l.split('\t')[1].split(':')[1] for l in open(ex+'NOHOME_BOOK.tsv').read().split('\n')[1:] if l}
L=open(kd+'TABLE_CHANGES.tsv',newline='').read().split('\n'); n=0
for i,l in enumerate(L):
    q=l.split('\t')
    if len(q)>3 and q[0]=='rewitness' and bk.get(q[1])==q[2]: L[i]='\t'.join(['delete',q[1],q[2],q[3],'the name is booked at this address in NOHOME_BOOK.tsv; the unused copy in 0x%s equals the bytes there'%q[3].upper()]); n+=1
assert n==len(bk),(n,bk); open(ex+'TABLE_CHANGES.tsv','w',newline='').write('\n'.join(L))
r=json.load(open(kd+'_work/base.json')); r=r if isinstance(r,dict) else {x['target']:x for x in r}
p=ex+'EXPECTED_MOVES.tsv'; M=open(p,newline='').read().split('\n')
for a in sorted(set(bk.values())): assert not any(l.startswith(a) for l in M); M.insert(len(M)-(M[-1]==''),'\t'.join((a,r[a]['status'],'agree_pdb')))
open(p,'w',newline='').write('\n'.join(M)); print(n,'line(s) to delete;',[x for x in M if x[:8] in bk.values()])
