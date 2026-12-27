import os
L=os.environ['L']; K=L+'/k/C_CTCLIST_1/'; N={'00804020':'?UpdateTargetList@CTCTargetingPlayer@@IAEXXZ','009ce180':'??1CBankFile@@UAE@XZ'}
k=open(K+'KIT.tsv').read().rstrip('\n').split('\n'); i=max(j for j,l in enumerate(k) if '\tself\tself\t' in l)+1
h=open(K+'HAND.tsv').read().rstrip('\n').split('\n')
for a,n in sorted(N.items()):
    if any(l.startswith(a+'\t') for l in k): continue
    k.insert(i,'\t'.join((a,'C_CTCLIST_1','self','self','hand_port',n,a,''))); i+=1; h.append('\t'.join((a,n,n,a)))
open(K+'KIT.tsv','w').write('\n'.join(k)+'\n'); open(K+'HAND.tsv','w').write('\n'.join(h)+'\n')
for f in (L+'/v12/ct/all.lst',L+'/pm/pt_C_CTCLIST_1.lst'):
    r=open(f).read().split(); open(f,'w').write('\n'.join(r+[a for a in sorted(N) if a not in r])+'\n')
