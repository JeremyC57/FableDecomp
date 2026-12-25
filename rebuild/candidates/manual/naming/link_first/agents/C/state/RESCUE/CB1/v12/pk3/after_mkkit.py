"""run after mkkit.sh C_PKTABLES_3: the two lines of 0x00C2BC10 (its Leaf line has no mangled name, autohand gives NOSEC)"""
import os
L=os.environ['L']; K=L+'/k/C_PKTABLES_3/'; h=open(K+'HAND.tsv').read()
for l in open(L+'/pm/pk3.hand2').read().splitlines():
    if l not in h: h+=l+'\n'
open(K+'HAND.tsv','w').write(h); o=[]; s='00c2bc10\tC_PKTABLES_3\tself\tself\thand_port\t?DestroyOwnerInstances@CInstanceRegistry@@QAEXPAX@Z\t00c2bc10\t'
for l in open(K+'KIT.tsv').read().splitlines():
    q=l.split('\t')
    if q[0]=='00c2baf0' and q[2]=='binder' and '00c2bc10' not in q[6].split(','): q[6]=','.join(sorted(q[6].split(',')+['00c2bc10'])); l='\t'.join(q)
    if l!=s: o.append(l)
open(K+'KIT.tsv','w').write('\n'.join(o+[s])+'\n')
