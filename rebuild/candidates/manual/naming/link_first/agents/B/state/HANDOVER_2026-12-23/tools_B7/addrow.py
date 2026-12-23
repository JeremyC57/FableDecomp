# addrow.py KDIR ADDR OLDSELF|- NEWSELF [OLD NEW TARGET]... : append HAND/KIT/A lines of a further row (self line only if the name changes)
import sys
K,a,o,n=sys.argv[1:5]; R=sys.argv[5:]; P=[R[i:i+3] for i in range(0,len(R),3)]
H=open(K+'/HAND.tsv').read().rstrip('\n'); assert '\n'+a+'\t' not in H,a; T=open(K+'/KIT.tsv').read().rstrip('\n'); A=open(K+'/A.txt').read().rstrip('\n')
if o!='-': H+='\n'+'\t'.join((a,o,n,a)); T+='\n'+'\t'.join((a,'B7','self','self','hand_port',n,a,''))
for x,y,t in P: H+='\n'+'\t'.join((a,x,y,t)); T+='\n'+'\t'.join((t,'B7','binder','binder','hand_port',y,a,''))
open(K+'/HAND.tsv','w').write(H+'\n'); open(K+'/KIT.tsv','w').write(T+'\n'); open(K+'/A.txt','w').write(A+'\n'+a+'\n')
