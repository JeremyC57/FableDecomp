"""tablerep.py KIT ADDR.. : extra/TABLE_CHANGES.tsv = the builder's lines and, for each data ADDR, one `replace` line for the initializer row's own spelling in reloc_bindings.tsv (old -> the spelling that the row's new object writes,
from the builder's LINES.tsv). The builder leaves such a line out because the new name is in the table already under another file hash; without it the address keeps two names."""
import sys,os,re
S=os.environ['S']; K=sys.argv[1]; kd=S+'/codex_review/kits/'+K+'/'; ex=S+'/lanes/ED2/kit_%s/extra/'%K
T=[l.rstrip('\n').split('\t') for l in open(S+'/wt_ed2/rebuild/oracles/reloc_bindings.tsv',encoding='latin1')]
w=kd+'_work/LINES.tsv'; w=w if os.path.exists(w) else S+'/lanes/ED2/work_%s/LINES.tsv'%K
L=[l.rstrip('\n').split('\t') for l in open(w)][1:]; b=open(kd+'TABLE_CHANGES.tsv',newline='').read(); o=[]
strip=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
for d in sys.argv[2:]:
    n=0
    for q in T:
        if len(q)>2 and q[1]==d:
            m=[l for l in L if l[0]==q[2] and l[1]==d and strip(l[2])==strip(q[0])]
            if m: o.append('\t'.join(('replace',q[0]+' -> '+m[0][3],d,q[2],'%s: the row now defines the name as its users spell it'%K))); n+=1
    assert n==1,(d,n)
assert 'replace\t' not in b; open(ex+'TABLE_CHANGES.tsv','w',newline='').write(b.rstrip('\n')+'\n'+'\n'.join(o)+'\n'); print('replace lines',len(o)); print('\n'.join(o))
